#pragma once
#include <stdint.h>

namespace Lab {
enum Toggle {
	T_InfStamina, T_NoRagdoll, T_InfBreath, T_InfHealth, T_InfFocus, T_Invisible, T_IgnoreMe, T_FirstPerson, T_Drunk,
	T_InfAmmo, T_NoReload, T_FreezeMe, T_NoCollision, T_Blackout, T_NoStars, T_PoliceIgnore, T_NeverWanted,
	T_VehGod, T_VehTyres, T_VehLock, T_VehInfFuel, T_VehAutoFlip,
	T_SuperRun, T_ExplosiveAmmo, T_OneShotKill, T_TeleportGun, T_Nitro, T_AutoWaypoint, T_60Fps, T_Count
};
enum Action {
	A_FullHeal, A_Suicide, A_RefillArmour, A_SlowMotion, A_Weather, A_SetHour, A_SetWanted, A_ClearWanted,
	A_PoliceDifficulty, A_HelpText, A_Ticker, A_TeleportUp,
	A_VehWash, A_VehDirt, A_VehRefuel, A_VehEmptyFuel, A_VehFixEngine, A_VehKillEngine, A_VehRepair, A_VehFlip,
	A_VehOpenDoors, A_VehShutDoors, A_VehAlarmOn, A_VehAlarmOff, A_VehLights, A_VehJump, A_ClearTasks,
	A_TeleportWaypoint, A_TeleportForward
};
void Init(uint64_t base);
void Step();
void UseScriptHook(bool on);
bool UsingScriptHook();
void Request(int action, int arg = 0);
bool* Switch(int toggle);
void TeleportSafe(float x, float y, float z);
const char* LastResult();
int WeatherCount();
const char* WeatherName(int i);
void SetRunSpeed(int m);
void SetExplosionType(int t);
}
