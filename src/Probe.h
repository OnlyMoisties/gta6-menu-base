#pragma once
#include <stdint.h>

namespace Probe {
void Init(uint64_t base);
void Snapshot(const char* label);
void FindNativeCallers();
void SetAuto(bool on);
const char* Status();
int Progress();
}
