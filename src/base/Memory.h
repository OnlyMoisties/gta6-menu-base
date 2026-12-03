#pragma once
#include <stdint.h>
#include <kernel.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <sys/dmem.h>

struct BaseAddresses {
	uint64_t base;
	uint64_t end;
};

class Memory
{
public:
	Memory(void);
	~Memory(void);

	BaseAddresses FindExecutableBase();

	uint64_t FindPattern(const std::string& pattern);

	uint64_t FindPatternInRange(uint64_t startAddr, uint64_t endAddr, const std::string& pattern);

	bool WriteMemory(uint64_t address, const void* data, size_t size);

	bool ReadMemory(uint64_t address, void* buffer, size_t size);

private:

	std::vector<std::pair<uint8_t, bool>> ParsePattern(const std::string& pattern);

	uint64_t SearchRegion(uint64_t regionStart, uint64_t regionEnd, const std::vector<std::pair<uint8_t, bool>>& bytes);
};
