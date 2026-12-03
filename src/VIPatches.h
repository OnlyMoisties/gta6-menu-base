#pragma once
#include <stdint.h>

struct VIPatchLine { uint32_t rva; uint16_t n; const char* orig; const char* patched; };
struct VIPatch { const char* name; const char* info; int lines; const VIPatchLine* l; };
static const VIPatch kVIPatches[1] = { { "", "", 0, nullptr } };
static const int kVIPatchCount = 0;
