#include "HudDraw.h"
#include "Menu.h"
#include "Features.h"
#include "Movies.h"
#include "PedModelNames.h"
#include <string.h>

namespace HudDraw {
bool SpeedoActive() { return false; }
void SetNowPlaying(const char*) {}
void SetGameText(const char*, const char*) {}
}

namespace Menu {
bool IsOpen() { return false; }
}

namespace Features {
const char* ModelName(uint64_t h)
{
	int lo = 0, hi = kPedModelNameCount - 1;
	while (lo <= hi) {
		int mid = (lo + hi) / 2;
		if (kPedModelNames[mid].hash == h) return kPedModelNames[mid].name;
		if (kPedModelNames[mid].hash < h) lo = mid + 1; else hi = mid - 1;
	}
	return nullptr;
}
bool IsAnimalModel(uint64_t h)
{
	const char* n = ModelName(h);
	return n && strstr(n, "[cr") != nullptr;
}
}

namespace Movies {
void Init(uint64_t) {}
void Step() {}
void DecryptData(uint8_t*, int64_t, uint64_t) {}
}
