#pragma once
#include <stdint.h>

namespace AnimPlayer {
void Init();
bool LoadList();
int CategoryCount();
const char* CategoryName(int c);
int EntryCount(int c);
void EntryLabel(int c, int i, char* out, int len);
void Play(int c, int i);
void Stop();
bool* Loop();
void SyncLoop(bool on);
const char* StatusText();
int TargetMask();
void SetTargetMask(int m);
}
