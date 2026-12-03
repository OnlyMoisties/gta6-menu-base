#pragma once
#include <stdint.h>

namespace HudDraw {
bool SpeedoActive();
void SetNowPlaying(const char* text);
void SetGameText(const char* title, const char* line);
}
