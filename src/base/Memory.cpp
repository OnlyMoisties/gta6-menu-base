#include "Memory.h"
#include <sstream>
#include <stdio.h>
#include "Notify.h"
#include <kernel.h>
Memory::Memory(void)
{
}

Memory::~Memory(void)
{
}

BaseAddresses Memory::FindExecutableBase() {
    SceKernelVirtualQueryInfo info;

    void* myAddress = (void*)(uintptr_t)&sceKernelVirtualQuery;
    int result = sceKernelVirtualQuery(myAddress, 0, &info, sizeof(info));

    void* addr = 0;
    void* eboot_start = 0;
    void* eboot_end = 0;
    void* first_exec_start = 0;
    void* last_exec_end = 0;
    int exec_region_count = 0;
    int total_regions = 0;
    int eboot_regions = 0;

    while (sceKernelVirtualQuery(addr, SCE_KERNEL_VQ_FIND_NEXT, &info, sizeof(info)) >= 0)
    {
        total_regions++;

        bool isEboot = (strstr(info.name, "eboot.bin") != NULL ||
                       strstr(info.name, "eboot") != NULL ||
                       (strstr(info.name, "executable") != NULL && (uint64_t)info.start < 0x100000000ULL));

        if (isEboot && info.isCommitted) {
            if (eboot_start == 0) {
                eboot_start = info.start;
            }
            eboot_end = info.end;
            eboot_regions++;
        }

        if (info.isCommitted && (info.protection & 0x04)) {
            if (first_exec_start == 0) {
                first_exec_start = info.start;
            }
            last_exec_end = info.end;
            exec_region_count++;
        }

        addr = (void*)((uint64_t)info.end);
        if (addr == 0 || (uint64_t)addr <= (uint64_t)info.start) break;
    }

    void* final_start = eboot_start ? eboot_start : first_exec_start;
    void* final_end = eboot_end ? eboot_end : last_exec_end;

    if (!final_start) {
        return { 0, 0 };
    }

    return { (uint64_t)final_start, (uint64_t)final_end };
}

std::vector<std::pair<uint8_t, bool>> Memory::ParsePattern(const std::string& pattern) {
    std::vector<std::pair<uint8_t, bool>> bytes;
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

uint64_t Memory::SearchRegion(uint64_t regionStart, uint64_t regionEnd, const std::vector<std::pair<uint8_t, bool>>& bytes) {
    size_t patternSize = bytes.size();

    for (uint64_t addr = regionStart; addr < regionEnd; addr++) {

        if (addr + patternSize > regionEnd) {
            break;
        }

        bool found = true;
        for (size_t i = 0; i < patternSize; i++) {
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

    return 0;
}

uint64_t Memory::FindPattern(const std::string& pattern) {
    std::vector<std::pair<uint8_t, bool>> bytes = ParsePattern(pattern);
    if (bytes.empty()) {
        return 0;
    }

    uint64_t currentAddr = SCE_KERNEL_APP_MAP_AREA_START_ADDR;

    while (currentAddr < SCE_KERNEL_APP_MAP_AREA_END_ADDR) {
        SceKernelVirtualQueryInfo info;
        int result = sceKernelVirtualQuery((void*)currentAddr, 0, &info, sizeof(info));

        if (result < 0) {
            break;
        }

        if (info.isCommitted && (info.protection & SCE_KERNEL_PROT_CPU_READ)) {
            uint64_t regionStart = (uint64_t)info.start;
            uint64_t regionEnd = (uint64_t)info.end;

            uint64_t foundAddr = SearchRegion(regionStart, regionEnd, bytes);
            if (foundAddr != 0) {
                return foundAddr;
            }
        }

        currentAddr = (uint64_t)info.end;
        if (currentAddr == 0) break;
    }

    return 0;
}

uint64_t Memory::FindPatternInRange(uint64_t startAddr, uint64_t endAddr, const std::string& pattern) {
    std::vector<std::pair<uint8_t, bool>> bytes = ParsePattern(pattern);
    if (bytes.empty()) {
        return 0;
    }

    uint64_t currentAddr = startAddr;

    while (currentAddr < endAddr) {
        SceKernelVirtualQueryInfo info;
        int result = sceKernelVirtualQuery((void*)currentAddr, 0, &info, sizeof(info));

        if (result < 0) {
            break;
        }

        if (info.isCommitted && (info.protection & SCE_KERNEL_PROT_CPU_READ)) {
            uint64_t regionStart = (uint64_t)info.start;
            uint64_t regionEnd = (uint64_t)info.end;

            if (regionStart < startAddr) regionStart = startAddr;
            if (regionEnd > endAddr) regionEnd = endAddr;

            uint64_t foundAddr = SearchRegion(regionStart, regionEnd, bytes);
            if (foundAddr != 0) {
                return foundAddr;
            }
        }

        currentAddr = (uint64_t)info.end;
        if (currentAddr <= (uint64_t)info.start || currentAddr == 0) {
            break;
        }
    }

    return 0;
}

bool Memory::WriteMemory(uint64_t address, const void* data, size_t size) {

    int32_t result = sceKernelMprotect((void*)address, size, SCE_KERNEL_PROT_CPU_ALL);
    if (result < 0) {
        return false;
    }

    memcpy((void*)address, data, size);

    sceKernelMprotect((void*)address, size, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_EXEC);

    return true;
}

bool Memory::ReadMemory(uint64_t address, void* buffer, size_t size) {

    void *start, *end;
    int prot;

    if (sceKernelQueryMemoryProtection((void*)address, &start, &end, &prot) < 0) {
        return false;
    }

    if (!(prot & SCE_KERNEL_PROT_CPU_READ)) {
        return false;
    }

    if ((uint64_t)address + size > (uint64_t)end) {
        return false;
    }

    memcpy(buffer, (void*)address, size);

    return true;
}
