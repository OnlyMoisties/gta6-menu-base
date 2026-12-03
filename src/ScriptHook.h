#pragma once
#include <stdint.h>

namespace ScriptHook {
typedef void (*TickFn)();
void Init(uint64_t base);
bool Install();
bool Installed();
uint64_t Ticks();
const char* Status();
void AddTick(TickFn f);
}
