#pragma once
#include <stdint.h>

namespace Scan {
	void Start(int64_t value);
	void Refine(int64_t value);
	void Write(int64_t value);
	void Step();
	bool Busy();
	int Hits();
	const char* Status();
}
