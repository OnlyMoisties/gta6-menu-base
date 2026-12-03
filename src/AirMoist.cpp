#include "AirMoist.h"
#include "AirMoistCodec.h"
#include "Log.h"
#include <kernel.h>
#include <net.h>
#include <libnetctl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <math.h>
#include <atomic>

using namespace AirMoistCodec;

namespace AirMoist {
namespace {

	struct Spin {
		std::atomic_flag f = ATOMIC_FLAG_INIT;
		void Lock() { while (f.test_and_set(std::memory_order_acquire)) scePthreadYield(); }
		void Unlock() { f.clear(std::memory_order_release); }
	};
	struct Guard {
		Spin& s;
		explicit Guard(Spin& x) : s(x) { s.Lock(); }
		~Guard() { s.Unlock(); }
	};

	uint64_t NowMs() { return sceKernelGetProcessTime() / 1000; }
	inline uint16_t Be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
	inline uint32_t Be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
	inline uint16_t Hton16(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }

	void AsciiCopy(char* out, size_t cap, const char* in, size_t len)
	{
		size_t o = 0;
		for (size_t i = 0; i < len && o + 1 < cap; i++) {
			uint8_t c = (uint8_t)in[i];
			if (!c) break;
			if (c >= 32 && c < 127) out[o++] = (char)c;
			else if (c >= 0xC0) out[o++] = '?';
			else if (c == '\t') out[o++] = ' ';
		}
		out[o] = 0;
	}

	enum State { St_Off, St_Starting, St_Waiting, St_Connected, St_Error };
	std::atomic<bool> s_enabled{false}, s_mainUp{false}, s_stop{false};
	std::atomic<int> s_state{St_Off};
	std::atomic<bool> s_recording{false};
	std::atomic<uint64_t> s_lastPacketMs{0};
	std::atomic<float> s_gain{1.0f};
	std::atomic<float> s_volDb{0.0f};
	std::atomic<uint32_t> s_titleGen{1};

	Spin s_textLock;
	char s_err[96] = "";
	char s_device[64] = "";
	char s_artist[96] = "", s_song[96] = "", s_album[96] = "";
	char s_ipText[20] = "";

	uint32_t s_ip = 0;
	uint8_t s_mac[6] = {};
	uint16_t s_rtspPort = 0, s_audioPort = 0, s_ctrlPort = 0, s_timingPort = 0;
	SceNetId s_sockMdns = -1, s_sockRtsp = -1, s_sockAudio = -1, s_sockCtrl = -1, s_sockTiming = -1;

	struct Session {
		int codec = 0;
		AlacConfig alac;
		bool enc = false;
		uint8_t key[16] = {}, iv[16] = {};
		uint32_t clientIp = 0;
		uint16_t clientCtrl = 0, clientTiming = 0;
	};
	Spin s_sessLock;
	Session s_sess;
	std::atomic<uint32_t> s_sessGen{0};

	void SetError(const char* text)
	{
		{ Guard g(s_textLock); snprintf(s_err, sizeof(s_err), "%s", text); }
		s_state.store(St_Error);
		Log("[airmoist] error: %s", text);
	}

	const int kSlots = 256;
	const int kStartDepth = 48;
	const int kMaxDepth = 200;
	struct Slot { int32_t seq; int32_t frames; };
	Spin s_jbLock;
	Slot* s_slots = nullptr;
	int16_t* s_slotPcm = nullptr;
	int s_slotFrames = 0;
	bool s_jbHave = false, s_jbBuffering = true;
	uint16_t s_rdSeq = 0, s_hiSeq = 0;
	int s_rdOff = 0;
	bool s_flushActive = false;
	uint16_t s_flushSeq = 0;

	void JbClearLocked()
	{
		if (s_slots) for (int i = 0; i < kSlots; i++) s_slots[i].seq = -1;
		s_jbHave = false; s_jbBuffering = true; s_rdOff = 0;
	}
	bool JbAlloc(int frames)
	{
		Guard g(s_jbLock);
		if (s_slots && frames == s_slotFrames) { JbClearLocked(); return true; }
		free(s_slots); free(s_slotPcm);
		s_slots = (Slot*)calloc(kSlots, sizeof(Slot));
		s_slotPcm = (int16_t*)calloc((size_t)kSlots * frames * 2, sizeof(int16_t));
		if (!s_slots || !s_slotPcm) { free(s_slots); free(s_slotPcm); s_slots = nullptr; s_slotPcm = nullptr; s_slotFrames = 0; return false; }
		s_slotFrames = frames;
		JbClearLocked();
		return true;
	}
	void JbFree()
	{
		Guard g(s_jbLock);
		free(s_slots); free(s_slotPcm);
		s_slots = nullptr; s_slotPcm = nullptr; s_slotFrames = 0;
		s_jbHave = false;
	}
	void JbReset()
	{
		Guard g(s_jbLock);
		JbClearLocked();
		s_flushActive = false;
	}
	void JbFlush(bool haveSeq, uint16_t seq)
	{
		Guard g(s_jbLock);
		JbClearLocked();
		s_flushActive = haveSeq;
		s_flushSeq = seq;
	}

	int JbInsert(uint16_t seq, const int16_t* pcm, int frames, uint16_t* missFirst)
	{
		Guard g(s_jbLock);
		if (!s_slots || frames <= 0 || frames > s_slotFrames) return 0;
		if (s_flushActive) {
			if ((int16_t)(seq - s_flushSeq) < 0) return 0;
			s_flushActive = false;
		}
		int miss = 0;
		if (!s_jbHave) {
			s_rdSeq = seq; s_hiSeq = seq; s_rdOff = 0; s_jbHave = true; s_jbBuffering = true;
		} else {
			int16_t d = (int16_t)(seq - s_rdSeq);
			if (d < 0) return 0;
			if (d >= kSlots) {
				for (int i = 0; i < kSlots; i++) s_slots[i].seq = -1;
				s_rdSeq = seq; s_hiSeq = seq; s_rdOff = 0; s_jbBuffering = true;
			} else {
				int16_t ahead = (int16_t)(seq - s_hiSeq);
				if (ahead > 1 && ahead <= 64) { miss = ahead - 1; *missFirst = (uint16_t)(s_hiSeq + 1); }
			}
		}
		Slot& sl = s_slots[seq % kSlots];
		sl.seq = seq;
		sl.frames = frames;
		memcpy(s_slotPcm + (size_t)(seq % kSlots) * s_slotFrames * 2, pcm, (size_t)frames * 4);
		if ((int16_t)(seq - s_hiSeq) > 0) s_hiSeq = seq;

		while ((int16_t)(s_hiSeq - s_rdSeq) > kMaxDepth) { s_slots[s_rdSeq % kSlots].seq = -1; s_rdSeq++; s_rdOff = 0; }
		return miss;
	}

	void CloseSock(SceNetId& s)
	{
		if (s >= 0) { sceNetSocketAbort(s, 0); sceNetSocketClose(s); }
		s = -1;
	}
	void SetNb(SceNetId s)
	{
		int one = 1;
		sceNetSetsockopt(s, SCE_NET_SOL_SOCKET, SCE_NET_SO_NBIO, &one, sizeof(one));
	}
	SceNetSockaddrIn MakeAddr(uint32_t ipNet, uint16_t port)
	{
		SceNetSockaddrIn a;
		memset(&a, 0, sizeof(a));
		a.sin_len = sizeof(a);
		a.sin_family = SCE_NET_AF_INET;
		a.sin_port = Hton16(port);
		a.sin_addr.s_addr = ipNet;
		return a;
	}
	uint16_t LocalPort(SceNetId s)
	{
		SceNetSockaddrIn a;
		SceNetSocklen_t l = sizeof(a);
		if (sceNetGetsockname(s, (SceNetSockaddr*)&a, &l) < 0) return 0;
		return Hton16(a.sin_port);
	}

	SceNetId UdpOpen(const char* name, uint16_t port, bool reuse, int* err)
	{
		SceNetId s = sceNetSocket(name, SCE_NET_AF_INET, SCE_NET_SOCK_DGRAM, SCE_NET_IPPROTO_UDP);
		if (s < 0) { *err = s; return -1; }
		if (reuse) {
			int one = 1;
			sceNetSetsockopt(s, SCE_NET_SOL_SOCKET, SCE_NET_SO_REUSEADDR, &one, sizeof(one));
			sceNetSetsockopt(s, SCE_NET_SOL_SOCKET, SCE_NET_SO_REUSEPORT, &one, sizeof(one));
		}
		SceNetSockaddrIn a = MakeAddr(0, port);
		int r = sceNetBind(s, (SceNetSockaddr*)&a, sizeof(a));
		if (r < 0) { *err = r; sceNetSocketClose(s); return -1; }
		SetNb(s);
		return s;
	}
	SceNetId UdpOpenPreferred(const char* name, uint16_t want)
	{
		int err = 0;
		SceNetId s = UdpOpen(name, want, false, &err);
		if (s < 0) s = UdpOpen(name, 0, false, &err);
		if (s < 0) Log("[airmoist] udp socket %s failed 0x%x", name, err);
		return s;
	}
	SceNetId TcpListen(uint16_t port, int* err)
	{
		SceNetId s = sceNetSocket("AirMoistRtsp", SCE_NET_AF_INET, SCE_NET_SOCK_STREAM, SCE_NET_IPPROTO_TCP);
		if (s < 0) { *err = s; return -1; }
		int one = 1;
		sceNetSetsockopt(s, SCE_NET_SOL_SOCKET, SCE_NET_SO_REUSEADDR, &one, sizeof(one));
		SceNetSockaddrIn a = MakeAddr(0, port);
		int r = sceNetBind(s, (SceNetSockaddr*)&a, sizeof(a));
		if (r >= 0) r = sceNetListen(s, 2);
		if (r < 0) { *err = r; sceNetSocketClose(s); return -1; }
		SetNb(s);
		return s;
	}
	bool SendAll(SceNetId s, const void* data, size_t len)
	{
		const uint8_t* p = (const uint8_t*)data;
		uint64_t t0 = NowMs();
		while (len > 0) {
			int r = sceNetSend(s, p, len, 0);
			if (r > 0) { p += r; len -= (size_t)r; continue; }
			if (r == SCE_NET_ERROR_EAGAIN && NowMs() - t0 < 2000 && !s_stop.load()) { sceKernelUsleep(2000); continue; }
			return false;
		}
		return true;
	}

	bool LocalAddress()
	{
		SceNetCtlInfo info;
		memset(&info, 0, sizeof(info));
		uint32_t ip = 0;
		if (sceNetCtlGetInfo(SCE_NET_CTL_INFO_IP_ADDRESS, &info) >= 0 && info.ip_address[0])
			sceNetInetPton(SCE_NET_AF_INET, info.ip_address, &ip);
		if (!ip) {
			int err = 0;
			SceNetId s = UdpOpen("AirMoistProbe", 0, false, &err);
			if (s >= 0) {
				uint32_t grp = 0;
				sceNetInetPton(SCE_NET_AF_INET, "224.0.0.251", &grp);
				SceNetSockaddrIn to = MakeAddr(grp, 5353);
				if (sceNetConnect(s, (SceNetSockaddr*)&to, sizeof(to)) >= 0) {
					SceNetSockaddrIn a;
					SceNetSocklen_t l = sizeof(a);
					if (sceNetGetsockname(s, (SceNetSockaddr*)&a, &l) >= 0) ip = a.sin_addr.s_addr;
				}
				sceNetSocketClose(s);
			}
		}
		if (!ip) return false;
		s_ip = ip;
		const uint8_t* b = (const uint8_t*)&s_ip;
		snprintf(s_ipText, sizeof(s_ipText), "%u.%u.%u.%u", b[0], b[1], b[2], b[3]);
		SceNetEtherAddr ea;
		memset(&ea, 0, sizeof(ea));
		if (sceNetGetMacAddress(&ea, 0) >= 0 && (ea.data[0] | ea.data[1] | ea.data[2] | ea.data[3] | ea.data[4] | ea.data[5]))
			memcpy(s_mac, ea.data, 6);
		else {
			s_mac[0] = 0x02; s_mac[1] = 0x58; s_mac[2] = b[0]; s_mac[3] = b[1]; s_mac[4] = b[2]; s_mac[5] = b[3];
		}
		return true;
	}

	char s_instance[64];
	char s_instFull[96];
	char s_host[48];

	struct Pkt {
		uint8_t b[1400];
		int n = 0;
		bool ok = true;
		void U8(uint32_t v) { if (n + 1 > (int)sizeof(b)) { ok = false; return; } b[n++] = (uint8_t)v; }
		void U16(uint32_t v) { U8(v >> 8); U8(v); }
		void U32(uint32_t v) { U16(v >> 16); U16(v); }
		void Raw(const void* p, int len) { if (n + len > (int)sizeof(b)) { ok = false; return; } memcpy(b + n, p, (size_t)len); n += len; }
		void Name(const char* dotted)
		{
			const char* p = dotted;
			while (*p) {
				const char* e = strchr(p, '.');
				int len = e ? (int)(e - p) : (int)strlen(p);
				if (len > 63) len = 63;
				U8((uint32_t)len); Raw(p, len);
				if (!e) break;
				p = e + 1;
			}
			U8(0);
		}
		int RdStart() { U16(0); return n; }
		void RdEnd(int start) { int len = n - start; b[start - 2] = (uint8_t)(len >> 8); b[start - 1] = (uint8_t)len; }
	};

	enum { kRrPtr = 1, kRrSrv = 2, kRrTxt = 4, kRrA = 8, kRrServices = 16 };
	const char* SvcRaop() { return "_raop._tcp.local"; }
	const char* SvcList() { return "_services._dns-sd._udp.local"; }

	int AddRecords(Pkt& p, int which, bool goodbye, bool legacy)
	{
		int count = 0;
		const uint32_t flush = legacy ? 0 : 0x8000;
		const uint32_t ttlLong = goodbye ? 0 : legacy ? 10 : 4500, ttlShort = goodbye ? 0 : legacy ? 10 : 120;
		if (which & kRrServices) {
			p.Name(SvcList()); p.U16(12); p.U16(1); p.U32(ttlLong);
			int s = p.RdStart(); p.Name(SvcRaop()); p.RdEnd(s); count++;
		}
		if (which & kRrPtr) {
			p.Name(SvcRaop()); p.U16(12); p.U16(1); p.U32(ttlLong);
			int s = p.RdStart(); p.Name(s_instFull); p.RdEnd(s); count++;
		}
		if (which & kRrSrv) {
			p.Name(s_instFull); p.U16(33); p.U16(flush | 1); p.U32(ttlShort);
			int s = p.RdStart(); p.U16(0); p.U16(0); p.U16(s_rtspPort); p.Name(s_host); p.RdEnd(s); count++;
		}
		if (which & kRrTxt) {
			p.Name(s_instFull); p.U16(16); p.U16(flush | 1); p.U32(ttlLong);
			int s = p.RdStart();

			const char* txt = "txtvers=1|ch=2|cn=0,1|et=0,1|ek=1|sv=false|da=true|sr=44100|ss=16|pw=false|vn=3|tp=UDP|md=0,2|vs=105.1|am=AirMoist|sf=0x4";
			const char* q = txt;
			while (*q) {
				const char* e = strchr(q, '|');
				int len = e ? (int)(e - q) : (int)strlen(q);
				p.U8((uint32_t)len); p.Raw(q, len);
				if (!e) break;
				q = e + 1;
			}
			p.RdEnd(s); count++;
		}
		if (which & kRrA) {
			p.Name(s_host); p.U16(1); p.U16(flush | 1); p.U32(ttlShort);
			int s = p.RdStart(); p.Raw(&s_ip, 4); p.RdEnd(s); count++;
		}
		return count;
	}
	void MdnsSendTo(const Pkt& p, uint32_t ipNet, uint16_t port)
	{
		if (!p.ok || s_sockMdns < 0) return;
		SceNetSockaddrIn to = MakeAddr(ipNet, port);
		sceNetSendto(s_sockMdns, p.b, (size_t)p.n, 0, (SceNetSockaddr*)&to, sizeof(to));
	}
	uint32_t MdnsGroup()
	{
		uint32_t g = 0;
		sceNetInetPton(SCE_NET_AF_INET, "224.0.0.251", &g);
		return g;
	}
	void MdnsAnnounce(bool goodbye)
	{
		Pkt p;
		p.U16(0); p.U16(0x8400); p.U16(0); p.U16(0); p.U16(0); p.U16(0);
		int an = AddRecords(p, kRrPtr | kRrSrv | kRrTxt | kRrA, goodbye, false);
		p.b[6] = (uint8_t)(an >> 8); p.b[7] = (uint8_t)an;
		MdnsSendTo(p, MdnsGroup(), 5353);
	}

	bool ReadName(const uint8_t* pkt, int len, int& off, char* out, int cap)
	{
		int o = 0, pos = off, hops = 0;
		bool jumped = false;
		for (;;) {
			if (pos >= len) return false;
			uint8_t l = pkt[pos];
			if ((l & 0xC0) == 0xC0) {
				if (pos + 1 >= len || ++hops > 16) return false;
				int target = ((l & 0x3F) << 8) | pkt[pos + 1];
				if (!jumped) off = pos + 2;
				jumped = true;
				pos = target;
				continue;
			}
			if (l & 0xC0) return false;
			pos++;
			if (!l) break;
			if (pos + l > len) return false;
			if (o && o + 1 < cap) out[o++] = '.';
			for (int i = 0; i < l && o + 1 < cap; i++) {
				char c = (char)pkt[pos + i];
				out[o++] = (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
			}
			pos += l;
		}
		out[o] = 0;
		if (!jumped) off = pos;
		return true;
	}

	void MdnsHandle(const uint8_t* q, int len, uint32_t srcIp, uint16_t srcPort)
	{
		if (len < 12 || (q[2] & 0x80)) return;
		int qd = Be16(q + 4);
		int off = 12, which = 0;
		char name[256], inst[96], host[48];
		snprintf(inst, sizeof(inst), "%s", s_instFull);
		for (char* c = inst; *c; c++) if (*c >= 'A' && *c <= 'Z') *c = (char)(*c + 32);
		snprintf(host, sizeof(host), "%s", s_host);
		for (char* c = host; *c; c++) if (*c >= 'A' && *c <= 'Z') *c = (char)(*c + 32);
		int qEnd = 12;
		for (int i = 0; i < qd && i < 16; i++) {
			if (!ReadName(q, len, off, name, sizeof(name)) || off + 4 > len) return;
			uint16_t type = Be16(q + off);
			off += 4;
			qEnd = off;
			bool any = type == 255;
			if (!strcmp(name, SvcRaop()) && (type == 12 || any)) which |= kRrPtr | kRrSrv | kRrTxt | kRrA;
			else if (!strcmp(name, inst) && (type == 33 || type == 16 || any)) which |= kRrSrv | kRrTxt | kRrA;
			else if (!strcmp(name, host) && (type == 1 || any)) which |= kRrA;
			else if (!strcmp(name, SvcList()) && (type == 12 || any)) which |= kRrServices;
		}
		if (!which) return;
		const bool legacy = srcPort != 5353;
		Pkt p;
		p.U16(legacy ? Be16(q) : 0); p.U16(0x8400);
		p.U16(legacy ? (uint32_t)qd : 0); p.U16(0); p.U16(0); p.U16(0);
		if (legacy) p.Raw(q + 12, qEnd - 12);
		int an = AddRecords(p, which, false, legacy);
		p.b[6] = (uint8_t)(an >> 8); p.b[7] = (uint8_t)an;
		if (legacy) MdnsSendTo(p, srcIp, srcPort);
		else MdnsSendTo(p, MdnsGroup(), 5353);
	}

	bool MdnsOpen()
	{
		int err = 0;
		s_sockMdns = UdpOpen("AirMoistMdns", 5353, true, &err);
		if (s_sockMdns < 0) { Log("[airmoist] mdns: bind 5353 failed 0x%x", err); return false; }
		SceNetIpMreq mr;
		mr.imr_multiaddr.s_addr = MdnsGroup();
		mr.imr_interface.s_addr = s_ip;
		int r = sceNetSetsockopt(s_sockMdns, SCE_NET_IPPROTO_IP, SCE_NET_IP_ADD_MEMBERSHIP, &mr, sizeof(mr));
		if (r < 0) {
			mr.imr_interface.s_addr = 0;
			r = sceNetSetsockopt(s_sockMdns, SCE_NET_IPPROTO_IP, SCE_NET_IP_ADD_MEMBERSHIP, &mr, sizeof(mr));
		}
		if (r < 0) { Log("[airmoist] mdns: join 224.0.0.251 failed 0x%x", r); CloseSock(s_sockMdns); return false; }
		SceNetInAddr ifa;
		ifa.s_addr = s_ip;
		sceNetSetsockopt(s_sockMdns, SCE_NET_IPPROTO_IP, SCE_NET_IP_MULTICAST_IF, &ifa, sizeof(ifa));
		int ttl = 255;
		if (sceNetSetsockopt(s_sockMdns, SCE_NET_IPPROTO_IP, SCE_NET_IP_MULTICAST_TTL, &ttl, sizeof(ttl)) < 0) {
			uint8_t t8 = 255;
			sceNetSetsockopt(s_sockMdns, SCE_NET_IPPROTO_IP, SCE_NET_IP_MULTICAST_TTL, &t8, sizeof(t8));
		}
		Log("[airmoist] mdns: advertising %s -> %s:%u", s_instFull, s_ipText, (unsigned)s_rtspPort);
		return true;
	}

	bool s_viaLoader = false;
	const char* SvcPath() { return "/data/GTA6Menu/airmoist.svc"; }
	void SvcWrite()
	{
		char line[96];
		int n = snprintf(line, sizeof(line), "%s %u %02X%02X%02X%02X%02X%02X\n", s_ipText, (unsigned)s_rtspPort,
			s_mac[0], s_mac[1], s_mac[2], s_mac[3], s_mac[4], s_mac[5]);
		int fd = sceKernelOpen(SvcPath(), SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0666);
		if (fd < 0) { Log("[airmoist] service file open failed 0x%x", fd); return; }
		sceKernelWrite(fd, line, (size_t)n);
		sceKernelClose(fd);
	}
	void SvcRemove() { sceKernelUnlink(SvcPath()); }

	const int kRtspBuf = 64 * 1024;

	struct Rtsp {
		SceNetId cli = -1;
		uint32_t peerIp = 0, localIp = 0;
		char* buf = nullptr;
		int have = 0;
		size_t skip = 0;
		const char* closeWhy = nullptr;
	};

	bool Header(const char* hdrs, const char* name, char* out, size_t cap)
	{
		size_t nl = strlen(name);
		const char* p = hdrs;
		while (p && *p) {
			const char* e = strstr(p, "\r\n");
			size_t ll = e ? (size_t)(e - p) : strlen(p);
			if (ll > nl && !strncasecmp(p, name, nl) && p[nl] == ':') {
				const char* v = p + nl + 1;
				while (*v == ' ') v++;
				size_t vl = ll - (size_t)(v - p);
				if (vl >= cap) vl = cap - 1;
				memcpy(out, v, vl);
				out[vl] = 0;
				return true;
			}
			p = e ? e + 2 : nullptr;
		}
		return false;
	}

	bool Param(const char* text, const char* key, uint32_t* v)
	{
		size_t kl = strlen(key);
		for (const char* p = text; (p = strstr(p, key)) != nullptr; p += kl) {
			if ((p == text || p[-1] == ';' || p[-1] == ' ') && p[kl] == '=') { *v = (uint32_t)strtoul(p + kl + 1, nullptr, 10); return true; }
		}
		return false;
	}

	void DmapParse(const uint8_t* d, size_t len, int depth)
	{
		size_t o = 0;
		while (o + 8 <= len) {
			const uint8_t* tag = d + o;
			uint32_t l = Be32(d + o + 4);
			if (l > len - o - 8) break;
			const char* v = (const char*)d + o + 8;
			if (!memcmp(tag, "mlit", 4) && depth < 4) DmapParse(d + o + 8, l, depth + 1);
			else if (!memcmp(tag, "asar", 4)) { Guard g(s_textLock); AsciiCopy(s_artist, sizeof(s_artist), v, l); }
			else if (!memcmp(tag, "minm", 4)) { Guard g(s_textLock); AsciiCopy(s_song, sizeof(s_song), v, l); }
			else if (!memcmp(tag, "asal", 4)) { Guard g(s_textLock); AsciiCopy(s_album, sizeof(s_album), v, l); }
			o += 8 + l;
		}
	}

	void SessionEnd(const char* why)
	{
		bool was = s_recording.exchange(false);
		JbReset();
		{
			Guard g(s_sessLock);
			s_sess = Session();
		}
		s_sessGen.fetch_add(1);
		{
			Guard g(s_textLock);
			s_device[0] = s_artist[0] = s_song[0] = s_album[0] = 0;
		}
		s_titleGen.fetch_add(1);
		if (s_state.load() == St_Connected) s_state.store(St_Waiting);
		Log("[airmoist] rtsp: sender %s%s", why, was ? " (was streaming)" : "");
	}

	bool HandleRequest(Rtsp& c, char* hdrs, const char* body, size_t bodyLen)
	{
		char method[24] = "", cseq[16] = "0", tmp[512];
		sscanf(hdrs, "%23s", method);
		Header(hdrs, "CSeq", cseq, sizeof(cseq));
		static char resp[4096];
		int n = snprintf(resp, sizeof(resp), "RTSP/1.0 200 OK\r\nCSeq: %s\r\nServer: AirTunes/105.1\r\n", cseq);

		if (Header(hdrs, "Apple-Challenge", tmp, sizeof(tmp))) {
			uint8_t msg[48] = {}, sig[256];
			int cl = Base64Decode(tmp, strlen(tmp), msg, 16);
			if (cl > 0) {
				int m = cl;
				memcpy(msg + m, &c.localIp, 4); m += 4;
				memcpy(msg + m, s_mac, 6); m += 6;
				if (m < 32) m = 32;
				uint64_t t0 = NowMs();
				if (RsaSign(msg, (size_t)m, sig)) {
					char b64[400];
					Base64Encode(sig, 256, b64, sizeof(b64), false);
					n += snprintf(resp + n, sizeof(resp) - n, "Apple-Response: %s\r\n", b64);
					Log("[airmoist] rtsp: Apple-Challenge signed (%llu ms)", (unsigned long long)(NowMs() - t0));
				}
			}
		}

		bool keep = true;
		if (!strcmp(method, "OPTIONS")) {
			n += snprintf(resp + n, sizeof(resp) - n, "Public: ANNOUNCE, SETUP, RECORD, PAUSE, FLUSH, TEARDOWN, OPTIONS, GET_PARAMETER, SET_PARAMETER\r\n");
		} else if (!strcmp(method, "ANNOUNCE")) {
			Session ns;
			ns.clientIp = c.peerIp;
			char line[1024], dev[64] = "", codecName[64] = "";
			const char* p = body;
			const char* end = body + bodyLen;
			while (p < end) {
				const char* e = p;
				while (e < end && *e != '\r' && *e != '\n') e++;
				size_t ll = (size_t)(e - p);
				if (ll >= sizeof(line)) ll = sizeof(line) - 1;
				memcpy(line, p, ll); line[ll] = 0;
				if (!strncmp(line, "a=rtpmap:", 9)) {
					const char* sp = strchr(line, ' ');
					if (sp) snprintf(codecName, sizeof(codecName), "%s", sp + 1);
				} else if (!strncmp(line, "a=fmtp:", 7)) {
					if (ParseAlacFmtp(line + 7, &ns.alac)) ns.codec = 1;
				} else if (!strncmp(line, "a=rsaaeskey:", 12)) {
					uint8_t ek[300];
					int el = Base64Decode(line + 12, strlen(line + 12), ek, sizeof(ek));
					uint64_t t0 = NowMs();
					int kl = el == 256 ? RsaOaepDecrypt(ek, 256, ns.key, sizeof(ns.key)) : -1;
					if (kl == 16) { ns.enc = true; Log("[airmoist] announce: AES key ok (%llu ms)", (unsigned long long)(NowMs() - t0)); }
					else Log("[airmoist] announce: AES key does not decrypt (%d bytes in, %d out)", el, kl);
				} else if (!strncmp(line, "a=aesiv:", 8)) {
					Base64Decode(line + 8, strlen(line + 8), ns.iv, sizeof(ns.iv));
				} else if (!strncmp(line, "i=", 2)) {
					AsciiCopy(dev, sizeof(dev), line + 2, strlen(line + 2));
				}
				while (e < end && (*e == '\r' || *e == '\n')) e++;
				p = e;
			}
			if (!strncasecmp(codecName, "AppleLossless", 13)) {
				if (ns.codec != 1) { ns.codec = 1; ns.alac = AlacConfig(); }
			} else if (!strncasecmp(codecName, "L16", 3)) {
				ns.codec = 2; ns.alac = AlacConfig();
			} else ns.codec = 0;
			if (!dev[0] && Header(hdrs, "X-Apple-Client-Name", tmp, sizeof(tmp))) AsciiCopy(dev, sizeof(dev), tmp, strlen(tmp));
			if (!dev[0]) { const uint8_t* b = (const uint8_t*)&c.peerIp; snprintf(dev, sizeof(dev), "%u.%u.%u.%u", b[0], b[1], b[2], b[3]); }
			Log("[airmoist] announce: codec \"%s\" (%s), %u frames/packet, %s, from \"%s\"", codecName, ns.codec == 1 ? "ALAC" : ns.codec == 2 ? "PCM" : "unsupported",
				(unsigned)ns.alac.frameLength, ns.enc ? "AES" : "clear", dev);
			if (!ns.codec) {
				n = snprintf(resp, sizeof(resp), "RTSP/1.0 415 Unsupported Media Type\r\nCSeq: %s\r\nServer: AirTunes/105.1\r\n", cseq);
			} else {
				s_recording.store(false);
				JbReset();
				{ Guard g(s_sessLock); s_sess = ns; }
				s_sessGen.fetch_add(1);
				{ Guard g(s_textLock); snprintf(s_device, sizeof(s_device), "%s", dev); s_artist[0] = s_song[0] = s_album[0] = 0; }
				s_titleGen.fetch_add(1);
				s_state.store(St_Connected);
			}
		} else if (!strcmp(method, "SETUP")) {
			if (Header(hdrs, "Transport", tmp, sizeof(tmp))) {
				uint32_t cp = 0, tp = 0;
				Param(tmp, "control_port", &cp);
				Param(tmp, "timing_port", &tp);
				{ Guard g(s_sessLock); s_sess.clientCtrl = (uint16_t)cp; s_sess.clientTiming = (uint16_t)tp; s_sess.clientIp = c.peerIp; }
				s_sessGen.fetch_add(1);
				Log("[airmoist] setup: sender control %u timing %u -> audio %u control %u timing %u", cp, tp, (unsigned)s_audioPort, (unsigned)s_ctrlPort, (unsigned)s_timingPort);
			}
			n += snprintf(resp + n, sizeof(resp) - n,
				"Transport: RTP/AVP/UDP;unicast;mode=record;server_port=%u;control_port=%u;timing_port=%u\r\nSession: 1\r\nAudio-Jack-Status: connected; type=analog\r\n",
				(unsigned)s_audioPort, (unsigned)s_ctrlPort, (unsigned)s_timingPort);
		} else if (!strcmp(method, "RECORD")) {
			uint32_t seq = 0;
			bool hs = Header(hdrs, "RTP-Info", tmp, sizeof(tmp)) && Param(tmp, "seq", &seq);
			JbFlush(hs, (uint16_t)seq);
			s_recording.store(true);
			n += snprintf(resp + n, sizeof(resp) - n, "Audio-Latency: 11025\r\n");
			Log("[airmoist] record: streaming (seq %u)", seq);
		} else if (!strcmp(method, "FLUSH")) {
			uint32_t seq = 0;
			bool hs = Header(hdrs, "RTP-Info", tmp, sizeof(tmp)) && Param(tmp, "seq", &seq);
			JbFlush(hs, (uint16_t)seq);
			Log("[airmoist] flush (seq %u)", seq);
		} else if (!strcmp(method, "SET_PARAMETER")) {
			char ct[96] = "";
			Header(hdrs, "Content-Type", ct, sizeof(ct));
			if (!strncasecmp(ct, "text/parameters", 15)) {
				char text[256];
				size_t tl = bodyLen < sizeof(text) - 1 ? bodyLen : sizeof(text) - 1;
				memcpy(text, body, tl); text[tl] = 0;
				const char* v = strstr(text, "volume:");
				if (v) {
					float db = strtof(v + 7, nullptr);
					float gain = db <= -144.0f ? 0.0f : powf(10.0f, (db < -30.0f ? -30.0f : db > 0.0f ? 0.0f : db) / 20.0f);
					s_volDb.store(db);
					s_gain.store(gain);
					Log("[airmoist] volume %.2f dB (gain %.3f)", db, gain);
				}
			} else if (!strncasecmp(ct, "application/x-dmap-tagged", 25)) {
				DmapParse((const uint8_t*)body, bodyLen, 0);
				s_titleGen.fetch_add(1);
				char a[96], t[96], al[96];
				{ Guard g(s_textLock); memcpy(a, s_artist, sizeof(a)); memcpy(t, s_song, sizeof(t)); memcpy(al, s_album, sizeof(al)); }
				Log("[airmoist] now playing %s - %s (%s)", a, t, al);
			}
		} else if (!strcmp(method, "GET_PARAMETER")) {
			char b2[64];
			int bl = snprintf(b2, sizeof(b2), "volume: %.6f\r\n", s_volDb.load());
			n += snprintf(resp + n, sizeof(resp) - n, "Content-Type: text/parameters\r\nContent-Length: %d\r\n\r\n%s", bl, b2);
			return SendAll(c.cli, resp, (size_t)n);
		} else if (!strcmp(method, "TEARDOWN")) {
			n += snprintf(resp + n, sizeof(resp) - n, "Connection: close\r\n");
			keep = false;
		} else if (!strcmp(method, "PAUSE")) {
			JbFlush(false, 0);
		} else {
			Log("[airmoist] rtsp: %s not implemented", method);
			n = snprintf(resp, sizeof(resp), "RTSP/1.0 501 Not Implemented\r\nCSeq: %s\r\nServer: AirTunes/105.1\r\n", cseq);
		}
		if (n >= (int)sizeof(resp) - 3) n = (int)sizeof(resp) - 3;
		n += snprintf(resp + n, sizeof(resp) - n, "\r\n");
		bool ok = SendAll(c.cli, resp, (size_t)n);
		if (!keep) c.closeWhy = "stopped (TEARDOWN)";
		return ok && keep;
	}

	void CloseClient(Rtsp& c, const char* why)
	{
		if (c.cli < 0) return;
		CloseSock(c.cli);
		c.have = 0; c.skip = 0;
		SessionEnd(c.closeWhy ? c.closeWhy : why);
		c.closeWhy = nullptr;
	}

	bool s_rtspInline = false;

	static Rtsp s_rc;
	static uint64_t s_rcBeat = 0;
	bool RtspBegin()
	{
		s_rc = Rtsp();
		s_rc.buf = (char*)malloc(kRtspBuf + 1);
		s_rcBeat = 0;
		if (!s_rc.buf) { SetError("out of memory (rtsp)"); return false; }
		return true;
	}
	void RtspEnd()
	{
		if (s_rc.cli >= 0) CloseClient(s_rc, "closed (AirMoist off)");
		free(s_rc.buf);
		s_rc.buf = nullptr;
	}

	bool RtspStep()
	{
		Rtsp& c = s_rc;
		uint64_t& nextBeat = s_rcBeat;
			if (s_rtspInline) {
				if (!s_enabled.load()) { s_stop.store(true); return true; }
				uint64_t t = NowMs();
				if (s_viaLoader && t >= nextBeat) { SvcWrite(); nextBeat = t + 2000; }
			}
			bool idle = true;

			SceNetSockaddrIn pa;
			SceNetSocklen_t pl = sizeof(pa);
			SceNetId ns = sceNetAccept(s_sockRtsp, (SceNetSockaddr*)&pa, &pl);
			if (ns >= 0) {
				if (c.cli >= 0) CloseClient(c, "replaced by a new sender");
				c.cli = ns; c.have = 0; c.skip = 0;
				c.peerIp = pa.sin_addr.s_addr;
				SetNb(ns);
				int one = 1;
				sceNetSetsockopt(ns, SCE_NET_IPPROTO_TCP, SCE_NET_TCP_NODELAY, &one, sizeof(one));
				SceNetSockaddrIn la;
				SceNetSocklen_t ll = sizeof(la);
				c.localIp = sceNetGetsockname(ns, (SceNetSockaddr*)&la, &ll) >= 0 ? la.sin_addr.s_addr : s_ip;
				const uint8_t* b = (const uint8_t*)&c.peerIp;
				Log("[airmoist] rtsp: sender %u.%u.%u.%u connected", b[0], b[1], b[2], b[3]);
				idle = false;
			}
			if (c.cli >= 0) {
				int r = sceNetRecv(c.cli, c.buf + c.have, (size_t)(kRtspBuf - c.have), 0);
				if (r > 0) {
					idle = false;
					if (c.skip) {
						size_t d = (size_t)r < c.skip ? (size_t)r : c.skip;
						c.skip -= d;
						memmove(c.buf + c.have, c.buf + c.have + d, (size_t)r - d);
						r -= (int)d;
					}
					c.have += r;
					c.buf[c.have] = 0;

					for (;;) {
						char* he = strstr(c.buf, "\r\n\r\n");
						if (!he) {
							if (c.have >= kRtspBuf) { CloseClient(c, "sent a request too big"); }
							break;
						}
						int hl = (int)(he - c.buf) + 4;
						char clen[16] = "0";
						*he = 0;
						Header(c.buf, "Content-Length", clen, sizeof(clen));
						long bl = strtol(clen, nullptr, 10);
						if (bl < 0) bl = 0;
						if (hl + bl > kRtspBuf) {
							size_t inBuf = (size_t)(c.have - hl);
							c.skip = (size_t)bl - inBuf;
							Log("[airmoist] rtsp: %ld-byte body skipped", bl);
							bool ok = HandleRequest(c, c.buf, he, 0);
							c.have = 0; c.buf[0] = 0;
							if (!ok) CloseClient(c, "disconnected");
							break;
						}
						if (c.have < hl + bl) { *he = '\r'; break; }
						char save = c.buf[hl + bl];
						c.buf[hl + bl] = 0;
						bool ok = HandleRequest(c, c.buf, c.buf + hl, (size_t)bl);
						c.buf[hl + bl] = save;
						if (!ok) { CloseClient(c, "disconnected"); break; }
						memmove(c.buf, c.buf + hl + bl, (size_t)(c.have - hl - bl));
						c.have -= hl + (int)bl;
						c.buf[c.have] = 0;
					}
				} else if (r == 0 || (r < 0 && r != SCE_NET_ERROR_EAGAIN)) {
					CloseClient(c, "disconnected");
				}
			}
			return idle;
	}
	void* RtspMain(void*)
	{
		if (!RtspBegin()) return nullptr;
		while (!s_stop.load()) if (RtspStep()) sceKernelUsleep(20 * 1000);
		RtspEnd();
		return nullptr;
	}

	void* AudioMain(void*)
	{
		uint8_t* pkt = (uint8_t*)malloc(2048);
		int16_t* pcm = nullptr;
		int pcmFrames = 0;
		Alac alac;
		Aes128 aes;
		Session ss;
		uint32_t gen = ~0u;
		uint16_t resendSeq = 0;
		uint64_t lastBad = 0;
		int bad = 0;
		if (!pkt) { SetError("out of memory (audio)"); return nullptr; }
		while (!s_stop.load()) {
			if (s_sessGen.load() != gen) {
				gen = s_sessGen.load();
				{ Guard g(s_sessLock); ss = s_sess; }
				if (ss.codec) {
					int fl = (int)ss.alac.frameLength;
					bool ok = (ss.codec != 1 || alac.Init(ss.alac)) && JbAlloc(fl);
					if (ok && fl != pcmFrames) { free(pcm); pcm = (int16_t*)malloc((size_t)fl * 4); pcmFrames = pcm ? fl : 0; }
					if (!ok || !pcm) { Log("[airmoist] audio: out of memory for %d-frame packets", fl); ss.codec = 0; }
					if (ss.enc) aes.SetKey(ss.key);
				}
			}
			bool got = false;
			for (int sockIdx = 0; sockIdx < 3; sockIdx++) {
				SceNetId s = sockIdx == 0 ? s_sockAudio : sockIdx == 1 ? s_sockCtrl : s_sockTiming;
				if (s < 0) continue;
				for (int burst = 0; burst < 32; burst++) {
					SceNetSockaddrIn from;
					SceNetSocklen_t fl = sizeof(from);
					int r = sceNetRecvfrom(s, pkt, 2048, 0, (SceNetSockaddr*)&from, &fl);
					if (r <= 0) break;
					got = true;
					if (r < 4) continue;
					uint8_t type = pkt[1] & 0x7F;
					if (sockIdx == 2) {
						if (type == 0x52 && r >= 32) {
							uint8_t rep[32];
							memcpy(rep, pkt, 32);
							rep[1] = 0xD3;
							memcpy(rep + 8, pkt + 24, 8);
							SceKernelTimeval tv;
							sceKernelGettimeofday(&tv);
							uint32_t sec = (uint32_t)tv.tv_sec + 2208988800u;
							uint32_t frac = (uint32_t)(((uint64_t)tv.tv_usec << 32) / 1000000u);
							uint8_t ts[8] = { (uint8_t)(sec >> 24), (uint8_t)(sec >> 16), (uint8_t)(sec >> 8), (uint8_t)sec,
							                  (uint8_t)(frac >> 24), (uint8_t)(frac >> 16), (uint8_t)(frac >> 8), (uint8_t)frac };
							memcpy(rep + 16, ts, 8);
							memcpy(rep + 24, ts, 8);
							sceNetSendto(s, rep, 32, 0, (SceNetSockaddr*)&from, fl);
						}
						continue;
					}
					const uint8_t* rtp = pkt;
					int rlen = r;
					if (sockIdx == 1) {
						if (type != 0x56 || r < 16) continue;
						rtp = pkt + 4; rlen = r - 4;
						type = rtp[1] & 0x7F;
					}
					if (type != 0x60 || rlen <= 12 || !ss.codec || !pcm) continue;
					uint16_t seq = Be16(rtp + 2);
					uint8_t* pay = (uint8_t*)rtp + 12;
					int plen = rlen - 12;
					if (ss.enc) aes.CbcDecrypt(pay, (size_t)(plen & ~15), ss.iv);
					int frames;
					if (ss.codec == 1) frames = alac.Decode(pay, (size_t)plen, pcm);
					else {
						frames = plen / 4;
						if (frames > pcmFrames) frames = pcmFrames;
						for (int i = 0; i < frames * 2; i++) pcm[i] = (int16_t)Be16(pay + i * 2);
					}
					if (frames <= 0) {
						bad++;
						uint64_t now = NowMs();
						if (now - lastBad > 5000) { Log("[airmoist] audio: %d undecodable packet(s) (seq %u, %d bytes)", bad, (unsigned)seq, plen); lastBad = now; bad = 0; }
						continue;
					}
					uint16_t missFirst = 0;
					int miss = JbInsert(seq, pcm, frames, &missFirst);
					s_lastPacketMs.store(NowMs());
					if (miss > 0 && ss.clientCtrl && s_sockCtrl >= 0) {
						uint8_t rq[8] = { 0x80, 0xD5, (uint8_t)(resendSeq >> 8), (uint8_t)resendSeq,
						                  (uint8_t)(missFirst >> 8), (uint8_t)missFirst, (uint8_t)(miss >> 8), (uint8_t)miss };
						resendSeq++;
						SceNetSockaddrIn to = MakeAddr(ss.clientIp, ss.clientCtrl);
						sceNetSendto(s_sockCtrl, rq, sizeof(rq), 0, (SceNetSockaddr*)&to, sizeof(to));
					}
				}
			}
			bool rIdle = true;
			if (s_rtspInline) {
				if (!s_enabled.load()) { s_stop.store(true); break; }
				rIdle = RtspStep();
			}
			if (!got && rIdle) sceKernelUsleep(3000);
		}
		free(pcm);
		free(pkt);
		alac.Free();
		return nullptr;
	}

	bool StartThread(ScePthread* t, void* (*fn)(void*), const char* name, size_t stack)
	{
		ScePthreadAttr attr;
		scePthreadAttrInit(&attr);
		scePthreadAttrSetstacksize(&attr, stack);
		scePthreadAttrSetdetachstate(&attr, SCE_PTHREAD_CREATE_JOINABLE);
		int r = scePthreadCreate(t, &attr, fn, nullptr, name);
		scePthreadAttrDestroy(&attr);
		if (r != 0) Log("[airmoist] thread %s failed 0x%x", name, r);
		return r == 0;
	}

	void WaitWhileEnabled()
	{
		while (s_enabled.load()) sceKernelUsleep(100 * 1000);
	}

	void RunOnce()
	{
		s_stop.store(false);
		s_state.store(St_Starting);
		{ Guard g(s_textLock); s_err[0] = 0; }
		if (!LocalAddress()) { SetError("no network (console IP not found)"); WaitWhileEnabled(); return; }
		snprintf(s_instance, sizeof(s_instance), "%02X%02X%02X%02X%02X%02X@AirMoist", s_mac[0], s_mac[1], s_mac[2], s_mac[3], s_mac[4], s_mac[5]);
		snprintf(s_instFull, sizeof(s_instFull), "%s._raop._tcp.local", s_instance);
		snprintf(s_host, sizeof(s_host), "AirMoist-%02X%02X%02X.local", s_mac[3], s_mac[4], s_mac[5]);

		int err = 0;
		for (uint16_t port = 5000; port < 5010 && s_sockRtsp < 0; port++) {
			s_sockRtsp = TcpListen(port, &err);
			if (s_sockRtsp >= 0) s_rtspPort = port;
			else Log("[airmoist] rtsp: port %u busy (0x%x)", (unsigned)port, err);
		}
		s_sockAudio = UdpOpenPreferred("AirMoistAudio", 6000);
		s_sockCtrl = UdpOpenPreferred("AirMoistCtrl", 6001);
		s_sockTiming = UdpOpenPreferred("AirMoistTiming", 6002);
		bool ok = s_sockRtsp >= 0 && s_sockAudio >= 0 && s_sockCtrl >= 0 && s_sockTiming >= 0;
		if (ok) { s_audioPort = LocalPort(s_sockAudio); s_ctrlPort = LocalPort(s_sockCtrl); s_timingPort = LocalPort(s_sockTiming); }
		if (!ok) SetError("can't open the RTSP / UDP sockets (see menu.log)");
		s_viaLoader = false;
		if (ok && !MdnsOpen()) {
			s_viaLoader = true;
			SvcWrite();
			Log("[airmoist] mdns: handed to the loader (%s)", SvcPath());
		}

		ScePthread tRtsp = 0, tAudio = 0;
		bool upR = false, upA = false;
		if (ok) {

			s_rtspInline = s_viaLoader;
			if (s_rtspInline) { upA = upR = false; }
			else {
				upA = StartThread(&tAudio, AudioMain, "AirMoistAudio", 96 * 1024);
				upR = StartThread(&tRtsp, RtspMain, "AirMoistRtsp", 64 * 1024);
			}
			if (!s_rtspInline && (!upA || !upR)) { SetError("can't start threads"); ok = false; }
		}
		if (ok) {
			s_state.store(St_Waiting);
			if (s_rtspInline) {
				Log("[airmoist] speaker AirMoist on %s: rtsp %u + audio %u on one thread", s_ipText, (unsigned)s_rtspPort, (unsigned)s_audioPort);
				if (RtspBegin()) { AudioMain(nullptr); RtspEnd(); }
			}
			Log("[airmoist] speaker AirMoist on %s: rtsp %u, audio %u, control %u, timing %u", s_ipText, (unsigned)s_rtspPort,
				(unsigned)s_audioPort, (unsigned)s_ctrlPort, (unsigned)s_timingPort);
			uint8_t* q = (uint8_t*)malloc(1500);
			uint64_t start = NowMs(), nextAnn = start;
			int annCount = 0;
			while (s_enabled.load() && q) {
				uint64_t now = NowMs();
				if (s_viaLoader) {
					if (now >= nextAnn) { SvcWrite(); nextAnn = now + 2000; }
					sceKernelUsleep(100 * 1000);
					continue;
				}
				if (now >= nextAnn) {
					MdnsAnnounce(false);
					annCount++;
					nextAnn = now + (annCount == 1 ? 1000 : annCount == 2 ? 2000 : 60000);
				}
				bool got = false;
				for (int i = 0; i < 16; i++) {
					SceNetSockaddrIn from;
					SceNetSocklen_t fl = sizeof(from);
					int r = sceNetRecvfrom(s_sockMdns, q, 1500, 0, (SceNetSockaddr*)&from, &fl);
					if (r <= 0) break;
					got = true;
					MdnsHandle(q, r, from.sin_addr.s_addr, Hton16(from.sin_port));
				}
				if (!got) sceKernelUsleep(50 * 1000);
			}
			free(q);
			if (s_viaLoader) { SvcRemove(); Log("[airmoist] mdns: service file removed (loader sends the goodbye)"); }
			else {
				MdnsAnnounce(true);
				MdnsAnnounce(true);
				Log("[airmoist] mdns: goodbye sent");
			}
		} else {
			if (s_viaLoader) SvcRemove();
			WaitWhileEnabled();
		}
		s_stop.store(true);
		if (upR) scePthreadJoin(tRtsp, nullptr);
		if (upA) scePthreadJoin(tAudio, nullptr);
		CloseSock(s_sockMdns);
		CloseSock(s_sockRtsp);
		CloseSock(s_sockAudio);
		CloseSock(s_sockCtrl);
		CloseSock(s_sockTiming);
		s_recording.store(false);
		JbFree();
		{ Guard g(s_textLock); s_device[0] = s_artist[0] = s_song[0] = s_album[0] = 0; }
		s_titleGen.fetch_add(1);
		if (s_state.load() != St_Error || !s_enabled.load()) s_state.store(St_Off);
		Log("[airmoist] stopped, everything freed");
	}

	void* SupervisorMain(void*)
	{
		for (;;) {
			if (s_enabled.load()) RunOnce();
			s_mainUp.store(false);

			if (!s_enabled.load() || s_mainUp.exchange(true)) break;
		}
		return nullptr;
	}
}

void SetEnabled(bool on)
{
	s_enabled.store(on);
	if (!on || s_mainUp.exchange(true)) return;
	ScePthread t;
	ScePthreadAttr attr;
	scePthreadAttrInit(&attr);
	scePthreadAttrSetstacksize(&attr, 64 * 1024);
	scePthreadAttrSetdetachstate(&attr, SCE_PTHREAD_CREATE_DETACHED);
	int r = scePthreadCreate(&t, &attr, SupervisorMain, nullptr, "AirMoist");
	scePthreadAttrDestroy(&attr);
	if (r != 0) { s_mainUp.store(false); Log("[airmoist] supervisor thread failed 0x%x", r); }
	else Log("[airmoist] on");
}

bool Enabled() { return s_enabled.load(); }

bool Active()
{
	return s_recording.load() && NowMs() - s_lastPacketMs.load() < 3000;
}

int SampleRate() { return 44100; }

int Pull(int16_t* out, int frames)
{
	int done = 0;
	{
		Guard g(s_jbLock);
		if (s_slots && s_jbHave) {
			if (s_jbBuffering && (int16_t)(s_hiSeq - s_rdSeq) + 1 >= kStartDepth) s_jbBuffering = false;
			while (!s_jbBuffering && done < frames) {
				Slot& sl = s_slots[s_rdSeq % kSlots];
				int want = frames - done;
				if (sl.seq == (int32_t)s_rdSeq) {
					int n = sl.frames - s_rdOff;
					if (n > want) n = want;
					memcpy(out + done * 2, s_slotPcm + (size_t)(s_rdSeq % kSlots) * s_slotFrames * 2 + s_rdOff * 2, (size_t)n * 4);
					done += n; s_rdOff += n;
					if (s_rdOff >= sl.frames) { sl.seq = -1; s_rdSeq++; s_rdOff = 0; }
				} else if ((int16_t)(s_hiSeq - s_rdSeq) > 0) {
					int n = s_slotFrames - s_rdOff;
					if (n > want) n = want;
					memset(out + done * 2, 0, (size_t)n * 4);
					done += n; s_rdOff += n;
					if (s_rdOff >= s_slotFrames) { s_rdSeq++; s_rdOff = 0; }
				} else {
					s_jbBuffering = true;
				}
			}
		}
	}
	const float gain = s_gain.load();
	if (gain < 0.999f) {
		for (int i = 0; i < done * 2; i++) out[i] = (int16_t)(out[i] * gain);
	}
	if (done < frames) memset(out + done * 2, 0, (size_t)(frames - done) * 4);
	return frames;
}

uint32_t TitleGen() { return s_titleGen.load(); }

uint32_t Title(char* out, size_t cap)
{
	Guard g(s_textLock);
	if (s_artist[0] && s_song[0]) snprintf(out, cap, "%s - %s", s_artist, s_song);
	else if (s_song[0]) snprintf(out, cap, "%s", s_song);
	else snprintf(out, cap, "%s", s_device[0] ? s_device : "AirPlay");
	return s_titleGen.load();
}

void StatusLine(char* out, size_t cap)
{
	int st = s_state.load();
	Guard g(s_textLock);
	switch (st) {
	case St_Off: snprintf(out, cap, "AirMoist: off"); break;
	case St_Starting: snprintf(out, cap, "AirMoist: starting"); break;
	case St_Error: snprintf(out, cap, "AirMoist: %s", s_err); break;
	case St_Waiting: snprintf(out, cap, s_viaLoader ? "AirMoist: waiting for a device (%s, via loader)" : "AirMoist: waiting for a device (%s)", s_ipText); break;
	default:
		if (Active()) {
			if (s_artist[0] && s_song[0]) snprintf(out, cap, "AirMoist: playing: %s - %s", s_artist, s_song);
			else if (s_song[0]) snprintf(out, cap, "AirMoist: playing: %s", s_song);
			else snprintf(out, cap, "AirMoist: playing from %s", s_device);
		} else snprintf(out, cap, "AirMoist: connected: %s", s_device);
		break;
	}
}

void VolumeLine(char* out, size_t cap)
{
	float db = s_volDb.load();
	if (s_state.load() != St_Connected) snprintf(out, cap, "Volume: the sender's slider + Volume above");
	else if (db <= -144.0f) snprintf(out, cap, "Volume: muted on the sender");
	else snprintf(out, cap, "Volume: sender %.0f dB (+ Volume above)", db);
}
}
