#pragma once
#include <stdint.h>

namespace Lab2 {
enum Toggle {
	T_FreeCam, T_OrbitCam, T_Superman, T_Jetpack, T_Psycho,
	T_FreezeVeh, T_KeepEngine, T_InstantStop, T_TwoWheels, T_Drift,
	T_FireAmmo, T_Tenfold, T_Triggerbot, T_Emp, T_NightVision, T_NightVisionAim,
	T_FreezeTraffic, T_VehFly, T_TeleportCam,
	T_Count
};
enum Action {
	A_GarageSave, A_GarageSpawn, A_GarageClear,
	A_GiveAllWeapons, A_GiveParachute, A_SaveLoadout, A_RestoreLoadout,
	A_ThrowCars, A_PushCars, A_LaunchUp, A_AutoDrive, A_StopAutoDrive,
	A_OneShotFx, A_RemoveFx, A_RevealMap, A_RemoveIcons,
	A_Count
};
enum Setting {
	S_GarageSlot,
	S_OrbitDist,
	S_OrbitSpeed,
	S_Carry,
	S_SpeedLimit,
	S_TwoWheelSide,
	S_AutoDriveSpeed,
	S_Brake, S_Steer,
	S_Ride,
	S_OneShotFx,
	S_OneShotTarget,
	S_OneShotBone,
	S_FxScale,
	S_LoopMe, S_LoopCar,
	S_LoopColour,
	S_ImpactFx,
	S_Count
};
void Init(uint64_t base);
bool TeleportCamStart(float x, float y, float z);
bool* Switch(int t);
int* Value(int s);
void Request(int action, int arg = 0);
const char* Status();
const char* GarageSlotText();
const char* OneShotName(int i);
const char* LoopName(int i);
const char* ColourName(int i);
const char* ImpactName(int i);
const char* CarryName(int i);
const char* SpeedLimitName(int i);
const char* AutoDriveName(int i);
const char* BoneName(int i);
}
