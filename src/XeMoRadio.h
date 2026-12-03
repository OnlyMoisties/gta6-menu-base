#pragma once
#include <stdint.h>

namespace XeMoRadio {
void Init(uint64_t ebootBase);
void Tick();

void Play();
void Stop();
void Next();
void Prev();
bool Playing();
const char* NowPlaying();
int TrackCount();
void SetVolume(int pct);

bool GameRadioOn();
uint32_t GameStation();
const char* GameStationName();
void SetTakeover(bool on);
bool Takeover();

int StationSlotCount();
int StationSlot();
const char* StationSlotName(int k);
void SetStationSlot(int k);
}
