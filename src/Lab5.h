#pragma once
#include <stdint.h>

namespace Lab5 {
enum Toggle { T_GuardFollow, T_GuardInvincible, T_GuardBlips, T_SpoonerBlips, T_Count };
enum Setting { S_GuardModel, S_GuardCount, S_Formation, S_Spacing, S_GuardWeapon, S_Gore, S_Count };
enum Op {
	O_GiveAllStorage,
	O_PutBack,
	O_SpawnGuards,
	O_SpawnGuardHash,
	O_GuardsWeapon,
	O_GuardsKill, O_GuardsDelete, O_GuardsRevive,
	O_ReviveNearest,
	O_Count
};
void Init(uint64_t base);
bool* Switch(int t);
int* Value(int s);
void Request(int op, int arg = 0);
void SetTyped(const char* name);
const char* Status();
const char* FormationName(int f);
int GuardCount();
bool GuardRef(int i, uint64_t* lo, uint64_t* hi);
}
