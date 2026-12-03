#include <kernel.h>
#include <pad.h>
#include <stdio.h>
#include <string.h>
#include "base/Memory.h"
#include "base/Notify.h"
#include "Log.h"
#include "Input.h"
#include "Natives.h"
#include "Gta6.h"
#include "Gta6More.h"
#include "XeMoRadio.h"
#include "Lab.h"
#include "Lab2.h"
#include "Lab3.h"
#include "Lab4.h"
#include "Lab5.h"
#include "Fun.h"
#include "Fun2.h"
#include "ScriptHook.h"
#include "AnimPlayer.h"

namespace {

void ExampleShortcuts()
{
	static bool s_god = false;
	uint32_t held = Input::Held(), pressed = Input::Pressed();
	if (!(held & SCE_PAD_BUTTON_R3)) return;
	if (pressed & SCE_PAD_BUTTON_UP) {
		s_god = !s_god;
		Gta6::SetGodMode(s_god);
		Log("example: god mode %s", s_god ? "on" : "off");
	}
	if (pressed & SCE_PAD_BUTTON_DOWN) {
		Lab::Request(Lab::A_TeleportWaypoint);
		Log("example: teleport to waypoint");
	}
	if (pressed & SCE_PAD_BUTTON_LEFT) {
		bool* fly = Lab3::Switch(Lab3::T_FlyCar);
		*fly = !*fly;
		Log("example: flying car %s", *fly ? "on" : "off");
	}
}

BaseAddresses FindGame()
{
	BaseAddresses r = { 0, 0 };

	SceKernelVirtualQueryInfo info;
	uint64_t addr = 0x400000, lo = 0, hi = 0;
	while (addr < 0x100000000ull && sceKernelVirtualQuery((void*)addr, SCE_KERNEL_VQ_FIND_NEXT, &info, sizeof(info)) >= 0) {
		if ((uint64_t)info.start >= 0x100000000ull) break;
		if (strstr(info.name, "executable") && info.isCommitted) { if (!lo) lo = (uint64_t)info.start; hi = (uint64_t)info.end; }
		if ((uint64_t)info.end <= addr) break;
		addr = (uint64_t)info.end;
	}
	if (lo) r = { lo, hi };
	Memory memory;
	for (int tries = 0; tries < 60 && !r.base; tries++) {
		r = memory.FindExecutableBase();
		if (!r.base) sceKernelSleep(1);
	}
	return r;
}

void* MainThread(void*)
{
	LogInit();
	Log("menu base %s %s", __DATE__, __TIME__);
	BaseAddresses game = FindGame();
	if (!game.base) {
		Log("game range not found, giving up");
		NotifyDevice("cxml://psnotification/tex_icon_ban", "Menu base: game not found");
		return nullptr;
	}
	Log("game 0x%llx - 0x%llx", (unsigned long long)game.base, (unsigned long long)game.end);

	Gta6::Init(game.base, game.end);
	ScriptHook::Init(game.base);
	XeMoRadio::Init(game.base);
	Lab::Init(game.base);
	Fun::Init(game.base);
	Fun2::Init(game.base);
	Lab2::Init(game.base);
	Lab3::Init(game.base);
	Lab4::Init(game.base);
	Lab5::Init(game.base);
	AnimPlayer::Init();

	if (!Input::Install(game.base, game.end)) {
		Log("pad hook failed");
		NotifyDevice("cxml://psnotification/tex_icon_ban", "Menu base: pad hook failed");
		return nullptr;
	}
	NotifyDevice("cxml://psnotification/tex_icon_system", "Menu base loaded (works in story mode)");

	uint64_t last = 0;
	for (;;) {
		uint64_t now = sceKernelGetProcessTime() / 1000;
		if (now - last >= 16) {
			last = now;
			Input::Poll();
			ExampleShortcuts();
			XeMoRadio::Tick();
			Fun::MenuTick();
			Fun2::MenuTick();
		}
		sceKernelUsleep(2000);
	}
	return nullptr;
}

}

extern "C" {

int module_start(size_t, const void*)
{
	static bool started = false;
	if (started) return 0;
	started = true;

	ScePthreadAttr attr;
	scePthreadAttrInit(&attr);
	scePthreadAttrSetstacksize(&attr, 128 * 1024);
	ScePthread thread;
	scePthreadCreate(&thread, &attr, MainThread, nullptr, "MenuBase");
	scePthreadAttrDestroy(&attr);
	scePthreadDetach(thread);
	return 0;
}

int module_stop(size_t, const void*) { return 0; }

}
