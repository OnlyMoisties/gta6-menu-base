#pragma once
#include <stdint.h>

namespace Input {
	bool Install(uint64_t ebootBase, uint64_t ebootEnd);
	void Watch();

	uint32_t Held();
	uint32_t Pressed();
	void Poll();

	bool PressedRepeat(uint32_t button);

	void SetBlocking(bool block, uint32_t mask);
	uint32_t LiveButtons();
	uint32_t Sticks();
	uint32_t Triggers();
	void SetNeutralLeftStick(bool on);
}
