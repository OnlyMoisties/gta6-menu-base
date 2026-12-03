#include "Input.h"
#include "GotHook.h"
#include "Offsets.h"
#include "Gta6.h"
#include "Log.h"
#include <kernel.h>
#include <pad.h>
#include <atomic>

namespace {
	typedef int (*PadReadState_t)(int32_t, ScePadData*);
	typedef int (*PadRead_t)(int32_t, ScePadData*, int32_t);

	PadReadState_t volatile g_origReadState = nullptr;
	PadRead_t g_origRead = nullptr;

	std::atomic<uint32_t> g_live{0};
	std::atomic<uint32_t> g_sticks{0x80808080u};
	std::atomic<uint32_t> g_triggers{0};
	std::atomic<bool> g_neutralLeft{false};
	std::atomic<bool> g_block{false};
	std::atomic<uint32_t> g_blockMask{0};

	uint32_t g_held = 0, g_prev = 0, g_pressed = 0;
	uint64_t g_holdStart[32] = {};
	uint64_t g_lastRepeat[32] = {};

	uint64_t NowMs()
	{
		return sceKernelGetProcessTime() / 1000;
	}

	void Filter(ScePadData* data)
	{
		g_live.store(data->buttons);
		g_sticks.store((uint32_t)data->leftStick.x | ((uint32_t)data->leftStick.y << 8) | ((uint32_t)data->rightStick.x << 16) | ((uint32_t)data->rightStick.y << 24));
		g_triggers.store((uint32_t)data->analogButtons.l2 | ((uint32_t)data->analogButtons.r2 << 8));
		if (g_neutralLeft.load()) { data->leftStick.x = 128; data->leftStick.y = 128; data->analogButtons.l2 = 0; data->analogButtons.r2 = 0; }
		if (g_block.load())
			data->buttons &= ~g_blockMask.load();
	}

	int Hook_ReadState(int32_t handle, ScePadData* data)
	{
		int ret = g_origReadState(handle, data);
		if (ret == 0 && data && data->connected) Filter(data);
		Gta6::OnGameThread();
		return ret;
	}

	int Hook_Read(int32_t handle, ScePadData* data, int32_t num)
	{
		int ret = g_origRead(handle, data, num);
		if (ret > 0 && data) {
			for (int i = 0; i < ret; i++) Filter(&data[i]);
		}
		return ret;
	}
}

namespace {
	uint64_t g_base = 0, g_end = 0;
}

namespace Input {

volatile uint64_t g_padEpoch = 0;
bool Install(uint64_t ebootBase, uint64_t ebootEnd)
{
	g_base = ebootBase; g_end = ebootEnd;
	g_padEpoch = 0xF555C05FB8D59E68ull ^ ebootEnd;

	if (!GotHookSlot("scePadReadState", Offsets::GOT_scePadReadState, (void*)Hook_ReadState, ebootBase, ebootEnd,
			(void* volatile*)&g_origReadState))
		GotHook("libScePad.sprx", "scePadReadState", (void*)Hook_ReadState, ebootBase, ebootEnd,
			(void* volatile*)&g_origReadState);
	bool ok = g_origReadState || g_origRead;
	Log("Input: scePadReadState %s, scePadRead %s", g_origReadState ? "hooked" : "-", g_origRead ? "hooked" : "-");
	return ok;
}

void Watch()
{
	static uint64_t s_last = 0;
	uint64_t now = NowMs();
	if (!g_base || now - s_last < 1000) return;
	s_last = now;
	uint64_t slot = g_base + Offsets::GOT_scePadReadState;
	uint64_t cur = *(volatile uint64_t*)slot;
	if (cur == (uint64_t)Hook_ReadState || cur == 0) return;
	Log("Input: pad hook was replaced (slot now 0x%llx) - hooking again", (unsigned long long)cur);
	GotHookSlot("scePadReadState", Offsets::GOT_scePadReadState, (void*)Hook_ReadState, g_base, g_end,
		(void* volatile*)&g_origReadState);
}

void Poll()
{
	g_prev = g_held;
	g_held = g_live.load();
	g_pressed = g_held & ~g_prev;
	uint64_t now = NowMs();
	for (int i = 0; i < 32; i++) {
		if (g_pressed & (1u << i)) { g_holdStart[i] = now; g_lastRepeat[i] = now; }
	}
}

uint32_t Held() { return g_held; }
uint32_t LiveButtons() { return g_live.load(); }
uint32_t Sticks() { return g_sticks.load(); }
uint32_t Triggers() { return g_triggers.load(); }
void SetNeutralLeftStick(bool on) { g_neutralLeft.store(on); }
uint32_t Pressed() { return g_pressed; }

bool PressedRepeat(uint32_t button)
{
	if (g_pressed & button) return true;
	if (!(g_held & button)) return false;
	int bit = __builtin_ctz(button);
	uint64_t now = NowMs();
	const uint64_t delay = 350, rate = 80;
	if (now - g_holdStart[bit] > delay && now - g_lastRepeat[bit] > rate) {
		g_lastRepeat[bit] = now;
		return true;
	}
	return false;
}

void SetBlocking(bool block, uint32_t mask)
{
	g_blockMask.store(mask);
	g_block.store(block);
}

}
