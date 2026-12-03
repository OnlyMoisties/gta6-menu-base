#include "AirMoistCodec.h"
#include <stdlib.h>
#include <string.h>
#include <atomic>

namespace AirMoistCodec {

namespace {
	struct Bits {
		const uint8_t* p;
		uint32_t pos, limit;
		uint64_t Load64() const
		{
			const uint8_t* q = p + (pos >> 3);
			return (uint64_t)q[0] << 56 | (uint64_t)q[1] << 48 | (uint64_t)q[2] << 40 | (uint64_t)q[3] << 32 |
			       (uint64_t)q[4] << 24 | (uint64_t)q[5] << 16 | (uint64_t)q[6] << 8 | (uint64_t)q[7];
		}
		uint32_t Peek32() const { return (uint32_t)((Load64() << (pos & 7)) >> 32); }
		uint32_t Read(uint32_t n)
		{
			if (!n) return 0;
			uint32_t v = (uint32_t)((Load64() << (pos & 7)) >> (64 - n));
			pos += n;
			return v;
		}
		bool Over() const { return pos > limit; }
	};

	inline uint32_t Lead(uint32_t x) { return x ? (uint32_t)__builtin_clz(x) : 32u; }
	inline uint32_t Lg3a(uint32_t x) { return 31u - Lead(x + 3); }
	inline int32_t SignOf(int32_t v) { return (int32_t)((uint32_t)(-v) >> 31) | (v >> 31); }
	inline int32_t SignExt(int32_t v, uint32_t shift) { return (int32_t)((uint32_t)v << shift) >> shift; }

	const uint32_t kQbShift = 9, kQb = 1u << 9, kMMulShift = 2, kMDenShift = kQbShift - kMMulShift - 1, kMOff = 1u << (kMDenShift - 2);
	const uint32_t kBitOff = 24, kMaxPrefix16 = 9, kMaxPrefix32 = 9, kMaxDataBits16 = 16, kMeanClamp = 0xFFFF;

	uint32_t Get32(Bits& b, uint32_t m, uint32_t k, uint32_t maxBits)
	{
		uint32_t s = b.Peek32();
		uint32_t pre = Lead(~s);
		if (pre >= kMaxPrefix32) {
			b.pos += kMaxPrefix32;
			return b.Read(maxBits);
		}
		b.pos += pre + 1;
		if (k == 1) return pre;
		uint32_t v = (uint32_t)(((uint64_t)s << (pre + 1)) & 0xFFFFFFFFu) >> (32 - k);
		b.pos += k - 1;
		uint32_t r = pre * m;
		if (v >= 2) { r += v - 1; b.pos += 1; }
		return r;
	}

	uint32_t Get16(Bits& b, uint32_t m, uint32_t k)
	{
		uint32_t s = b.Peek32();
		uint32_t pre = Lead(~s);
		if (pre >= kMaxPrefix16) {
			b.pos += kMaxPrefix16;
			return b.Read(kMaxDataBits16);
		}
		b.pos += pre + 1;
		uint32_t v = (uint32_t)(((uint64_t)s << (pre + 1)) & 0xFFFFFFFFu) >> (32 - k);
		b.pos += k;
		uint32_t r = pre * m + v - 1;
		if (v < 2) { r -= v - 1; b.pos -= 1; }
		return r;
	}

	bool DynDecomp(Bits& b, int32_t* out, uint32_t num, uint32_t maxBits, uint32_t mb0, uint32_t pb, uint32_t kb)
	{
		uint32_t mb = mb0, wb = (1u << kb) - 1, zmode = 0, c = 0;
		while (c < num) {
			if (b.Over()) return false;
			uint32_t m = mb >> kQbShift;
			uint32_t k = Lg3a(m);
			if (k > kb) k = kb;
			m = (1u << k) - 1;
			uint32_t n = Get32(b, m, k, maxBits);
			uint32_t nd = n + zmode;
			int32_t mul = -(int32_t)(nd & 1) | 1;
			out[c++] = (int32_t)((nd + 1) >> 1) * mul;
			mb = pb * (n + zmode) + mb - ((pb * mb) >> kQbShift);
			if (n > kMeanClamp) mb = kMeanClamp;
			zmode = 0;
			if (((mb << kMMulShift) < kQb) && c < num) {
				zmode = 1;
				k = Lead(mb) - kBitOff + ((mb + kMOff) >> kMDenShift);
				uint32_t mz = ((1u << k) - 1) & wb;
				n = Get16(b, mz, k);
				if (c + n > num) return false;
				for (uint32_t j = 0; j < n; j++) out[c++] = 0;
				if (n >= 65535) zmode = 0;
				mb = 0;
			}
		}
		return !b.Over();
	}

	void Unpredict(const int32_t* in, int32_t* out, int32_t num, int16_t* coefs, int32_t numActive, uint32_t chanBits, uint32_t denShift)
	{
		const uint32_t cs = 32 - chanBits;
		const int32_t denHalf = denShift ? 1 << (denShift - 1) : 0;
		out[0] = in[0];
		if (numActive == 0) {
			if (num > 1 && in != out) memcpy(out + 1, in + 1, (size_t)(num - 1) * sizeof(int32_t));
			return;
		}
		if (numActive == 31) {
			int32_t prev = out[0];
			for (int32_t j = 1; j < num; j++) { prev = SignExt(in[j] + prev, cs); out[j] = prev; }
			return;
		}
		for (int32_t j = 1; j <= numActive && j < num; j++) out[j] = SignExt(in[j] + out[j - 1], cs);
		const int32_t lim = numActive + 1;
		for (int32_t j = lim; j < num; j++) {
			const int32_t top = out[j - lim];
			const int32_t* po = out + j - 1;
			int32_t sum = 0;
			for (int32_t k = 0; k < numActive; k++) sum += coefs[k] * (po[-k] - top);
			int32_t del = in[j], del0 = del;
			int32_t sg = SignOf(del);
			del += top + ((sum + denHalf) >> denShift);
			out[j] = SignExt(del, cs);
			if (sg > 0) {
				for (int32_t k = numActive - 1; k >= 0; k--) {
					int32_t dd = top - po[-k];
					int32_t sgn = SignOf(dd);
					coefs[k] -= (int16_t)sgn;
					del0 -= (numActive - k) * ((sgn * dd) >> denShift);
					if (del0 <= 0) break;
				}
			} else if (sg < 0) {
				for (int32_t k = numActive - 1; k >= 0; k--) {
					int32_t dd = top - po[-k];
					int32_t sgn = -SignOf(dd);
					coefs[k] -= (int16_t)sgn;
					del0 -= (numActive - k) * ((sgn * dd) >> denShift);
					if (del0 >= 0) break;
				}
			}
		}
	}

	inline int16_t Clamp16(int32_t v) { return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); }
}

bool ParseAlacFmtp(const char* s, AlacConfig* c)
{
	uint32_t v[12];
	int n = 0;
	while (*s && n < 12) {
		while (*s == ' ' || *s == '\t') s++;
		if (*s < '0' || *s > '9') break;
		v[n++] = (uint32_t)strtoul(s, (char**)&s, 10);
	}
	if (n < 12) return false;
	c->frameLength = v[1]; c->compatibleVersion = (uint8_t)v[2]; c->bitDepth = (uint8_t)v[3];
	c->pb = (uint8_t)v[4]; c->mb = (uint8_t)v[5]; c->kb = (uint8_t)v[6]; c->numChannels = (uint8_t)v[7];
	c->maxRun = (uint16_t)v[8]; c->maxFrameBytes = v[9]; c->avgBitRate = v[10]; c->sampleRate = v[11];
	return c->frameLength > 0 && c->frameLength <= 4096 && c->bitDepth == 16 && c->numChannels >= 1 && c->numChannels <= 2 && c->kb <= 31;
}

Alac::~Alac() { Free(); }
void Alac::Free()
{
	free(m_mixU); free(m_mixV); free(m_pred); free(m_in);
	m_mixU = m_mixV = m_pred = nullptr;
	m_in = nullptr; m_inCap = 0;
}
bool Alac::Init(const AlacConfig& cfg)
{
	if (cfg.frameLength == 0 || cfg.frameLength > 4096 || cfg.bitDepth != 16) return false;
	if (m_mixU && cfg.frameLength == m_cfg.frameLength) { m_cfg = cfg; return true; }
	Free();
	m_cfg = cfg;
	m_mixU = (int32_t*)calloc(cfg.frameLength, sizeof(int32_t));
	m_mixV = (int32_t*)calloc(cfg.frameLength, sizeof(int32_t));
	m_pred = (int32_t*)calloc(cfg.frameLength, sizeof(int32_t));
	m_inCap = cfg.frameLength * 2 * 4 + 64;
	m_in = (uint8_t*)malloc(m_inCap + 16);
	if (!m_mixU || !m_mixV || !m_pred || !m_in) { Free(); return false; }
	return true;
}

int Alac::Decode(const uint8_t* in, size_t len, int16_t* out)
{
	if (!m_mixU || !len || len > m_inCap) return -1;
	uint8_t* buf = m_in;
	memcpy(buf, in, len);
	memset(buf + len, 0, 16);
	Bits b{ buf, 0, (uint32_t)(len * 8) };
	uint32_t numSamples = m_cfg.frameLength;
	int frames = -1;
	for (;;) {
		if (b.pos + 3 > b.limit) break;
		uint32_t tag = b.Read(3);
		if (tag == 0 || tag == 1 || tag == 3) {
			const int nch = tag == 1 ? 2 : 1;
			b.Read(4);
			if (b.Read(12) != 0) return -1;
			uint32_t hb = b.Read(4);
			uint32_t partial = hb >> 3, bytesShifted = (hb >> 1) & 3, escape = hb & 1;
			if (bytesShifted == 3) return -1;
			if (partial) { numSamples = b.Read(32); if (!numSamples || numSamples > m_cfg.frameLength) return -1; }
			int32_t* bufs[2] = { m_mixU, m_mixV };
			int32_t mixBits = 0, mixRes = 0;
			uint32_t shiftPos = 0;
			if (!escape) {
				mixBits = (int32_t)b.Read(8);
				mixRes = (int8_t)b.Read(8);
				uint32_t mode[2] = {}, den[2] = {}, pbf[2] = {}, num[2] = {};
				int16_t coefs[2][32];
				for (int ch = 0; ch < nch; ch++) {
					hb = b.Read(8); mode[ch] = hb >> 4; den[ch] = hb & 15;
					hb = b.Read(8); pbf[ch] = hb >> 5; num[ch] = hb & 31;
					for (uint32_t i = 0; i < num[ch]; i++) coefs[ch][i] = (int16_t)b.Read(16);
				}
				shiftPos = b.pos;
				if (bytesShifted) b.pos += bytesShifted * 8 * (uint32_t)nch * numSamples;
				uint32_t chanBits = m_cfg.bitDepth - bytesShifted * 8 + (nch == 2 ? 1 : 0);
				for (int ch = 0; ch < nch; ch++) {
					if (!DynDecomp(b, m_pred, numSamples, chanBits, m_cfg.mb, (m_cfg.pb * pbf[ch]) / 4, m_cfg.kb)) return -1;
					if (mode[ch] != 0) Unpredict(m_pred, m_pred, (int32_t)numSamples, nullptr, 31, chanBits, 0);
					Unpredict(m_pred, bufs[ch], (int32_t)numSamples, coefs[ch], (int32_t)num[ch], chanBits, den[ch]);
				}
			} else {
				bytesShifted = 0;
				for (uint32_t i = 0; i < numSamples; i++)
					for (int ch = 0; ch < nch; ch++) bufs[ch][i] = (int16_t)b.Read(16);
			}
			if (b.Over()) return -1;
			Bits sb{ buf, shiftPos, b.limit };
			const uint32_t sh = bytesShifted * 8;
			if (nch == 2) {
				for (uint32_t j = 0; j < numSamples; j++) {
					int32_t u = m_mixU[j], v = m_mixV[j], l, r;
					if (mixRes) { l = u + v - ((mixRes * v) >> mixBits); r = l - v; }
					else { l = u; r = v; }
					if (sh) { l = (int32_t)((uint32_t)l << sh) | (int32_t)sb.Read(sh); r = (int32_t)((uint32_t)r << sh) | (int32_t)sb.Read(sh); }
					out[j * 2] = Clamp16(l);
					out[j * 2 + 1] = Clamp16(r);
				}
			} else {
				for (uint32_t j = 0; j < numSamples; j++) {
					int32_t v = m_mixU[j];
					if (sh) v = (int32_t)((uint32_t)v << sh) | (int32_t)sb.Read(sh);
					out[j * 2] = out[j * 2 + 1] = Clamp16(v);
				}
			}
			frames = (int)numSamples;
			break;
		} else if (tag == 4) {
			b.Read(4);
			uint32_t align = b.Read(1), count = b.Read(8);
			if (count == 255) count += b.Read(8);
			if (align) b.pos = (b.pos + 7) & ~7u;
			b.pos += count * 8;
		} else if (tag == 6) {
			uint32_t count = b.Read(4);
			if (count == 15) count += b.Read(8) - 1;
			b.pos += count * 8;
		} else if (tag == 7) {
			break;
		} else {
			return -1;
		}
	}
	return frames;
}

namespace {
	uint8_t s_sbox[256], s_inv[256];
	std::atomic<bool> s_sboxReady{false};
	inline uint8_t Rotl8(uint8_t x, int s) { return (uint8_t)((x << s) | (x >> (8 - s))); }
	void InitSbox()
	{
		if (s_sboxReady.load()) return;
		uint8_t p = 1, q = 1;
		do {
			p = (uint8_t)(p ^ (p << 1) ^ ((p & 0x80) ? 0x1B : 0));
			q ^= (uint8_t)(q << 1); q ^= (uint8_t)(q << 2); q ^= (uint8_t)(q << 4);
			if (q & 0x80) q ^= 0x09;
			uint8_t x = (uint8_t)(q ^ Rotl8(q, 1) ^ Rotl8(q, 2) ^ Rotl8(q, 3) ^ Rotl8(q, 4));
			s_sbox[p] = (uint8_t)(x ^ 0x63);
		} while (p != 1);
		s_sbox[0] = 0x63;
		for (int i = 0; i < 256; i++) s_inv[s_sbox[i]] = (uint8_t)i;
		s_sboxReady.store(true);
	}
	inline uint8_t Xt(uint8_t a) { return (uint8_t)((a << 1) ^ ((a & 0x80) ? 0x1B : 0)); }
	inline uint8_t Mul(uint8_t a, uint8_t b)
	{
		uint8_t r = 0;
		while (b) { if (b & 1) r ^= a; a = Xt(a); b >>= 1; }
		return r;
	}
}

void Aes128::SetKey(const uint8_t key[16])
{
	InitSbox();
	memcpy(rk, key, 16);
	uint8_t rcon = 1;
	for (int i = 16; i < 176; i += 4) {
		uint8_t t[4] = { rk[i - 4], rk[i - 3], rk[i - 2], rk[i - 1] };
		if (i % 16 == 0) {
			uint8_t u = t[0];
			t[0] = (uint8_t)(s_sbox[t[1]] ^ rcon); t[1] = s_sbox[t[2]]; t[2] = s_sbox[t[3]]; t[3] = s_sbox[u];
			rcon = Xt(rcon);
		}
		for (int j = 0; j < 4; j++) rk[i + j] = (uint8_t)(rk[i - 16 + j] ^ t[j]);
	}
}

void Aes128::CbcDecrypt(uint8_t* data, size_t len, const uint8_t iv[16]) const
{
	uint8_t prev[16], cur[16], s[16];
	memcpy(prev, iv, 16);
	for (size_t off = 0; off + 16 <= len; off += 16) {
		uint8_t* blk = data + off;
		memcpy(cur, blk, 16);
		for (int i = 0; i < 16; i++) s[i] = (uint8_t)(blk[i] ^ rk[160 + i]);
		for (int round = 9; round >= 0; round--) {

			uint8_t t;
			t = s[13]; s[13] = s[9]; s[9] = s[5]; s[5] = s[1]; s[1] = t;
			t = s[2]; s[2] = s[10]; s[10] = t; t = s[6]; s[6] = s[14]; s[14] = t;
			t = s[3]; s[3] = s[7]; s[7] = s[11]; s[11] = s[15]; s[15] = t;
			for (int i = 0; i < 16; i++) s[i] = (uint8_t)(s_inv[s[i]] ^ rk[round * 16 + i]);
			if (round == 0) break;
			for (int c = 0; c < 4; c++) {
				uint8_t a0 = s[c * 4], a1 = s[c * 4 + 1], a2 = s[c * 4 + 2], a3 = s[c * 4 + 3];
				s[c * 4]     = (uint8_t)(Mul(a0, 14) ^ Mul(a1, 11) ^ Mul(a2, 13) ^ Mul(a3, 9));
				s[c * 4 + 1] = (uint8_t)(Mul(a0, 9) ^ Mul(a1, 14) ^ Mul(a2, 11) ^ Mul(a3, 13));
				s[c * 4 + 2] = (uint8_t)(Mul(a0, 13) ^ Mul(a1, 9) ^ Mul(a2, 14) ^ Mul(a3, 11));
				s[c * 4 + 3] = (uint8_t)(Mul(a0, 11) ^ Mul(a1, 13) ^ Mul(a2, 9) ^ Mul(a3, 14));
			}
		}
		for (int i = 0; i < 16; i++) blk[i] = (uint8_t)(s[i] ^ prev[i]);
		memcpy(prev, cur, 16);
	}
}

namespace {
	inline uint32_t Rol(uint32_t x, int s) { return (x << s) | (x >> (32 - s)); }
	void Sha1Block(uint32_t h[5], const uint8_t* p)
	{
		uint32_t w[80];
		for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[i * 4] << 24 | (uint32_t)p[i * 4 + 1] << 16 | (uint32_t)p[i * 4 + 2] << 8 | p[i * 4 + 3];
		for (int i = 16; i < 80; i++) w[i] = Rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
		uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
		for (int i = 0; i < 80; i++) {
			uint32_t f, k;
			if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999; }
			else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
			else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
			else { f = b ^ c ^ d; k = 0xCA62C1D6; }
			uint32_t t = Rol(a, 5) + f + e + k + w[i];
			e = d; d = c; c = Rol(b, 30); b = a; a = t;
		}
		h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
	}
}

void Sha1(const uint8_t* data, size_t len, uint8_t out[20])
{
	uint32_t h[5] = { 0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0 };
	size_t i = 0;
	for (; i + 64 <= len; i += 64) Sha1Block(h, data + i);
	uint8_t tail[128] = {};
	size_t rem = len - i;
	memcpy(tail, data + i, rem);
	tail[rem] = 0x80;
	size_t tl = rem + 1 + 8 <= 64 ? 64 : 128;
	uint64_t bits = (uint64_t)len * 8;
	for (int k = 0; k < 8; k++) tail[tl - 1 - k] = (uint8_t)(bits >> (k * 8));
	Sha1Block(h, tail);
	if (tl == 128) Sha1Block(h, tail + 64);
	for (int k = 0; k < 5; k++) { out[k * 4] = (uint8_t)(h[k] >> 24); out[k * 4 + 1] = (uint8_t)(h[k] >> 16); out[k * 4 + 2] = (uint8_t)(h[k] >> 8); out[k * 4 + 3] = (uint8_t)h[k]; }
}

namespace {
	const int kL = 64;
	typedef uint32_t Big[kL];

	const char* KeyN()
	{
		return "e7d744f2a2e2788b6c1f55a08eb70544a8fa7945aa8be6c62ce5f51cbdd4dc6842fe3d1083dd2edec1bfd4252dc02e6f398bdf0e6148ea84855e2e442da6d62664f674a1f304929ade4f6893ef2df6e711a8c77a0d91c9d980822e50d12922afea40ea9f0e14c0f76938c5f3882fc0323dd9fe55155f51bb5921c201629fd73352d5e2efaabf9ba048d7b813a2b6767f6c3ccf1eb4ce673d037b0d2ea30c5fffeb06f8d08adde409571a9c689fef10728855dd8cfb9a8bef5c8943ef3b5faa15dde698beddf3599603eb3e6f61372bb628f6559f599a78bf500687aa7f4976c0562d412956f8989e18a6355bd81597825e0fc875343ec782117625cdbf98447b";
	}
	const char* KeyD()
	{
		return "e5f00c72f577d604b9a4ce4122aa84b01743ec995acfcc7f4ab27c0b187f90665be359df1259818deeed79d3b1ef845e4ddddac9a155373b5e270d8e1315001a2e527d54cdf9000a5768bc98d4446b37bbbd00b29dd8b53062133b2a6e77f4ee32505622904da720fb1c12c03996da713a0506098edbedecf936d0fa9cbd5929abb0eda35799502f9894dcb8fc569a892d17780324a2b6c3166e346709134b854041b867706b58fef2a0db922b77628b68e69693c7af43bf2a73d0b732377a0ba17b44f051e9bf79849dcb3332571fd8a70933c2d60bdec479934a3daca40bb6f2f37c0a9d07106eadc8b369a03f2f41c880098e8add46240dac68cc5354f361";
	}

	void FromHex(const char* hex, Big out)
	{
		memset(out, 0, sizeof(Big));
		size_t n = strlen(hex);
		int bit = 0;
		for (size_t i = n; i-- > 0;) {
			char c = hex[i];
			uint32_t v;
			if (c >= '0' && c <= '9') v = (uint32_t)(c - '0');
			else if (c >= 'a' && c <= 'f') v = (uint32_t)(c - 'a' + 10);
			else if (c >= 'A' && c <= 'F') v = (uint32_t)(c - 'A' + 10);
			else continue;
			if (bit < kL * 32) out[bit / 32] |= v << (bit % 32);
			bit += 4;
		}
	}
	void FromBytes(const uint8_t* b, size_t len, Big out)
	{
		memset(out, 0, sizeof(Big));
		for (size_t i = 0; i < len && i < (size_t)kL * 4; i++) {
			size_t bi = len - 1 - i;
			out[i / 4] |= (uint32_t)b[bi] << ((i % 4) * 8);
		}
	}
	void ToBytes(const Big a, uint8_t out[256])
	{
		for (int i = 0; i < 256; i++) out[255 - i] = (uint8_t)(a[i / 4] >> ((i % 4) * 8));
	}
	int Cmp(const uint32_t* a, const uint32_t* b)
	{
		for (int i = kL - 1; i >= 0; i--) if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
		return 0;
	}
	void SubInPlace(uint32_t* a, const uint32_t* b)
	{
		uint64_t borrow = 0;
		for (int i = 0; i < kL; i++) {
			uint64_t d = (uint64_t)a[i] - b[i] - borrow;
			a[i] = (uint32_t)d;
			borrow = (d >> 63) & 1;
		}
	}
	void MontMul(const uint32_t* a, const uint32_t* b, const uint32_t* n, uint32_t n0, uint32_t* r)
	{
		uint32_t t[kL + 2] = {};
		for (int i = 0; i < kL; i++) {
			uint64_t c = 0;
			for (int j = 0; j < kL; j++) {
				uint64_t s = (uint64_t)t[j] + (uint64_t)a[j] * b[i] + c;
				t[j] = (uint32_t)s; c = s >> 32;
			}
			uint64_t s = (uint64_t)t[kL] + c;
			t[kL] = (uint32_t)s; t[kL + 1] = (uint32_t)(s >> 32);
			uint32_t m = t[0] * n0;
			s = (uint64_t)t[0] + (uint64_t)m * n[0];
			c = s >> 32;
			for (int j = 1; j < kL; j++) {
				s = (uint64_t)t[j] + (uint64_t)m * n[j] + c;
				t[j - 1] = (uint32_t)s; c = s >> 32;
			}
			s = (uint64_t)t[kL] + c;
			t[kL - 1] = (uint32_t)s;
			t[kL] = t[kL + 1] + (uint32_t)(s >> 32);
		}
		if (t[kL] || Cmp(t, n) >= 0) SubInPlace(t, n);
		memcpy(r, t, sizeof(uint32_t) * kL);
	}

	bool RsaPrivate(const uint8_t in[256], uint8_t out[256])
	{
		Big n, d, x, base, rr, acc, one;
		FromHex(KeyN(), n);
		FromHex(KeyD(), d);
		FromBytes(in, 256, x);
		if (Cmp(x, n) >= 0) return false;
		uint32_t inv = 1;
		for (int i = 0; i < 5; i++) inv *= 2 - n[0] * inv;
		const uint32_t n0 = (uint32_t)(0u - inv);

		memset(rr, 0, sizeof(Big)); rr[0] = 1;
		for (int i = 0; i < 2 * kL * 32; i++) {
			uint32_t carry = 0;
			for (int j = 0; j < kL; j++) { uint32_t v = rr[j]; rr[j] = (v << 1) | carry; carry = v >> 31; }
			if (carry || Cmp(rr, n) >= 0) SubInPlace(rr, n);
		}
		memset(one, 0, sizeof(Big)); one[0] = 1;
		MontMul(x, rr, n, n0, base);
		MontMul(one, rr, n, n0, acc);
		int top = kL * 32 - 1;
		while (top >= 0 && !((d[top / 32] >> (top % 32)) & 1)) top--;
		for (int i = top; i >= 0; i--) {
			MontMul(acc, acc, n, n0, acc);
			if ((d[i / 32] >> (i % 32)) & 1) MontMul(acc, base, n, n0, acc);
		}
		MontMul(acc, one, n, n0, acc);
		ToBytes(acc, out);
		return true;
	}
	void Mgf1Xor(const uint8_t* seed, size_t seedLen, uint8_t* out, size_t len)
	{
		uint8_t buf[256 + 4], h[20];
		if (seedLen > 256) return;
		memcpy(buf, seed, seedLen);
		for (uint32_t c = 0, off = 0; off < len; c++) {
			buf[seedLen] = (uint8_t)(c >> 24); buf[seedLen + 1] = (uint8_t)(c >> 16); buf[seedLen + 2] = (uint8_t)(c >> 8); buf[seedLen + 3] = (uint8_t)c;
			Sha1(buf, seedLen + 4, h);
			for (int i = 0; i < 20 && off < len; i++) out[off++] ^= h[i];
		}
	}
}

bool RsaSign(const uint8_t* msg, size_t len, uint8_t out[256])
{
	if (len > 256 - 11) return false;
	uint8_t em[256];
	em[0] = 0; em[1] = 1;
	size_t ps = 256 - 3 - len;
	memset(em + 2, 0xFF, ps);
	em[2 + ps] = 0;
	memcpy(em + 3 + ps, msg, len);
	return RsaPrivate(em, out);
}

int RsaOaepDecrypt(const uint8_t* in, size_t inLen, uint8_t* out, size_t outCap)
{
	if (inLen != 256) return -1;
	uint8_t em[256];
	if (!RsaPrivate(in, em) || em[0] != 0) return -1;
	uint8_t* seed = em + 1;
	uint8_t* db = em + 21;
	const size_t dbLen = 256 - 21;
	Mgf1Xor(db, dbLen, seed, 20);
	Mgf1Xor(seed, 20, db, dbLen);
	uint8_t lhash[20];
	Sha1(nullptr, 0, lhash);
	if (memcmp(db, lhash, 20) != 0) return -1;
	size_t i = 20;
	while (i < dbLen && db[i] == 0) i++;
	if (i >= dbLen || db[i] != 1) return -1;
	i++;
	size_t n = dbLen - i;
	if (n > outCap) return -1;
	memcpy(out, db + i, n);
	return (int)n;
}

namespace {
	int B64Val(char c)
	{
		if (c >= 'A' && c <= 'Z') return c - 'A';
		if (c >= 'a' && c <= 'z') return c - 'a' + 26;
		if (c >= '0' && c <= '9') return c - '0' + 52;
		if (c == '+' || c == '-') return 62;
		if (c == '/' || c == '_') return 63;
		return -1;
	}
}

int Base64Decode(const char* in, size_t inLen, uint8_t* out, size_t outCap)
{
	uint32_t acc = 0;
	int bits = 0;
	size_t o = 0;
	for (size_t i = 0; i < inLen; i++) {
		int v = B64Val(in[i]);
		if (v < 0) { if (in[i] == '=') break; continue; }
		acc = (acc << 6) | (uint32_t)v;
		bits += 6;
		if (bits >= 8) {
			bits -= 8;
			if (o >= outCap) return -1;
			out[o++] = (uint8_t)(acc >> bits);
		}
	}
	return (int)o;
}

int Base64Encode(const uint8_t* in, size_t len, char* out, size_t outCap, bool pad)
{
	const char* t = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	size_t o = 0;
	for (size_t i = 0; i < len; i += 3) {
		uint32_t v = (uint32_t)in[i] << 16;
		if (i + 1 < len) v |= (uint32_t)in[i + 1] << 8;
		if (i + 2 < len) v |= in[i + 2];
		int n = i + 2 < len ? 4 : i + 1 < len ? 3 : 2;
		for (int k = 0; k < 4; k++) {
			if (o + 1 >= outCap) return -1;
			if (k < n) out[o++] = t[(v >> (18 - 6 * k)) & 63];
			else if (pad) out[o++] = '=';
		}
	}
	if (o >= outCap) return -1;
	out[o] = 0;
	return (int)o;
}

}
