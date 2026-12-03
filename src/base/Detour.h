#pragma once
#include <vector>
#include <stdio.h>
#include <stdint.h>
#include <libsysmodule.h>
#include <kernel.h>
#include <user_service.h>
#include <system_service.h>
#include <string>
#include <sstream>
#include <ctime>
#include <cstring>
#include "hde64.h"

#define HOOK_LENGTH 14

class Detour
{
	typedef std::vector<std::pair<uint8_t, bool>> PatternBytes;

public:
	Detour(uint64_t GameBase, uint64_t GameBaseEnd);
	~Detour(void);
	bool CreateDetourFromPattern(const std::string& name, const std::string& pattern, uint64_t replacementFunction, bool needsTrampoline = false);

	void* GetTrampoline() const { return StubPtr; }

	static void RegisterTrampoline(const std::string& name, void* trampoline);
	static void* GetTrampolineByName(const std::string& name);

	static uint64_t FindPatternAddress(uint64_t gameBase, uint64_t gameEnd, const std::string& pattern);
	static bool PatchImportTable(uint64_t gameBase, uint64_t gameEnd, const std::string& importName, const std::string& pattern, void* newFunction);

	struct PatternSearchResult {
		const char* pattern;
		void* replacement;
		uint64_t address;
		bool found;
	};

	static void FindPatternsInMemory(uint64_t gameBase, uint64_t gameEnd, PatternSearchResult* results, size_t count);

	struct FunctionPatch {
		const char* pattern;
		void* replacement;
	};

	static bool PatchGameFunctions(uint64_t gameBase, uint64_t gameEnd, FunctionPatch* patches, size_t count);

	static void WriteJumpNew(uint64_t address, uint64_t destination);
	static void WriteMemory(uint64_t address, void* buffer, int length);
	bool CreateFunctionPatch(const std::string& name, uint64_t FunctionPtr, void* HookPtr, bool needsTrampoline = false);

private:
	uint64_t MODULE_BASE;
	uint64_t m_GameBase;
	uint64_t m_GameBaseEnd;
	void* StubPtr;
	size_t StubSize;

	void* FunctionPtr;
	void* HookPtr;
	std::string DetourName;

	static std::vector<std::pair<std::string, void*>> TrampolineRegistry;

	std::vector<uint64_t> FindPatternsAddresses(const std::vector<std::string>& patterns);
	void WriteJump(void* Address, void* Destination);
	void WriteReturnBool(void* Address, bool value);
	void WriteReturnVoid(void* Address);
	struct PatternResult {
		std::string name;
		std::string pattern;
		uint64_t address;
		PatternResult(const std::string& n, const std::string& p) : name(n), pattern(p), address(0) {}
	};

	PatternBytes ParsePattern(const std::string& pattern);

};
