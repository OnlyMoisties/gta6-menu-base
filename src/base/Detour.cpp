#include <sys/mman.h>
#include <sys/dmem.h>
#include "Detour.h"
#include "Notify.h"
#include <kernel.h>
#include <_fs.h>
typedef std::vector<std::pair<uint8_t, bool>> PatternBytes;

std::vector<std::pair<std::string, void*>> Detour::TrampolineRegistry;

Detour::Detour(uint64_t GameBase, uint64_t GameBaseEnd)
{
	m_GameBase = GameBase;
	m_GameBaseEnd = GameBaseEnd;
	StubPtr = 0;
	StubSize = 0;
	FunctionPtr = 0;
	HookPtr = 0;
}

Detour::~Detour(void)
{
}

void Detour::RegisterTrampoline(const std::string& name, void* trampoline) {

    for (auto it = TrampolineRegistry.begin(); it != TrampolineRegistry.end(); ++it) {
        if (it->first == name) {
            TrampolineRegistry.erase(it);
            break;
        }
    }

    TrampolineRegistry.push_back(std::make_pair(name, trampoline));
}

void* Detour::GetTrampolineByName(const std::string& name) {
    for (const auto& entry : TrampolineRegistry) {
        if (entry.first == name) {
            return entry.second;
        }
    }
    return nullptr;
}

void Detour::WriteJump(void* Address, void* Destination)
{
	uint8_t JumpInstructions[] = {
	   0xFF, 0x25, 0x00, 0x00, 0x00, 0x00, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
	};

	*(uint64_t*)(JumpInstructions + 6) = (uint64_t)Destination;

	sceKernelMprotect((void*)Address, sizeof(JumpInstructions), SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_CPU_EXEC);
	memcpy(Address, JumpInstructions, sizeof(JumpInstructions));
}

void Detour::WriteJumpNew(uint64_t address, uint64_t destination) {

	SceKernelVirtualQueryInfo info;
	int queryResult = sceKernelVirtualQuery((void*)address, 0, &info, sizeof(info));
	if (queryResult < 0) {
		return;
	}
	int originalProt = info.protection;

	int result = sceKernelMprotect((void*)address, HOOK_LENGTH, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_CPU_EXEC);
	if (result < 0) {
		return;
	}

	*(uint8_t *)(address) = 0xFF;
	*(uint8_t *)(address + 1) = 0x25;
	*(uint8_t *)(address + 2) = 0x00;
	*(uint8_t *)(address + 3) = 0x00;
	*(uint8_t *)(address + 4) = 0x00;
	*(uint8_t *)(address + 5) = 0x00;
	*(uint64_t *)(address + 6) = destination;

	int newProt = originalProt;
	if ((originalProt & SCE_KERNEL_PROT_CPU_EXEC) && !(originalProt & SCE_KERNEL_PROT_CPU_READ)) {
		newProt = originalProt | SCE_KERNEL_PROT_CPU_READ;
	}

	sceKernelMprotect((void*)address, HOOK_LENGTH, newProt);
}

PatternBytes Detour::ParsePattern(const std::string& pattern) {
    PatternBytes bytes;
    std::istringstream iss(pattern);
    std::string byteStr;

    while (iss >> byteStr) {
        if (byteStr == "??" || byteStr == "?") {
            bytes.push_back(std::make_pair(0, false));
        } else {
            uint8_t byte = (uint8_t)strtol(byteStr.c_str(), nullptr, 16);
            bytes.push_back(std::make_pair(byte, true));
        }
    }

    return bytes;
}

std::vector<uint64_t> Detour::FindPatternsAddresses(const std::vector<std::string>& patterns) {
    std::vector<uint64_t> addresses(patterns.size(), 0);
    std::vector<PatternBytes> parsedPatterns;
    size_t patternsRemaining = patterns.size();

    for (size_t i = 0; i < patterns.size(); i++) {
        parsedPatterns.push_back(ParsePattern(patterns[i]));
    }

    for (uint64_t addr = m_GameBase; addr < m_GameBaseEnd && patternsRemaining > 0; addr++) {

        for (size_t patternIdx = 0; patternIdx < parsedPatterns.size(); patternIdx++) {

            if (addresses[patternIdx] != 0) continue;

            const auto& bytes = parsedPatterns[patternIdx];

            if (addr + bytes.size() > m_GameBaseEnd) continue;

            bool found = true;

            for (size_t i = 0; i < bytes.size(); i++) {
                if (bytes[i].second) {
                    uint8_t* memByte = (uint8_t*)(addr + i);
                    if (*memByte != bytes[i].first) {
                        found = false;
                        break;
                    }
                }
            }

            if (found) {
                addresses[patternIdx] = addr;
                patternsRemaining--;
            }
        }
    }

    for (size_t i = 0; i < addresses.size(); i++) {
        if (addresses[i] == 0) {
        }
    }

    return addresses;
}

bool Detour::CreateFunctionPatch(const std::string& name, uint64_t FunctionPtr, void* HookPtr, bool needsTrampoline){

	if (FunctionPtr == NULL || HookPtr == NULL)
	{
		return false;
	}

	uint32_t InstructionSize = 0;

	while (InstructionSize < 14)
	{
		hde64s hs;
		uint32_t temp = hde64_disasm((void*)(FunctionPtr + InstructionSize), &hs);

		if (hs.flags & F_ERROR)
			return false;

		InstructionSize += temp;
	}

	this->FunctionPtr = (void*)FunctionPtr;
	this->HookPtr = HookPtr;
	this->DetourName = name;

	int32_t mprotect_ret = sceKernelMprotect((void*)FunctionPtr, InstructionSize, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_CPU_EXEC);
	if (mprotect_ret < 0)
	{
		return false;
	}

	this->StubSize = (InstructionSize + 14);

	this->StubPtr = malloc(this->StubSize);

	if (this->StubPtr == nullptr)
	{
		return false;
	}

	int32_t ret = sceKernelMprotect(this->StubPtr, this->StubSize,
	                                 SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_CPU_EXEC);

	if (ret < 0)
	{
		free(this->StubPtr);
		this->StubPtr = nullptr;
		return false;
	}

	memcpy(StubPtr, (void*)FunctionPtr, InstructionSize);

	if (needsTrampoline) {
		WriteJump((void*)((uint64_t)StubPtr + InstructionSize), (void*)(FunctionPtr + InstructionSize));

		RegisterTrampoline(name, StubPtr);
	}

	WriteJump((void*)FunctionPtr, HookPtr);

	return true;
}

bool Detour::CreateDetourFromPattern(const std::string& name, const std::string& pattern, uint64_t replacementFunction, bool needsTrampoline){

    std::vector<std::string> patternVec = {pattern};
    std::vector<uint64_t> result = FindPatternsAddresses(patternVec);

	if (result[0]) {
		CreateFunctionPatch(name, result[0], (void*)replacementFunction, needsTrampoline);
        return true;
	} else {
		return false;
	}
}

uint64_t Detour::FindPatternAddress(uint64_t gameBase, uint64_t gameEnd, const std::string& pattern) {
    std::istringstream iss(pattern);
    std::string byteStr;
    std::vector<std::pair<uint8_t, bool>> bytes;

    while (iss >> byteStr) {
        if (byteStr == "??" || byteStr == "?") {
            bytes.push_back(std::make_pair(0, false));
        } else {
            uint8_t byte = (uint8_t)strtol(byteStr.c_str(), nullptr, 16);
            bytes.push_back(std::make_pair(byte, true));
        }
    }

    if (bytes.empty()) {
        return 0;
    }

    uint64_t currentAddr = gameBase;

    while (currentAddr < gameEnd) {
        SceKernelVirtualQueryInfo info;
        int result = sceKernelVirtualQuery((void*)currentAddr, 0, &info, sizeof(info));

        if (result < 0) {
            break;
        }

        if (info.isCommitted && ((info.protection & SCE_KERNEL_PROT_CPU_READ) || (info.protection & SCE_KERNEL_PROT_CPU_EXEC))) {
            uint64_t regionStart = (uint64_t)info.start;
            uint64_t regionEnd = (uint64_t)info.end;

            if (regionStart < gameBase) regionStart = gameBase;
            if (regionEnd > gameEnd) regionEnd = gameEnd;

            for (uint64_t addr = regionStart; addr < regionEnd; addr++) {
                if (addr + bytes.size() > regionEnd) break;

                bool found = true;
                for (size_t i = 0; i < bytes.size(); i++) {
                    if (bytes[i].second) {
                        uint8_t memByte = *(uint8_t*)(addr + i);
                        if (memByte != bytes[i].first) {
                            found = false;
                            break;
                        }
                    }
                }

                if (found) {
                    return addr;
                }
            }
        }

        currentAddr = (uint64_t)info.end;
        if (currentAddr <= (uint64_t)info.start || currentAddr == 0) {
            break;
        }
    }

    return 0;
}

void Detour::FindPatternsInMemory(uint64_t gameBase, uint64_t gameEnd, PatternSearchResult* results, size_t count) {

    std::vector<std::vector<std::pair<uint8_t, bool>>> parsedPatterns;
    parsedPatterns.reserve(count);

    for (size_t i = 0; i < count; i++) {
        std::istringstream iss(results[i].pattern);
        std::string byteStr;
        std::vector<std::pair<uint8_t, bool>> bytes;

        while (iss >> byteStr) {
            if (byteStr == "??" || byteStr == "?") {
                bytes.push_back(std::make_pair(0, false));
            } else {
                uint8_t byte = (uint8_t)strtol(byteStr.c_str(), nullptr, 16);
                bytes.push_back(std::make_pair(byte, true));
            }
        }

        parsedPatterns.push_back(bytes);
        results[i].address = 0;
        results[i].found = false;
    }

    uint64_t currentAddr = gameBase;

    while (currentAddr < gameEnd) {
        SceKernelVirtualQueryInfo info;
        int result = sceKernelVirtualQuery((void*)currentAddr, 0, &info, sizeof(info));

        if (result < 0) {
            break;
        }

        if (info.isCommitted && ((info.protection & SCE_KERNEL_PROT_CPU_READ) || (info.protection & SCE_KERNEL_PROT_CPU_EXEC))) {
            uint64_t regionStart = (uint64_t)info.start;
            uint64_t regionEnd = (uint64_t)info.end;

            if (regionStart < gameBase) regionStart = gameBase;
            if (regionEnd > gameEnd) regionEnd = gameEnd;

            for (uint64_t addr = regionStart; addr < regionEnd; addr++) {

                for (size_t patternIdx = 0; patternIdx < count; patternIdx++) {

                    if (results[patternIdx].found) continue;

                    const auto& bytes = parsedPatterns[patternIdx];
                    if (bytes.empty()) continue;

                    if (addr + bytes.size() > regionEnd) continue;

                    bool found = true;
                    for (size_t i = 0; i < bytes.size(); i++) {
                        if (bytes[i].second) {
                            uint8_t memByte = *(uint8_t*)(addr + i);
                            if (memByte != bytes[i].first) {
                                found = false;
                                break;
                            }
                        }
                    }

                    if (found) {
                        results[patternIdx].address = addr;
                        results[patternIdx].found = true;
                    }
                }

                bool allFound = true;
                for (size_t i = 0; i < count; i++) {
                    if (!results[i].found) {
                        allFound = false;
                        break;
                    }
                }

                if (allFound) {
                    return;
                }
            }
        }

        currentAddr = (uint64_t)info.end;
        if (currentAddr <= (uint64_t)info.start || currentAddr == 0) {
            break;
        }
    }
}

bool Detour::PatchGameFunctions(uint64_t gameBase, uint64_t gameEnd, FunctionPatch* patches, size_t count) {

    std::vector<PatternSearchResult> searchResults(count);

    for (size_t i = 0; i < count; i++) {
        searchResults[i].pattern = patches[i].pattern;
        searchResults[i].replacement = patches[i].replacement;
        searchResults[i].address = 0;
        searchResults[i].found = false;
    }

    FindPatternsInMemory(gameBase, gameEnd, searchResults.data(), count);

    bool allSuccessful = true;
    for (size_t i = 0; i < count; i++) {
        if (searchResults[i].found && searchResults[i].address != 0) {
            WriteJumpNew(searchResults[i].address, (uint64_t)searchResults[i].replacement);
        } else {
            allSuccessful = false;
        }
    }

    return allSuccessful;
}

void Detour::WriteMemory(uint64_t address, void *buffer, int length) {
    int result = sceKernelMprotect((void*)address, length, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_CPU_EXEC);
    if (result < 0) {
        return;
    }

    memcpy((void *)address, buffer, length);

    result = sceKernelMprotect((void*)address, length, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_EXEC);
    if (result < 0) {
        return;
    }
}
