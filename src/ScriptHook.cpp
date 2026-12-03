#include "ScriptHook.h"
#include "Log.h"
#include <kernel.h>
#include <string.h>
#include <stdio.h>
#include <atomic>

namespace ScriptHook {
namespace {
	const uint64_t kSite = 0x6C7C1FB;
	const uint64_t kLockFn   = 0x1050;
	const uint64_t kTramp = 0x8F6BE00;
	const size_t   kTrampMax = 0x40;

	uint64_t s_base = 0;
	std::atomic<bool> s_installed{false};
	std::atomic<int> s_busy{0};
	std::atomic<uint64_t> s_lastMs{0};
	std::atomic<uint64_t> s_ticks{0};
	TickFn s_tick[16] = {};
	char s_status[96] = "off";

	bool Unlock(uint64_t a, uint64_t n)
	{
		uint64_t lo = a & ~0x3FFFull, hi = (a + n + 0x3FFF) & ~0x3FFFull;
		return sceKernelMprotect((void*)lo, hi - lo, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_CPU_EXEC) >= 0;
	}
	void Relock(uint64_t a, uint64_t n)
	{
		uint64_t lo = a & ~0x3FFFull, hi = (a + n + 0x3FFF) & ~0x3FFFull;
		sceKernelMprotect((void*)lo, hi - lo, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_EXEC);
	}

	size_t BuildTramp(uint8_t* t, uint64_t at, uint64_t entry, uint64_t lockFn)
	{
		size_t n = 0;
		t[n++] = 0x57;
		t[n++] = 0x48; t[n++] = 0xB8; memcpy(t + n, &entry, 8); n += 8;
		t[n++] = 0xFF; t[n++] = 0xD0;
		t[n++] = 0x5F;
		t[n++] = 0xE9;
		int32_t rel = (int32_t)(lockFn - (at + n + 4));
		memcpy(t + n, &rel, 4); n += 4;
		return n;
	}

	uint64_t ThreadPointer() { uint64_t tp; __asm__ volatile("mov %%fs:0, %0" : "=r"(tp)); return tp; }
}

extern "C" void ScriptHookEntry()
{

	uint64_t tp = ThreadPointer();
	if (!tp || (tp & 7) || ((tp - 0x10000) >> 16) >= 0x7FFFFFFF) return;
	if (*(volatile uint64_t*)(tp - 0x180) == 0) return;
	uint64_t now = sceKernelGetProcessTime() / 1000;
	if (now - s_lastMs.load() < 16) return;
	if (s_busy.exchange(1)) return;
	s_lastMs.store(now);
	s_ticks.fetch_add(1);
	for (TickFn f : s_tick) if (f) f();
	s_busy.store(0);
}

volatile uint64_t g_hookCookie = 0;
void Init(uint64_t base) { s_base = base; g_hookCookie = 0x1296579B443FC060ull ^ base; }

bool Install()
{
	if (s_installed.load()) return true;
	if (!s_base) return false;
	uint64_t site = s_base + kSite, tramp = s_base + kTramp, lockFn = s_base + kLockFn;
	uint8_t want[kTrampMax];
	memset(want, 0xCC, sizeof(want));
	size_t len = BuildTramp(want, tramp, (uint64_t)&ScriptHookEntry, lockFn);

	if (!Unlock(site, 5) || !Unlock(tramp, kTrampMax)) { snprintf(s_status, sizeof(s_status), "can't unlock code"); Log("ScriptHook: %s", s_status); return false; }
	uint8_t cur[5]; memcpy(cur, (void*)site, 5);
	int32_t rel; memcpy(&rel, cur + 1, 4);
	uint64_t target = site + 5 + (int64_t)rel;
	bool ok = true;
	if (cur[0] != 0xE8) { snprintf(s_status, sizeof(s_status), "site is not a call (%02x)", cur[0]); ok = false; }
	else if (target == tramp) { snprintf(s_status, sizeof(s_status), "already installed"); s_installed.store(true); }
	else if (target != lockFn) { snprintf(s_status, sizeof(s_status), "another mod owns the site (-> %llx)", (unsigned long long)(target - s_base)); ok = false; }
	if (ok && !s_installed.load()) {
		uint8_t old[kTrampMax]; memcpy(old, (void*)tramp, kTrampMax);
		bool empty = true;
		for (size_t i = 0; i < kTrampMax; i++) if (old[i] != 0 && old[i] != 0xCC) empty = false;
		if (!empty && memcmp(old, want, len) != 0) { snprintf(s_status, sizeof(s_status), "trampoline space in use"); ok = false; }
		if (ok) {
			memcpy((void*)tramp, want, len);
			int32_t nrel = (int32_t)(tramp - (site + 5));
			*(volatile int32_t*)(site + 1) = nrel;
			snprintf(s_status, sizeof(s_status), "installed (trampoline %llx)", (unsigned long long)(tramp - s_base));
			s_installed.store(true);
		}
	}
	Relock(tramp, kTrampMax);
	Relock(site, 5);
	Log("ScriptHook: %s", s_status);
	return s_installed.load();
}

bool Installed() { return s_installed.load(); }
uint64_t Ticks() { return s_ticks.load(); }
const char* Status() { return s_status; }
void AddTick(TickFn f)
{
	for (TickFn& t : s_tick) if (t == f) return;
	for (TickFn& t : s_tick) if (!t) { t = f; return; }
}
}
