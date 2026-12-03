#pragma once
#include <stdint.h>

namespace Fun {
enum T {

	T_GroundSlam, T_ForcePush, T_GravityGun, T_Flight, T_LowGravity, T_BlackHole, T_BulletTime, T_Dash, T_HulkPunch,

	T_Meteors, T_CarRain, T_Tornado, T_ImpactExplode, T_Bounce, T_ZeroG, T_MaxTraffic, T_GravityFlip, T_WaypointBlast, T_SkyBursts,

	T_GhostTraffic, T_CarGun, T_Disco, T_CarJump, T_RocketBoost, T_Magnet, T_InvisibleCar, T_GhostCar, T_Rainbow,

	T_FlatSea, T_StormSea, T_BloodWater, T_ToxicWater, T_DriveOnWater, T_RaiseWater, T_LowerWater,

	T_MeteorSurvival, T_Stunt, T_Drift, T_Sprint060, T_Race, T_HotPotato, T_Chaos,
	T_Count
};
enum A {
	A_Kamikaze, A_RagdollLaunch, A_LaunchNpc, A_PedsToSky, A_CarsJump, A_PedsFire, A_KillEngines, A_TrafficLaunch,
	A_Instant180, A_SkyDrop, A_AddCheckpoint, A_ClearCheckpoints, A_Count
};
void Init(uint64_t ebootBase);
void MenuTick();
bool* Switch(int t);
void Do(int a);
const char* Status();
}
