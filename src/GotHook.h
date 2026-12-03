#pragma once
#include <stdint.h>

uint64_t GotHook(const char* moduleFile, const char* symbol, void* hook, uint64_t ebootBase, uint64_t ebootEnd,
                 void* volatile* origOut);

uint64_t GotHookSlot(const char* name, uint64_t slotOffset, void* hook, uint64_t ebootBase, uint64_t ebootEnd,
                     void* volatile* origOut);
