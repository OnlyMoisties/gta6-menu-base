#include "XeMoRadio.h"
#include "Gta6.h"
#include "AirMoist.h"
#include "HudDraw.h"
#include "Log.h"
#include <kernel.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <atomic>

#define DR_MP3_IMPLEMENTATION
#include "dr_mp3.h"

namespace XeMoRadio {
namespace {
	const char* kDir() { return "/data/GTA6Menu/radio"; }
	const int kMaxTracks = 512, kPathLen = 256;

	uint64_t s_base = 0;
	uint64_t NowMs() { return sceKernelGetProcessTime() / 1000; }
	inline bool UserPtr(uint64_t p) { return p >= 0x10000 && p < 0x800000000000ull && !(p & 7); }

	char (*s_files)[kPathLen] = nullptr;
	std::atomic<int> s_count{-1}, s_cur{0}, s_volPct{70};
	std::atomic<bool> s_change{false};
	std::atomic<float> s_gain{0.70f};
	char s_now[192] = "";

	const uint32_t kRing = 16384;
	const uint32_t kFill = 8192;
	int16_t* s_ring = nullptr;
	std::atomic<int16_t*> s_ringLive{nullptr};
	std::atomic<uint32_t> s_w{0}, s_r{0}, s_flushTo{0};
	std::atomic<bool> s_flushReq{false};
	std::atomic<bool> s_feeding{false};
	std::atomic<int> s_outRate{44100};

	typedef uint64_t (*GenFrame_t)(uint64_t src);
	GenFrame_t s_origGen = nullptr;
	alignas(16) uint64_t s_vtCopy[0x110 / 8];
	uint64_t s_origVtAddr = 0, s_ourVtAddr = 0;
	uint64_t s_aPool = 0, s_aPoolBits = 0, s_aPoolPend = 0, s_aBufObj = 0, s_aFrameObj = 0;
	int s_inject = 0;
	std::atomic<int> s_stIdx{-1};
	std::atomic<uint32_t> s_lastFrame{0};
	int16_t s_block[256 * 2];

	std::atomic<uint32_t> s_stCallbacks{0}, s_stFrames{0}, s_stUnderruns{0}, s_stMuted{0}, s_stPulls{0}, s_cbTotal{0};

	void PullBlock(int16_t* out)
	{
		int16_t* ring = s_ringLive.load(std::memory_order_acquire);
		if (!ring || !s_feeding.load(std::memory_order_relaxed)) {
			memset(out, 0, 256 * 2 * sizeof(int16_t));
			s_stMuted.fetch_add(1, std::memory_order_relaxed);
			return;
		}
		uint32_t r = s_r.load(std::memory_order_relaxed);
		if (s_flushReq.exchange(false, std::memory_order_acquire)) {
			uint32_t f = s_flushTo.load(std::memory_order_relaxed);
			if ((int32_t)(f - r) > 0) r = f;
		}
		uint32_t w = s_w.load(std::memory_order_acquire);
		uint32_t avail = w - r;
		if (avail > kRing) { r = w; avail = 0; }
		uint32_t n = avail < 256 ? avail : 256;
		for (uint32_t i = 0; i < n; i++) {
			uint32_t k = ((r + i) & (kRing - 1)) * 2;
			out[i * 2] = ring[k]; out[i * 2 + 1] = ring[k + 1];
		}
		if (n < 256) {
			memset(out + n * 2, 0, (256 - n) * 2 * sizeof(int16_t));
			s_stUnderruns.fetch_add(1, std::memory_order_relaxed);
		}
		s_r.store(r + n, std::memory_order_release);
		s_stFrames.fetch_add(n, std::memory_order_relaxed);
	}

	uint64_t GenFrameHook(uint64_t src)
	{
		uint64_t ret = s_origGen(src);
		int idx = s_stIdx.load(std::memory_order_relaxed);
		if (idx < 0 || !(uint8_t)ret || *(volatile uint16_t*)(src + 0x34) != (uint16_t)idx) return ret;
		s_stCallbacks.fetch_add(1, std::memory_order_relaxed);
		s_cbTotal.fetch_add(1, std::memory_order_relaxed);
		uint64_t bo = *(volatile uint64_t*)s_aBufObj;
		if (!UserPtr(bo)) return ret;
		uint64_t bufs = *(volatile uint64_t*)(bo + 0x28);
		uint32_t chans = *(volatile uint16_t*)(src + 0x78);
		if (!UserPtr(bufs) || chans < 1 || chans > 4) return ret;
		uint64_t fo = *(volatile uint64_t*)s_aFrameObj;
		uint32_t fid = UserPtr(fo) ? *(volatile uint32_t*)(fo + 0x1548) : s_lastFrame.load(std::memory_order_relaxed) + 1;
		int16_t blk[256 * 2];
		if (s_lastFrame.exchange(fid) != fid) {
			PullBlock(blk);
			s_stPulls.fetch_add(1, std::memory_order_relaxed);
			memcpy(s_block, blk, sizeof(blk));
		} else {
			memcpy(blk, s_block, sizeof(blk));
		}
		const float g = s_gain.load(std::memory_order_relaxed) * (1.0f / 32768.0f);
		for (uint32_t c = 0; c < chans; c++) {
			uint16_t bi = *(volatile uint16_t*)(src + 8 + c * 2);
			if (bi == 0xFFFF) continue;
			float* d = (float*)(bufs + ((uint64_t)bi << 10));
			if (chans == 1) for (int i = 0; i < 256; i++) d[i] = (float)(blk[i * 2] + blk[i * 2 + 1]) * 0.5f * g;
			else { const int lr = c & 1; for (int i = 0; i < 256; i++) d[i] = (float)blk[i * 2 + lr] * g; }
		}
		return ret;
	}

	bool s_durReady = false;
	int s_durNext = 0;
	void LoadPlaylist()
	{
		if (!s_files) s_files = (char (*)[kPathLen])calloc(kMaxTracks, kPathLen);
		if (!s_files) { s_count.store(0); return; }
		int n = 0;
		int fd = sceKernelOpen(kDir(), SCE_KERNEL_O_RDONLY | SCE_KERNEL_O_DIRECTORY, 0);
		if (fd < 0) fd = sceKernelOpen(kDir(), SCE_KERNEL_O_RDONLY, 0);
		if (fd >= 0) {
			char* buf = (char*)malloc(65536);
			int got;
			while (buf && (got = sceKernelGetdents(fd, buf, 65536)) > 0) {
				for (int p = 0; p < got && n < kMaxTracks;) {
					SceKernelDirent* e = (SceKernelDirent*)(buf + p);
					if (!e->d_reclen) break;
					size_t len = strnlen(e->d_name, sizeof(e->d_name));
					if (len > 4 && !strcasecmp(e->d_name + len - 4, ".mp3")) snprintf(s_files[n++], kPathLen, "%s/%s", kDir(), e->d_name);
					p += e->d_reclen;
				}
			}
			free(buf);
			sceKernelClose(fd);
		}
		qsort(s_files, n, kPathLen, [](const void* a, const void* b) { return strcasecmp((const char*)a, (const char*)b); });
		if (n != s_count.load()) { s_durReady = false; s_durNext = 0; }
		s_count.store(n);
		Log("XeMoRadio: %d tracks in %s", n, kDir());
	}

	void Id3Text(const uint8_t* p, uint32_t len, char* out, size_t cap)
	{
		size_t o = 0;
		if (!len) { out[0] = 0; return; }
		uint8_t enc = p[0];
		p++; len--;
		if (enc == 1 || enc == 2) {
			uint32_t i = 0;
			bool be = enc == 2;
			if (len >= 2 && p[0] == 0xFF && p[1] == 0xFE) { be = false; i = 2; }
			else if (len >= 2 && p[0] == 0xFE && p[1] == 0xFF) { be = true; i = 2; }
			for (; i + 1 < len && o + 1 < cap; i += 2) {
				uint16_t c = be ? (uint16_t)(p[i] << 8 | p[i + 1]) : (uint16_t)(p[i] | p[i + 1] << 8);
				if (!c) break;
				if (c >= 32 && c < 127) out[o++] = (char)c;
			}
		} else {
			for (uint32_t i = 0; i < len && o + 1 < cap && p[i]; i++) out[o++] = (p[i] >= 32 && p[i] < 127) ? (char)p[i] : '?';
		}
		out[o] = 0;
	}

	void TrackTitle(const char* path, char* out, size_t cap)
	{
		char title[96] = "", artist[96] = "";
		FILE* f = fopen(path, "rb");
		if (f) {
			uint8_t h[10];
			if (fread(h, 1, 10, f) == 10 && !memcmp(h, "ID3", 3)) {
				uint32_t size = (h[6] & 0x7F) << 21 | (h[7] & 0x7F) << 14 | (h[8] & 0x7F) << 7 | (h[9] & 0x7F);
				if (size > 65536) size = 65536;
				uint8_t* tag = (uint8_t*)malloc(size);
				if (tag && fread(tag, 1, size, f) == size) {
					uint32_t p = 0;
					while (p + 10 <= size && tag[p]) {
						uint32_t fs = h[3] >= 4 ? ((tag[p + 4] & 0x7F) << 21 | (tag[p + 5] & 0x7F) << 14 | (tag[p + 6] & 0x7F) << 7 | (tag[p + 7] & 0x7F))
						                       : (uint32_t)(tag[p + 4] << 24 | tag[p + 5] << 16 | tag[p + 6] << 8 | tag[p + 7]);
						if (!fs || p + 10 + fs > size) break;
						if (!memcmp(tag + p, "TIT2", 4)) Id3Text(tag + p + 10, fs, title, sizeof(title));
						if (!memcmp(tag + p, "TPE1", 4)) Id3Text(tag + p + 10, fs, artist, sizeof(artist));
						p += 10 + fs;
					}
				}
				free(tag);
			}
			fclose(f);
		}
		if (title[0] && artist[0]) snprintf(out, cap, "%s - %s", artist, title);
		else if (title[0]) snprintf(out, cap, "%s", title);
		else {
			const char* b = strrchr(path, '/');
			snprintf(out, cap, "%s", b ? b + 1 : path);
			size_t l = strlen(out);
			if (l > 4 && !strcasecmp(out + l - 4, ".mp3")) out[l - 4] = 0;
		}
	}

	void SetNow(const char* fmt, const char* arg)
	{
		snprintf(s_now, sizeof(s_now), fmt, arg);
	}

	int* s_order = nullptr;
	int64_t* s_durMs = nullptr;
	std::atomic<bool> s_resync{true};
	int64_t s_totalMs = 0;
	int64_t s_shiftMs = 0;
	bool s_shiftLoaded = false;
	const char* kShiftFile() { return "/data/GTA6Menu/radio/station.txt"; }

	int64_t WallMs()
	{
		SceKernelTimeval tv;
		sceKernelGettimeofday(&tv);
		return (int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
	}
	void LoadShift()
	{
		s_shiftLoaded = true;
		int fd = sceKernelOpen(kShiftFile(), SCE_KERNEL_O_RDONLY, 0);
		if (fd < 0) return;
		char b[32] = {};
		sceKernelRead(fd, b, sizeof(b) - 1);
		sceKernelClose(fd);
		s_shiftMs = strtoll(b, nullptr, 10);
	}
	void SaveShift()
	{
		int fd = sceKernelOpen(kShiftFile(), SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
		if (fd < 0) return;
		char b[32];
		int n = snprintf(b, sizeof(b), "%lld\n", (long long)s_shiftMs);
		sceKernelWrite(fd, b, n);
		sceKernelClose(fd);
	}

	int64_t SlotStart(int count, int slot)
	{
		int64_t t = 0;
		for (int k = 0; k < slot && k < count; k++) t += s_durMs[s_order[k]];
		return t;
	}

	void AnchorTo(int count, int slot)
	{
		if (s_totalMs <= 0) return;
		int64_t now = WallMs() % s_totalMs;
		s_shiftMs = ((SlotStart(count, slot) - now) % s_totalMs + s_totalMs) % s_totalMs;
		SaveShift();
	}

	char* s_durCache = nullptr;
	bool s_durWrote = false;
	bool DurationsStep(int count, drmp3* mp3)
	{
		if (s_durReady) return true;
		if (!s_order) s_order = (int*)calloc(kMaxTracks, sizeof(int));
		if (!s_durMs) s_durMs = (int64_t*)calloc(kMaxTracks, sizeof(int64_t));
		if (!s_order || !s_durMs) return false;
		if (s_durNext == 0 && !s_durCache) {
			s_durCache = (char*)calloc(1, 65536);
			int cfd = sceKernelOpen("/data/GTA6Menu/radio/durations.txt", SCE_KERNEL_O_RDONLY, 0);
			if (cfd >= 0 && s_durCache) { sceKernelRead(cfd, s_durCache, 65535); sceKernelClose(cfd); }
			s_durWrote = false;
			s_totalMs = 0;
		}
		bool scanned = false;
		while (s_durNext < count) {
			int i = s_durNext;
			int64_t ms = 0;
			const char* hit = s_durCache ? strstr(s_durCache, s_files[i]) : nullptr;
			if (hit) {
				const char* q = hit;
				while (q > s_durCache && q[-1] != '\n') q--;
				ms = strtoll(q, nullptr, 10);
			}
			if (ms <= 0) {
				if (scanned) break;
				scanned = true;
				if (drmp3_init_file(mp3, s_files[i], nullptr)) {
					drmp3_uint64 frames = drmp3_get_pcm_frame_count(mp3);
					ms = mp3->sampleRate ? (int64_t)(frames * 1000 / mp3->sampleRate) : 0;
					drmp3_uninit(mp3);
				}
				s_durWrote = true;
			}
			s_durMs[i] = ms > 0 ? ms : 180000;
			s_totalMs += s_durMs[i];
			s_durNext++;
		}
		if (s_durNext < count) return false;
		if (s_durWrote) {
			int fd = sceKernelOpen("/data/GTA6Menu/radio/durations.txt", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
			if (fd >= 0) {
				char line[300];
				for (int i = 0; i < count; i++) { int n = snprintf(line, sizeof(line), "%lld %s\n", (long long)s_durMs[i], s_files[i]); sceKernelWrite(fd, line, n); }
				sceKernelClose(fd);
			}
		}
		free(s_durCache);
		s_durCache = nullptr;

		for (int i = 0; i < count; i++) s_order[i] = i;
		uint32_t r = 0x58654D6Fu;
		for (int i = count - 1; i > 0; i--) { r = r * 1664525u + 1013904223u; int j = (int)(r % (uint32_t)(i + 1)); int t = s_order[i]; s_order[i] = s_order[j]; s_order[j] = t; }
		s_durReady = true;
		Log("XeMoRadio: %d songs, %lld min of broadcast", count, (long long)(s_totalMs / 60000));
		return true;
	}

	void LivePosition(int count, int* slot, int64_t* offMs)
	{
		if (!s_shiftLoaded) LoadShift();
		int64_t t = s_totalMs > 0 ? (((WallMs() + s_shiftMs) % s_totalMs) + s_totalMs) % s_totalMs : 0;
		for (int k = 0; k < count; k++) {
			int64_t d = s_durMs[s_order[k]];
			if (t < d) { *slot = k; *offMs = t; return; }
			t -= d;
		}
		*slot = 0; *offMs = 0;
	}

	const int kChunk = 1152;
	drmp3* s_mp3 = nullptr;
	bool s_open = false, s_air = false, s_airWaitShown = false;
	int16_t* s_in = nullptr;
	int16_t* s_tmp = nullptr;
	int s_inCount = 0, s_fails = 0;
	double s_pos = 0;
	uint32_t s_airGen = 0;

	bool WriterBuffers()
	{
		if (s_ring) return true;
		s_ring = (int16_t*)calloc(kRing * 2, sizeof(int16_t));
		s_in = (int16_t*)calloc((kChunk + 2) * 2, sizeof(int16_t));
		s_tmp = (int16_t*)calloc(kChunk * 2, sizeof(int16_t));
		s_mp3 = (drmp3*)calloc(1, sizeof(drmp3));
		if (!s_ring || !s_in || !s_tmp || !s_mp3) {
			free(s_ring); free(s_in); free(s_tmp); free(s_mp3);
			s_ring = nullptr; s_in = s_tmp = nullptr; s_mp3 = nullptr;
			Log("XeMoRadio: out of memory");
			return false;
		}
		s_ringLive.store(s_ring, std::memory_order_release);
		return true;
	}

	void Flush()
	{
		s_flushTo.store(s_w.load(std::memory_order_relaxed), std::memory_order_relaxed);
		s_flushReq.store(true, std::memory_order_release);
	}
	void CloseSong() { if (s_open) { drmp3_uninit(s_mp3); s_open = false; } }

	bool OpenNextIfNeeded()
	{
		int count = s_count.load();
		bool airNow = AirMoist::Active();
		if (airNow != s_air) {
			s_air = airNow;
			if (s_air) {
				CloseSong();
				s_inCount = 0; s_pos = 0; s_airGen = 0;
				Flush();
				Log("XeMoRadio: [airmoist] AirPlay stream takes over the station");
			} else {
				s_resync.store(true); s_change.store(true);
				s_inCount = 0; s_pos = 0;
				Log("XeMoRadio: [airmoist] AirPlay stream ended, playlist back");
			}
		}
		if (s_air) {
			s_airWaitShown = false;
			if (AirMoist::TitleGen() != s_airGen) {
				char t[160];
				s_airGen = AirMoist::Title(t, sizeof(t));
				SetNow("XeMo Radio - AirMoist - %s", t);
			}
			return true;
		}
		if (count <= 0) {
			if (AirMoist::Enabled()) { if (!s_airWaitShown) { s_airWaitShown = true; SetNow("XeMo Radio - AirMoist: waiting for a device%s", ""); } }
			else SetNow("XeMo Radio - put .mp3 files in %s", kDir());
			return false;
		}
		if (!DurationsStep(count, s_mp3)) {
			char t[48];
			snprintf(t, sizeof(t), "%d/%d", s_durNext, count);
			SetNow("XeMo Radio - reading songs %s", t);
			return false;
		}
		bool changed = s_change.exchange(false);
		if (s_open && !changed) return true;
		s_airWaitShown = false;
		CloseSong();
		int64_t joinMs = 0;
		if (s_resync.exchange(false)) { int slot; LivePosition(count, &slot, &joinMs); s_cur.store(slot); }
		int slot = ((s_cur.load() % count) + count) % count;
		s_cur.store(slot);
		int idx = s_order[slot];
		if (!drmp3_init_file(s_mp3, s_files[idx], nullptr)) {
			Log("XeMoRadio: can't decode %s", s_files[idx]);
			if (++s_fails >= count) { SetNow("XeMo Radio - no playable songs%s", ""); s_fails = 0; return false; }
			s_cur.store(slot + 1); s_change.store(true);
			return false;
		}
		s_fails = 0;
		s_open = true;
		s_inCount = 0; s_pos = 0;
		Flush();
		if (joinMs > 0) drmp3_seek_to_pcm_frame(s_mp3, (drmp3_uint64)(joinMs * (int64_t)s_mp3->sampleRate / 1000));
		else AnchorTo(count, slot);
		char t[160];
		TrackTitle(s_files[idx], t, sizeof(t));
		SetNow("XeMo Radio - %s", t);
		Log("XeMoRadio: playing %d/%d %s (%u Hz, %u ch) from %llds", idx + 1, count, s_files[idx], s_mp3->sampleRate, s_mp3->channels, (long long)(joinMs / 1000));
		return true;
	}

	void Produce()
	{
		if (!OpenNextIfNeeded()) { s_feeding.store(false, std::memory_order_relaxed); return; }
		s_feeding.store(true, std::memory_order_relaxed);
		uint32_t w = s_w.load(std::memory_order_relaxed);
		uint32_t queued = w - s_r.load(std::memory_order_acquire);
		if (queued > kRing) queued = 0;
		if (queued >= kFill) return;
		uint32_t need = kFill - queued;
		const int outRate = s_outRate.load(std::memory_order_relaxed);
		const double step = (double)(s_air ? AirMoist::SampleRate() : (int)s_mp3->sampleRate) / outRate;
		bool ended = false;
		while (need > 0) {
			if (s_pos + 1 >= s_inCount) {

				if (s_inCount > 0) {
					int keep = (int)s_pos;
					if (keep > s_inCount - 1) keep = s_inCount - 1;
					s_in[0] = s_in[keep * 2]; s_in[1] = s_in[keep * 2 + 1];
					s_pos -= keep; s_inCount = 1;
				}
				drmp3_uint64 got;
				uint32_t chs;
				if (s_air) { got = (drmp3_uint64)AirMoist::Pull(s_tmp, kChunk); chs = 2; }
				else { got = drmp3_read_pcm_frames_s16(s_mp3, kChunk, s_tmp); chs = s_mp3->channels; }
				if (!got) { ended = true; break; }
				for (drmp3_uint64 i = 0; i < got; i++) {
					int16_t l = s_tmp[i * chs], r = chs > 1 ? s_tmp[i * chs + 1] : l;
					s_in[(s_inCount + i) * 2] = l; s_in[(s_inCount + i) * 2 + 1] = r;
				}
				s_inCount += (int)got;
				continue;
			}
			int i0 = (int)s_pos;
			double fr = s_pos - i0;
			uint32_t k = (w & (kRing - 1)) * 2;
			for (int c = 0; c < 2; c++) {
				int a = s_in[i0 * 2 + c], b = s_in[(i0 + 1) * 2 + c];
				s_ring[k + c] = (int16_t)(a + (b - a) * fr);
			}
			w++; need--;
			s_pos += step;
		}
		s_w.store(w, std::memory_order_release);
		if (ended && !s_air) { s_cur.store(s_cur.load() + 1); s_change.store(true); }
	}

	struct Station { uint32_t hash; const char* name; };
	const Station kStations[] = {
		{ (uint32_t)0xF3992334u, "AfroBank FM" }, { (uint32_t)0xF2082835u, "Back Country Radio" }, { (uint32_t)0x5869FB39u, "The Chamber 106.6" },
		{ (uint32_t)0xE3D4F136u, "Circoloco Records Radio" }, { (uint32_t)0xA9A65866u, "Cocoteo FM" }, { (uint32_t)0xCBC02B72u, "Dirty South Classics" },
		{ (uint32_t)0x6C585BECu, "Emotion 98.3" }, { (uint32_t)0x89290E4Eu, "Flash FM" }, { (uint32_t)0xBD3EE99Fu, "Gloriana Blues Radio" },
		{ (uint32_t)0xBD4F1E73u, "Honey FM" }, { (uint32_t)0xEF31C3E4u, "unknown 130" }, { (uint32_t)0x1E46DD6Fu, "Radio La Ola" },
		{ (uint32_t)0x0D1D1DEFu, "unknown 160" }, { (uint32_t)0xFD094486u, "Thrillbilly Mud Club Radio" }, { (uint32_t)0x2D31AB60u, "Radio On-U" },
		{ (uint32_t)0xCBECB4F9u, "Stockyard FM" }, { (uint32_t)0x52D5C2C4u, "Symphony FM" }, { (uint32_t)0x914C61B6u, "unknown 1d8" },
		{ (uint32_t)0x6C6E7C4Au, "unknown 1d8 (2nd)" }, { (uint32_t)0xCBCA9AA8u, "The Wipe" }, { (uint32_t)0xA7E557A1u, "VCRR" },
		{ (uint32_t)0xF7AA5DA0u, "Vice City FM" }, { (uint32_t)0xC93A6878u, "V-Rock" }, { (uint32_t)0x8AA15692u, "WKTT" }, { (uint32_t)0xACBC6409u, "unknown 268" },
	};
	const int kStationCount = sizeof(kStations) / sizeof(kStations[0]);
	const int kWkttSlot = 23;
}

void Init(uint64_t ebootBase)
{
	s_base = ebootBase;
	snprintf(s_now, sizeof(s_now), "XeMo Radio - off");

	s_origVtAddr = s_base + 0xA395598;
	s_aPool = s_base + 0xDD33F80;
	s_aPoolBits = s_base + 0xDD2CBB0;
	s_aPoolPend = s_base + 0xDD2D658;
	s_aBufObj = s_base + 0xDD42B98;
	s_aFrameObj = s_base + 0xE7BB860;
}

int TrackCount() { return s_count.load(); }
void SetVolume(int pct)
{
	pct = pct < 0 ? 0 : pct > 100 ? 100 : pct;
	s_volPct.store(pct);
	s_gain.store(pct / 100.0f);
}
void Next() { s_cur.store(s_cur.load() + 1); s_change.store(true); }
void Prev() { s_cur.store(s_cur.load() - 1); s_change.store(true); }
const char* NowPlaying() { return s_now; }

namespace {
	std::atomic<bool> s_takeover{true};
	const int kDefaultSlot = 13;
	std::atomic<int> s_slot{kDefaultSlot};
	uint32_t s_lastStation = 0;
	uint64_t s_stationMs = 0;
}

uint64_t PlayerRadio()
{
	if (!s_base) return 0;
	SceKernelVirtualQueryInfo info;
	uint64_t slot = s_base + 0xDCEC6C0;
	if (sceKernelVirtualQuery((void*)slot, 0, &info, sizeof(info)) < 0 || !info.isCommitted) return 0;
	uint64_t R = *(volatile uint64_t*)slot;
	if (!R) return 0;
	uint64_t pr = ((uint64_t (*)(uint64_t))(s_base + 0x45149A0))(R);
	if (!pr || sceKernelVirtualQuery((void*)(pr + 0x380), 0, &info, sizeof(info)) < 0 || !info.isCommitted) return 0;
	return pr;
}
bool GameRadioOn()
{
	uint64_t pr = PlayerRadio();
	return pr && *(volatile uint32_t*)(pr + 0x38C) != 0;
}
uint32_t GameStation()
{
	uint64_t pr = PlayerRadio();
	return pr ? *(volatile uint32_t*)(pr + 0x380) : 0;
}
const char* GameStationName()
{
	uint32_t h = GameStation();
	for (int k = 0; k < kStationCount; k++) if (kStations[k].hash == h) return kStations[k].name;
	return "";
}

namespace {
	uint64_t RadioMgr()
	{
		if (!s_base) return 0;
		SceKernelVirtualQueryInfo info;
		uint64_t slot = s_base + 0xDCEC6C0;
		if (sceKernelVirtualQuery((void*)slot, 0, &info, sizeof(info)) < 0 || !info.isCommitted) return 0;
		uint64_t R = *(volatile uint64_t*)slot;
		return UserPtr(R) ? R : 0;
	}

	uint64_t FindStation(uint64_t R, uint32_t hash, uint64_t* desc)
	{
		int32_t n = *(volatile int32_t*)(R + 0x840);
		if (n < 0) n = 0;
		if (n > 255) n = 255;
		for (int i = 0; i < n; i++) {
			uint64_t st = *(volatile uint64_t*)(R + 0x40 + 8 * i);
			if (!UserPtr(st)) continue;
			uint64_t d = *(volatile uint64_t*)(st + 0x368);
			if (!UserPtr(d)) continue;
			if (*(volatile uint32_t*)(d + 8) == hash) { if (desc) *desc = d; return st; }
		}
		return 0;
	}

	uint64_t s_unhidDesc = 0, s_unhidMgr = 0;
	uint32_t s_savedFlags = 0, s_savedOrder = 0;
	const uint32_t kOrderLast = 99000;
	bool DescWritable(uint64_t d)
	{
		SceKernelVirtualQueryInfo info;
		return sceKernelVirtualQuery((void*)d, 0, &info, sizeof(info)) >= 0 && info.isCommitted && (info.protection & SCE_KERNEL_PROT_CPU_WRITE);
	}

	void RestoreHidden()
	{
		return;
		if (!s_unhidDesc) return;
		if (DescWritable(s_unhidDesc)) {
			volatile uint32_t* f = (volatile uint32_t*)(s_unhidDesc + 1);
			*f = (*f & ~0x30u) | s_savedFlags;
			if (*(volatile uint32_t*)(s_unhidDesc + 0xC) == kOrderLast) *(volatile uint32_t*)(s_unhidDesc + 0xC) = s_savedOrder;
			if (s_unhidMgr) *(volatile uint8_t*)(s_unhidMgr + 0x978) = 1;
			Log("XeMoRadio: station slot hidden again (flags %x order %u)", s_savedFlags, s_savedOrder);
		}
		s_unhidDesc = s_unhidMgr = 0;
	}
	void KeepUnhidden(uint64_t R, uint64_t d)
	{
		if (!d || !DescWritable(d)) return;
		volatile uint32_t* f = (volatile uint32_t*)(d + 1);
		uint32_t flags = *f;
		if (d != s_unhidDesc) {
			if (!(flags & 0x30)) return;
			RestoreHidden();
			s_unhidDesc = d; s_unhidMgr = R;
			s_savedFlags = flags & 0x30;
			s_savedOrder = *(volatile uint32_t*)(d + 0xC);
		} else if (!(flags & 0x30) && *(volatile uint32_t*)(d + 0xC) == kOrderLast) {
			return;
		}
		*f = flags & ~0x30u;
		*(volatile uint32_t*)(d + 0xC) = kOrderLast;
		*(volatile uint8_t*)(R + 0x978) = 1;
		Log("XeMoRadio: station slot unhidden: flags %x -> %x, order %u -> %u", flags, flags & ~0x30u, s_savedOrder, kOrderLast);
	}
}

namespace {
	bool InjectSetup()
	{
		if (s_inject) return s_inject > 0;
		SceKernelVirtualQueryInfo info;
		uint64_t tbl = s_origVtAddr - 0x10;
		if (sceKernelVirtualQuery((void*)tbl, 0, &info, sizeof(info)) < 0 || !info.isCommitted ||
			sceKernelVirtualQuery((void*)s_aPool, 0, &info, sizeof(info)) < 0 || !info.isCommitted) return false;
		uint64_t v0 = *(volatile uint64_t*)s_origVtAddr, v1 = *(volatile uint64_t*)(s_origVtAddr + 8);
		if (v0 != s_base + 0x6049F0 || v1 != s_base + 0x83732C0) {
			s_inject = -1;
			Log("XeMoRadio: wave player table %llx holds %llx %llx: other game build, radio inject off",
				(unsigned long long)s_origVtAddr, (unsigned long long)v0, (unsigned long long)v1);
			return false;
		}
		memcpy(s_vtCopy, (const void*)tbl, sizeof(s_vtCopy));
		s_origGen = (GenFrame_t)v0;
		s_vtCopy[2] = (uint64_t)&GenFrameHook;
		s_ourVtAddr = (uint64_t)&s_vtCopy[2];
		s_inject = 1;
		Log("XeMoRadio: inject on, wave player table copied, GenerateFrame %llx -> %llx",
			(unsigned long long)v0, (unsigned long long)(uint64_t)&GenFrameHook);
		return true;
	}

	int HookSources(int idx)
	{
		uint64_t base = *(volatile uint64_t*)s_aPool;
		uint32_t count = *(volatile uint32_t*)(s_aPool + 8), stride = *(volatile uint32_t*)(s_aPool + 0xC);
		if (!UserPtr(base) || count > 0x800 || stride < 0x120 || stride > 0x2000) return -1;
		const volatile uint32_t* bits = (const volatile uint32_t*)s_aPoolBits;
		const volatile uint8_t* pend = (const volatile uint8_t*)s_aPoolPend;
		int ours = 0;
		for (uint32_t i = 0; i < count; i++) {
			if (!((bits[i >> 5] >> (i & 31)) & 1) || pend[i]) continue;
			uint64_t* src = (uint64_t*)(base + (uint64_t)i * stride);
			uint64_t vp = __atomic_load_n(src, __ATOMIC_ACQUIRE);
			if (vp != s_origVtAddr && vp != s_ourVtAddr) continue;
			bool mine = idx >= 0 && *(volatile uint16_t*)((uint64_t)src + 0x34) == (uint16_t)idx;
			uint64_t want = mine ? s_ourVtAddr : s_origVtAddr;
			if (vp != want) __atomic_compare_exchange_n(src, &vp, want, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
			ours += __atomic_load_n(src, __ATOMIC_ACQUIRE) == s_ourVtAddr;
		}
		return ours;
	}

	int s_prevIdx = -2, s_sources = 0;
	bool s_tunedOurs = false;
	uint64_t s_idxMs = 0;
	void StepInject(uint64_t now)
	{
		if (!InjectSetup()) return;
		bool on = s_takeover.load();
		uint32_t hash = kStations[s_slot.load()].hash;
		if (now - s_idxMs >= 500) {
			s_idxMs = now;
			int idx = -1;
			uint64_t R = on ? RadioMgr() : 0, desc = 0;
			uint64_t st = R ? FindStation(R, hash, &desc) : 0;
			if (st) {
				uint16_t v = *(volatile uint16_t*)(st + 8);
				if (v < 0xCD) idx = v;
				KeepUnhidden(R, desc);
			} else if (R) {
				static uint32_t s_dumpedFor = 0;
				if (s_dumpedFor != hash) {
					s_dumpedFor = hash;
					int32_t n = *(volatile int32_t*)(R + 0x840);
					Log("XeMoRadio: station %08x not in the radio manager list (%d entries):", hash, n);
					if (n > 255) n = 255;
					for (int i = 0; i < n; i++) {
						uint64_t e = *(volatile uint64_t*)(R + 0x40 + 8 * i);
						uint64_t d = UserPtr(e) ? *(volatile uint64_t*)(e + 0x368) : 0;
						Log("XeMoRadio:   [%d] st %llx idx %u desc %llx hash %08x flags %x", i, (unsigned long long)e,
							UserPtr(e) ? (unsigned)*(volatile uint16_t*)(e + 8) : 0u, (unsigned long long)d,
							UserPtr(d) ? *(volatile uint32_t*)(d + 8) : 0u, UserPtr(d) ? *(volatile uint32_t*)(d + 1) : 0u);
					}
				}
			}
			if (!on) RestoreHidden();
			s_tunedOurs = on && idx >= 0 && GameRadioOn() && GameStation() == hash;
			s_stIdx.store(idx);
			if (idx != s_prevIdx) {
				Log("XeMoRadio: station %08x index %d (was %d), hooked sources %d", hash, idx, s_prevIdx, s_sources);
				s_prevIdx = idx;
			}
		}

		uint32_t life = Gta6::LifeState();
		bool active = on && s_stIdx.load() >= 0 && life == 0 && s_tunedOurs && Gta6::InVehicle();
		static bool s_wasActive = false;
		if (active) {
			int n = HookSources(s_stIdx.load());
			if (n >= 0) s_sources = n;
		} else if (s_wasActive || s_sources > 0) {
			int n = HookSources(-1);
			Log("XeMoRadio: sources released (life %u, radio %d)", life, (int)GameRadioOn());
			s_sources = n > 0 ? n : 0;
		}
		s_wasActive = active;
	}

	uint64_t s_statMs = 0;
	int s_rateVotes = 0;
	void StepStats(uint64_t now)
	{
		if (now - s_statMs < 1000) return;
		uint64_t span = s_statMs ? now - s_statMs : 1000;
		s_statMs = now;
		uint32_t cb = s_stCallbacks.exchange(0), fr = s_stFrames.exchange(0), ur = s_stUnderruns.exchange(0), mu = s_stMuted.exchange(0);
		uint32_t pulls = s_stPulls.exchange(0);
		if (s_sources | cb) Log("XeMoRadio: 1s sources %d callbacks %u frames %u underruns %u muted %u", s_sources, cb, fr, ur, mu);
		if (pulls >= 150 && span >= 900 && span <= 1200) {
			uint32_t est = (uint32_t)((uint64_t)pulls * 256 * 1000 / span);
			int rate = est > 46050 ? 48000 : 44100;
			if (rate != s_outRate.load()) {
				if (++s_rateVotes >= 2) { s_outRate.store(rate); s_rateVotes = 0; Log("XeMoRadio: station consumes ~%u frames/s: rate %d", est, rate); }
			} else s_rateVotes = 0;
		}
	}

	uint32_t s_cbSeen = 0;
	uint64_t s_cbMs = 0;
	bool s_listening = false;
	void StepWriter(uint64_t now)
	{
		uint32_t cb = s_cbTotal.load(std::memory_order_relaxed);
		if (cb != s_cbSeen) { s_cbSeen = cb; s_cbMs = now; }
		bool listen = s_takeover.load() && s_stIdx.load() >= 0 && s_cbMs && now - s_cbMs < 1000;
		if (listen != s_listening) {
			s_listening = listen;
			if (listen) {
				if (s_count.load() <= 0 || !s_files) LoadPlaylist();
				s_resync.store(true); s_change.store(true);
				Log("XeMoRadio: tuned in");
			} else {
				s_feeding.store(false);
				CloseSong();
				s_air = false; s_inCount = 0; s_pos = 0;
				Log("XeMoRadio: tuned out");
				SetNow("XeMo Radio - off%s", "");
			}
		}
		if (!listen) return;
		if (!WriterBuffers()) return;
		Produce();
	}
}

bool Playing() { return s_feeding.load(); }
void Play()
{
	s_takeover.store(true);
	if (s_count.load() <= 0 || !s_files) LoadPlaylist();
}
void Stop() { s_takeover.store(false); s_stIdx.store(-1); }
void SetTakeover(bool on) { if (on) Play(); else Stop(); }
bool Takeover() { return s_takeover.load(); }

int StationSlotCount() { return kStationCount; }
int StationSlot() { return s_slot.load(); }
const char* StationSlotName(int k) { return k >= 0 && k < kStationCount ? kStations[k].name : ""; }

namespace {
	typedef bool (*TextGet_t)(uint64_t entry, uint64_t a, uint8_t* out);
	uint64_t* s_origVt = nullptr;
	uint64_t s_fakeVt[32];
	uint64_t s_nameTryMs = 0, s_nameEntry = 0;
	bool s_nameHooked = false;
	const char* s_stationName = nullptr;
}
static bool FakeTextGet(uint64_t entry, uint64_t a, uint8_t* out)
{
	bool r = ((TextGet_t)s_origVt[2])(entry, a, out);
	if (r && s_stationName) *(const char**)(out + 24) = s_stationName;
	return r;
}
static uint64_t TextLookup(uint32_t hash)
{
	uint64_t ctx = 0xFFFFFFFF00000000ull;
	uint8_t* lock = (uint8_t*)(s_base + 0xE76B330);
	((void (*)(uint8_t*))(s_base + 0x1050))(lock);
	uint64_t e = ((uint64_t (*)(uint64_t*, uint32_t, bool, uint64_t))(s_base + 0x1F6B340))(&ctx, hash, false, 0);
	((void (*)(uint8_t*))(s_base + 0x1000))(lock);
	return e;
}
static void UnhookName()
{
	if (!s_nameHooked) return;
	SceKernelVirtualQueryInfo info;
	if (s_nameEntry && sceKernelVirtualQuery((void*)s_nameEntry, 0, &info, sizeof(info)) >= 0 && info.isCommitted &&
		*(volatile uint64_t*)s_nameEntry == (uint64_t)s_fakeVt)
		*(volatile uint64_t*)s_nameEntry = (uint64_t)s_origVt;
	s_nameHooked = false;
	s_nameEntry = 0;
	Log("XeMoRadio: station tile name restored");
}

static void StepNameHook()
{
	if (!s_base || s_inject < 0) return;
	if (!s_takeover.load()) { UnhookName(); return; }
	if (s_nameHooked) return;
	uint64_t now = NowMs();
	if (now - s_nameTryMs < 2000) return;
	s_nameTryMs = now;
	if (!GameStation()) return;
	uint32_t hash = kStations[s_slot.load()].hash;
	uint64_t e = TextLookup(hash);
	if (!e) return;
	SceKernelVirtualQueryInfo info;
	uint64_t* vt = *(uint64_t**)e;
	if (!vt || sceKernelVirtualQuery((void*)vt, 0, &info, sizeof(info)) < 0 || !info.isCommitted) return;
	for (int i = 0; i < 32; i++) s_fakeVt[i] = vt[i];
	s_origVt = vt;
	s_stationName = "XeMo Radio";
	s_fakeVt[2] = (uint64_t)FakeTextGet;
	*(volatile uint64_t*)e = (uint64_t)s_fakeVt;
	s_nameEntry = e;
	s_nameHooked = true;
	Log("XeMoRadio: %08x tile renamed (entry %llx)", hash, (unsigned long long)e);
}

void SetStationSlot(int k)
{
	if (k < 0 || k >= kStationCount || k == s_slot.load()) return;
	s_slot.store(k);
	s_stIdx.store(-1);
	s_idxMs = 0;
	RestoreHidden();
	UnhookName();
	s_nameTryMs = 0;
	Log("XeMoRadio: station slot -> %s", kStations[k].name);
}

static void StepGameRadio(uint64_t now)
{
	if (now - s_stationMs < 250) return;
	s_stationMs = now;
	uint32_t st = GameStation();
	if (st != s_lastStation) { s_lastStation = st; Log("XeMoRadio: game radio tuned to %08x (%s)", st, GameStationName()); }
	bool on = GameRadioOn();
	bool onOurs = on && s_takeover.load() && st == kStations[s_slot.load()].hash;
	if (onOurs) HudDraw::SetNowPlaying(s_now);
	else {
		const char* name = GameStationName();
		HudDraw::SetNowPlaying(!on ? "" : name[0] ? name : "");
	}
}

void Tick()
{
	if (!s_base) return;
	uint64_t now = NowMs();
	StepInject(now);
	StepNameHook();
	StepWriter(now);
	StepGameRadio(now);
	StepStats(now);
}
}
