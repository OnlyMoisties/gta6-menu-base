#pragma once
#include <stdint.h>
#include <stddef.h>

namespace AirMoist {
void SetEnabled(bool on);
bool Enabled();

void StatusLine(char* out, size_t cap);
void VolumeLine(char* out, size_t cap);

bool Active();
int SampleRate();

int Pull(int16_t* out, int frames);

uint32_t Title(char* out, size_t cap);
uint32_t TitleGen();
}
