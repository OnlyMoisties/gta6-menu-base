#pragma once
#include <stdint.h>
#include <stddef.h>

namespace AirMoistCodec {

struct AlacConfig {
	uint32_t frameLength = 352;
	uint8_t compatibleVersion = 0, bitDepth = 16, pb = 40, mb = 10, kb = 14, numChannels = 2;
	uint16_t maxRun = 255;
	uint32_t maxFrameBytes = 0, avgBitRate = 0, sampleRate = 44100;
};

bool ParseAlacFmtp(const char* fmtp, AlacConfig* cfg);

class Alac {
public:
	~Alac();
	bool Init(const AlacConfig& cfg);
	void Free();

	int Decode(const uint8_t* in, size_t len, int16_t* out);
	uint32_t FrameLength() const { return m_cfg.frameLength; }
private:
	AlacConfig m_cfg;
	int32_t* m_mixU = nullptr;
	int32_t* m_mixV = nullptr;
	int32_t* m_pred = nullptr;
	uint8_t* m_in = nullptr;
	size_t m_inCap = 0;
};

struct Aes128 {
	uint8_t rk[176];
	void SetKey(const uint8_t key[16]);

	void CbcDecrypt(uint8_t* data, size_t len, const uint8_t iv[16]) const;
};

void Sha1(const uint8_t* data, size_t len, uint8_t out[20]);

bool RsaSign(const uint8_t* msg, size_t len, uint8_t out[256]);

int RsaOaepDecrypt(const uint8_t* in, size_t inLen, uint8_t* out, size_t outCap);

int Base64Decode(const char* in, size_t inLen, uint8_t* out, size_t outCap);
int Base64Encode(const uint8_t* in, size_t len, char* out, size_t outCap, bool pad);

}
