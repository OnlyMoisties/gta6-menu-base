#pragma once
#include <stdint.h>

namespace Movies {
void Init(uint64_t base);
void Step();
void DecryptData(uint8_t* buf, int64_t n, uint64_t nonce);
}
