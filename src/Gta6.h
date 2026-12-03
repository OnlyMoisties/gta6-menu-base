#pragma once
#include <stdint.h>

namespace Gta6 {

enum class Op { HealRepair, WantedUp, WantedDown, NextWeather, SetHour, SpawnVehicle, SetWanted, SpawnModel,
	GiveItem, GiveCash, GiveItemUnlocked, GiveCashUnlocked, TeleportUp, TeleportForward, ServiceCheck, SaveLocation, GotoLocation,
	VehicleBoost, VehicleJump, NativeTest,
	NatWarpLast, WarpNearestCar, CarMaxUpgrade, TeleportNearestPed, NatFreezeSelf, NatFreezeVehicle, NatVehicleNoDamage, NatPoliceOff, NatTimeScale, NatPedIdCheck,
	NatRepair, NatFullHeal, NatPlayerInvincible, NatClockHour, NatPauseClock, NatVehCheck, NatSprint, NatTest, CustomToken, CustomPreset, CustomCommit, VehFlip, VehSpin, CarTokensLoad, CarTokenApply,
	SpawnByName, ModelSwap, ListPedModels, Anim, CarHashApply };

bool Init(uint64_t ebootBase, uint64_t ebootEnd);
bool Ready();
const char* LockReason();

void Queue(Op op, int64_t arg = 0);

uint8_t* FunPed();
uint8_t* FunCar();
void FunPos(uint8_t* e, float* x, float* y, float* z);
void FunSetPos(uint8_t* e, float x, float y, float z);
void TpNoFall(bool on);
void FunNoFall(bool on);
void FunSetVel(uint8_t* e, float vx, float vy, float vz);
void FunFwd(uint8_t* e, float* fx, float* fy, float* fz);
void FunRef(uint8_t* e, uint64_t* lo, uint64_t* hi);

int FunNearby(int type, float x, float y, float z, float r, uint8_t** out, int cap);
uint8_t* FunResolveCar(uint32_t handle);
uint8_t* FunResolvePed(uint32_t handle);
uint32_t FunHandle(uint8_t* e);

bool FunSpawnCar(int modelIndex, float px, float py, float pz, float vx, float vy, float vz);
int FunCarModelCount();
void OnGameThread();

void SetNeverWanted(bool on);
void SetFreezeTime(bool on);
void SetGodMode(bool on);
bool GodMode();
void SetNoClip(bool on);
void SetInfiniteArmour(bool on);
void SetSpawnInside(bool on);

void RadioCarAudio(float* gain, float* pan, float* muffle, float* dist, bool* inCar);
float SpeedMph();
float EngineRpm();
int Gear();
uint32_t WarningLights(uint64_t msInCar);
uint32_t Warnings();
bool InVehicle();
uint32_t LifeState();
bool EngineOn();
float EngineHealth01();
float Fuel01();
double OdometerMiles();
double TripMiles();
void PreviewHover(int modelIndex);
void SetInfiniteStamina(bool on);

int TestCount();
const char* TestName(int i);
bool TestIsToggle(int i);
void RunTest(int i, bool on);

int CustomTokenCount();
const char* CustomTokenName(int i);
void SetFreeShopping(bool on);
void SetKeepCash(bool on);
int FreeShopPrices();

int CarTokenCount();
int CarGroupCount();
const char* CarGroupName(int g);
int CarGroupFirst(int g);
int CarGroupSize(int g);
const char* CarTokenName(int i);
bool CarTokenApplied(int i);

void SetCarOptionsActive();
int CarSlotOptions(uint32_t slot, uint32_t* out, int cap);
uint32_t CarAppliedInSlot(uint32_t slot);

const char* CarStatusLine();
void SetSeat(int seat);
void SetTimeScale(int percent);
void SetEmptyCity(bool on);

enum class Test { InfiniteAmmo, Stamina, EntB0Bit21, EntB0Bit7, Ent34Bit20, Count };
void SetTest(Test t, bool on);
void SetSuperJump(bool on);
void SetVehicleGod(bool on);
void SetInfiniteClip(bool on);
void SetInfiniteAmmo(bool on);
void SetWantedLock(int level);
void SetEntityVelocity(uint8_t* ent, float vx, float vy, float vz);
void TeleportTo(float x, float y, float z);
void TeleportDirect(float x, float y, float z);
void SpawnPedNpc(uint64_t modelHash);

enum class FlagGroup { Proofs, NoRagdoll, SeatBelt, InfiniteClip, PoliceIgnore, Stamina, DamageBits, Count };
void SetFlagGroup(FlagGroup g, bool on);
void SetConfigFlag(int id, bool on);
bool GetConfigFlag(int id);

int LocationCount();
void LocationText(int index, char* out, int cap);

int ItemCount();
uint32_t ItemHash(int index);
const char* ItemName(uint32_t hash);
uint32_t LastGiveResult();

struct Status {
	uint64_t ped;
	uint32_t handle;
	int wanted;
	int hour, minute;
};
Status GetStatus();

uint64_t ModelHash(const char* name);

void SpawnByName(const char* name);

int ModelSwapCount();
const char* ModelSwapName(int i);
void SetModelSwapName(const char* name);
void ModelSwapRun(int i, int source);
const char* ModelSwapStatus();
bool ModelSwapBusy();

void RequestPedModelList();
int PedModelCount();
uint64_t PedModelHash(int i);
void ModelSwapRunHash(int attempt, uint64_t hash);
void SetModelSwapNoLoad(bool on);
void SetModelSwapEngineAlways(bool on);
int ModelSwapSpawnMethod();
void SetModelSwapRemoveOld(bool on);
void SetModelSwapArchClone(bool on);

void RequestGiveHash(uint32_t hash);
int PendingGives();
void RequestGarageRead();
bool GarageReadDone(uint64_t* model, uint32_t* parts, int cap, int* n);
void RequestSpawnHash(uint64_t model);
void SetHandling(int brakePct, int steerPct, int rideCm, bool drift);
const char* HandlingStatus();

const int kVehicleCount = 8;

}
