#pragma once
#include <stdint.h>

namespace Lab4 {
enum Toggle { T_FreezeSpawned, T_FlyUfo, T_UfoBeam, T_RainAnimals, T_FactoryModel, T_Count };
enum Setting { S_Step, S_RainMax, S_Count };
enum Op {
	O_SpawnObj,
	O_SpawnObjHash,
	O_SpawnPed,
	O_SpawnPedHash,
	O_Select,
	O_Move,
	O_Rotate,
	O_ToMe, O_InFront, O_Ground, O_TeleportTo, O_Duplicate, O_Delete, O_DeleteAll, O_DeleteLastObj,
	O_Freeze, O_Collision, O_Visible, O_Invincible,
	O_SpawnPedModel,
	O_SpawnObjModel,
	O_Count
};
void Init(uint64_t base);
bool* Switch(int t);
int* Value(int s);
void Request(int op, int arg = 0);
void SetTyped(const char* name);
void SpawnPedModel(uint64_t model);
void SpawnObjModel(uint64_t model);
const char* Status();

int ObjCatCount();
const char* ObjCatName(int c);
int ObjCatStart(int c);
int ObjCatSize(int c);
const char* ObjName(int i, char* buf, int len);

int SpCount();
const char* SpLine(int i, char* buf, int len);
int SpSelected();
bool SpFlag(int i, int which);
const char* StepName(int s);
bool SpEntity(int i, uint64_t* lo, uint64_t* hi, bool* ped);

bool LookBegin(uint64_t model, uint8_t* req16);
int LookPoll(const uint8_t* req16);
void LookRelease(uint8_t* req16);
uint8_t* FactoryPed(uint64_t model, const float* pos, const uint8_t* req16);
}
