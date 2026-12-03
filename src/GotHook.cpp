#include "GotHook.h"
#include "Log.h"
#include <kernel.h>
#include <string.h>

static uint64_t ResolveSymbol(const char* moduleFile, const char* symbol)
{

	const char* prefixes[] = { "", "/system/common/lib/", "/system/priv/lib/" };
	for (const char* prefix : prefixes) {
		char path[256];
		strcpy(path, prefix);
		strcat(path, moduleFile);
		SceKernelModule handle = sceKernelLoadStartModule(path, 0, nullptr, 0, nullptr, nullptr);
		if (handle < 0) continue;
		void* addr = nullptr;
		if (sceKernelDlsym(handle, symbol, &addr) == 0 && addr) {
			Log("GotHook: %s!%s = %p (via %s)", moduleFile, symbol, addr, path);
			return (uint64_t)addr;
		}
	}
	Log("GotHook: could not resolve %s!%s", moduleFile, symbol);
	return 0;
}

uint64_t GotHookSlot(const char* name, uint64_t slotOffset, void* hook, uint64_t ebootBase, uint64_t ebootEnd,
                     void* volatile* origOut)
{
	uint64_t slot = ebootBase + slotOffset;
	if (slot + 8 > ebootEnd) {
		Log("GotHookSlot: %s slot eboot+0x%llx is outside the eboot", name, (unsigned long long)slotOffset);
		return 0;
	}
	SceKernelVirtualQueryInfo info;
	if (sceKernelVirtualQuery((void*)slot, 0, &info, sizeof(info)) < 0 || !info.isCommitted ||
		!(info.protection & SCE_KERNEL_PROT_CPU_READ)) {
		Log("GotHookSlot: %s slot %p not readable", name, (void*)slot);
		return 0;
	}
	uint64_t real = *(volatile uint64_t*)slot;

	SceKernelVirtualQueryInfo target;
	bool exec = real != 0 && sceKernelVirtualQuery((void*)real, 0, &target, sizeof(target)) >= 0 &&
		target.isCommitted && (target.protection & SCE_KERNEL_PROT_CPU_EXEC);
	bool insideEboot = real >= ebootBase && real < ebootEnd;

	if (real == 0 || (insideEboot && !exec)) {
		Log("GotHookSlot: %s slot %p holds 0x%llx (not a bound import) - wrong game version?",
			name, (void*)slot, (unsigned long long)real);
		return 0;
	}
	if (insideEboot)
		Log("GotHookSlot: %s slot points inside the eboot (loader shellcode?) - chaining to it", name);

	int oldProt = info.protection & (SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE);
	if (sceKernelMprotect((void*)(slot & ~0x3FFFull), 0x4000, SCE_KERNEL_PROT_CPU_RW) < 0) {
		Log("GotHookSlot: %s mprotect failed at %p", name, (void*)slot);
		return 0;
	}
	*origOut = (void*)real;
	__atomic_thread_fence(__ATOMIC_SEQ_CST);
	*(volatile uint64_t*)slot = (uint64_t)hook;
	sceKernelMprotect((void*)(slot & ~0x3FFFull), 0x4000, oldProt ? oldProt : SCE_KERNEL_PROT_CPU_READ);
	Log("GotHookSlot: %s slot %p (eboot+0x%llx) 0x%llx -> hook", name, (void*)slot,
		(unsigned long long)slotOffset, (unsigned long long)real);
	return real;
}

uint64_t GotHook(const char* moduleFile, const char* symbol, void* hook, uint64_t ebootBase, uint64_t ebootEnd,
                 void* volatile* origOut)
{
	uint64_t real = ResolveSymbol(moduleFile, symbol);
	if (!real) return 0;

	int replaced = 0;
	void* addr = (void*)ebootBase;
	SceKernelVirtualQueryInfo info;
	while (sceKernelVirtualQuery(addr, SCE_KERNEL_VQ_FIND_NEXT, &info, sizeof(info)) >= 0) {
		uint64_t start = (uint64_t)info.start, end = (uint64_t)info.end;
		if (start >= ebootEnd) break;

		bool readable = info.protection & SCE_KERNEL_PROT_CPU_READ;
		bool exec = info.protection & SCE_KERNEL_PROT_CPU_EXEC;
		if (info.isCommitted && readable && !exec) {
			for (uint64_t p = start; p + 8 <= end; p += 8) {
				if (*(volatile uint64_t*)p != real) continue;
				int oldProt = info.protection;
				bool writable = false;
				if (!writable && sceKernelMprotect((void*)(p & ~0x3FFFull), 0x4000, SCE_KERNEL_PROT_CPU_RW) < 0) {
					Log("GotHook: mprotect failed at %p", (void*)p);
					continue;
				}
				*origOut = (void*)real;
				__atomic_thread_fence(__ATOMIC_SEQ_CST);
				*(volatile uint64_t*)p = (uint64_t)hook;
				if (!writable) sceKernelMprotect((void*)(p & ~0x3FFFull), 0x4000, oldProt);
				Log("GotHook: %s slot %p (eboot+0x%llx) -> hook", symbol, (void*)p, (unsigned long long)(p - ebootBase));
				replaced++;
			}
		}
		if (end <= start) break;
		addr = (void*)end;
	}

	if (!replaced) {
		Log("GotHook: no GOT slot found for %s (game may not import it)", symbol);
		return 0;
	}
	return real;
}
