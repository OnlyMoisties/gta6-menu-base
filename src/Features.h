#pragma once
#include <stdint.h>

namespace Features {
bool IsAnimalModel(uint64_t modelHash);
const char* ModelName(uint64_t modelHash);
}
