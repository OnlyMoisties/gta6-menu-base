#pragma once
#include <stdint.h>

namespace Gta6More {

void Init(uint64_t base);
void Tick(uint8_t* ped, uint64_t now);

void RequestWeather(int index);
void RequestAddCash(int64_t amount);
void RequestOutfitList();

void RequestLab3Outfit(int op, int arg = 0);
const char* Lab3OutfitLine();
bool Lab3LockOn();
void RequestOutfit(int index);
void RequestExtra(int index, bool on);
void RequestExplosion(int type);
void RequestClone();
void RequestExplodeAll(bool vehicles);
void RequestCopyNearestLook();
void RequestStripOutfit();
void RequestStrip(bool nearest);
void RequestReadPieces(bool nearest);
void RequestRemovePiece(bool nearest, int index);
void RequestDeleteNearby(bool vehicles, bool peds);
void RequestEngine(bool on);
void RequestBreakPart(int part);

void RequestStoryProgress();

int GamePatchCount();
const char* GamePatchName(int i);
const char* GamePatchInfo(int i);
bool GamePatchOn(int i);
void RequestGamePatch(int i, bool on);
void RequestNativeMapScan();
void RequestStorySnapshot();
void RequestScriptThreadList();
int StorySnapshotCount();

void RequestClothingCategories();
int ClothingCategoryCount();
const char* ClothingCategoryName(int i);
void RequestClothingList(int cat);
int ClothingPieceCount();
const char* ClothingPieceLabel(int i);
int ClothingPieceVariants(int i);
int ClothingLastPiece();
void RequestClothingSet(int piece, int variant);
void RequestClothingRemove();

bool LooksReady();
int LookSlotCount();
int LookQuickSlot();
bool LookUsed(int slot);
const char* LookName(int slot);
int LookPieceCount(int slot);
uint64_t LookModel(int slot);
void RequestLookSave(int slot, const char* name);
void RequestLookLoad(int slot);
void RequestLookRename(int slot, const char* name);
void RequestLookDelete(int slot);
const char* LookStatusLine();
bool LookBusy();
void RequestSetStoryPercent(int pct);
int StoryMissionsDone();
float StoryProgressPercent();
int StoryChapterEstimate();
const char* StoryLastDone();
int StoryMissionCount();
const char* StoryMissionName(int i);
int StoryMissionChapter(int i);
int StoryMissionResult(int i);
void RequestDoor(int part, bool open);
void RequestPaint(uint8_t r, uint8_t g, uint8_t b);
void RequestInvisible(bool vehicle, bool hide);
void SetMeteorShower(bool on);
void SetBlackHole(bool on);
void RequestPedCannon();
void RequestObjectDump();

int LocationCategoryCount();
const char* LocationCategory(int c);
int LocationCountIn(int c);
const char* LocationName(int c, int i);
void LocationPos(int c, int i, float* x, float* y, float* z);
void RequestDump();
void RequestVehicleDump();

bool VehicleMissing(int modelIndex);
const char* VehicleLabel(int modelIndex);
int WeatherCount();
uint32_t WeatherHash(int index);
const char* WeatherName(uint32_t hash);
int64_t Cash();
int64_t StashCash();
int64_t OnHandCash();
void RequestSetCash(bool stash, int64_t amount, bool add);
void RequestAddCashOnHand(int64_t amount);
int OutfitCount();
uint32_t OutfitHash(int index);
uint32_t OutfitVariant(int index);
const char* OutfitName(int index);
bool OutfitBusy();
int PieceCount(bool nearest);
const char* PieceName(bool nearest, int index);
const char* LastResult();
const char* ItemLabel(uint32_t itemHash);
bool ItemHasLabel(uint32_t itemHash);

uint32_t CharacterKey();
bool VehicleWithin(uint8_t* ent, float r);
uint8_t* NearestPedWhere(uint8_t* ped, bool (*ok)(uint8_t*));
uint8_t* NearestVehicleObject(uint8_t* ped, uint8_t* const* skip, int nSkip);
uint8_t* NearestPedObject(uint8_t* ped);
uint8_t* FindPedWithArchetype(const uint8_t* arch, uint8_t* me);
uint32_t ClonePedHandle(uint8_t* src);
uint8_t* PedFromHandle(uint32_t handle);
bool DeleteEntity(uint8_t* ent);
bool LabelFor(uint32_t hash, char* out, int cap);

void SetOutfitForce(bool on);

enum class AnimAct { CheckDict, PlayMe, PlayNearest, StopMe, StopNearest, IsPlayingMe, ResetTasksMe, ReleaseDict, Count };
void AnimRequest(AnimAct act, const char* dict, const char* clip);
void SetAnimLoop(bool on);
void SetAnimUpperBody(bool on);
const char* AnimStatus();
void AnimRun(uint8_t* ped, int64_t arg);
}
