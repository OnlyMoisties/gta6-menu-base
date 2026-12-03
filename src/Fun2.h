#pragma once
#include <stdint.h>

namespace Fun2 {
enum T {

	T_Snow, T_WeatherRoulette, T_TimeLapse, T_SlowMoBooms, T_Tsunami, T_SeaLevel,

	T_Riot, T_Panic, T_Zombies, T_Bodyguards, T_Dance, T_Levitate,

	T_RainbowNeon, T_RainbowLights, T_PoliceLights, T_Wheelie, T_AirControl, T_Drift, T_Pinball, T_Hydraulics,
	T_Cruise, T_CarCannon, T_CarMeteors,

	T_WallRun, T_DoubleJump, T_Glide, T_FastSwim, T_JumpHeight, T_PeopleGun,

	T_Collect, T_Survival, T_KingHill, T_TimeAttack, T_LongJump, T_TopSpeed,
	T_NoWater,
	T_Count
};
enum A {
	A_Christmas, A_Halloween, A_Summer, A_Spring, A_ListWeather, A_CarTsunami, A_BarrelRoll, A_Backflip,
	A_OrbitalStrike, A_Count
};
void Init(uint64_t ebootBase);
void MenuTick();
bool* Switch(int t);
void Do(int a);
const char* Status();
float* SeaLevel();
int* JumpHeight();
}
