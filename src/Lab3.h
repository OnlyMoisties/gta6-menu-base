#pragma once
#include <stdint.h>

namespace Lab3 {
enum Toggle {

	T_FlyCar, T_NoSpeedCap,

	T_Aimbot, T_SilentAim, T_TargetAnimals, T_TargetPolice, T_TargetInVehicles, T_NoRecoil, T_NoSway,

	T_LockOutfit, T_KeepWeapons, T_LockSweat,

	T_CrazyTraffic, T_Magnet, T_Pinball, T_LaunchLoop, T_BlackHoleAim, T_FlyUfo,

	T_FirstPersonVeh, T_InfoFeed, T_DeleteOldBody,
	T_Count
};
enum Action {
	A_StanceReset, A_MaxOut, A_MaxOutGold, A_MaxOutNearby,
	A_GiveAllStorage, A_RemoveAllWeapons, A_PutBackWeapons,
	A_RemoveTattoos, A_RemoveTattoosNearest, A_RandomOutfit, A_RandomOutfitNearest, A_CleanPlayer,
	A_Possess, A_ReturnToMe, A_CloneMe, A_DeleteClones,
	A_LaunchEverything, A_UfoAbduct,
	A_PairPlay, A_PairStop,
	A_OtherProtagonist, A_ChangeModel,
	A_Count
};
enum Setting {
	S_FlyTop,
	S_BoostKmh,
	S_Stance0,
	S_StanceLast = S_Stance0 + 19,
	S_AimAt,
	S_SilentMode,
	S_Forcefield,
	S_PossessRadius,
	S_Pair,
	S_Sweat,
	S_BlackHole,
	S_MenuTime,
	S_Count
};
void Init(uint64_t base);
bool* Switch(int t);
int* Value(int s);
void Request(int action, int arg = 0);
const char* Status();
void ChangeModel(uint64_t modelHash);
const char* StanceName(int i);
int StanceMin(int i);
int StanceMax(int i);
const char* TintName(int v);
int PairCount();
const char* PairName(int i);
int WeapRowCount();
uint32_t WeapRowHash(int i);
uint32_t WeapRowAmmo(int i);
}
