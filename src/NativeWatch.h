#pragma once
#include <stdint.h>

namespace NativeWatch {
void Init(uint64_t base);
bool Start();
void Stop();
bool Running();
void Dump();
void Reset();
void DumpWindow(const char* label);
const char* Status();
}
