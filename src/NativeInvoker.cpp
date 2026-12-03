#include "NativeInvoker.h"
#include "NativeTable.h"
#include "Log.h"
#include <kernel.h>

namespace NativeInvoker {

namespace {
	uint64_t s_base = 0;

	struct Context { uint64_t* args; void* ret; int32_t argc; uint32_t reserved; };
	typedef void (*Handler_t)(Context*);

	const uint64_t kThreadMap = 0xE546310;
	const uint32_t kThreadState = 0x34C;

	int Find(uint64_t hash)
	{
		int lo = 0, hi = kNativeCount - 1;
		while (lo <= hi) {
			int mid = (lo + hi) / 2;
			if (kNatives[mid].hash == hash) return mid;
			if (kNatives[mid].hash < hash) lo = mid + 1; else hi = mid - 1;
		}
		return -1;
	}

	bool Readable(const void* p, uint64_t len)
	{
		SceKernelVirtualQueryInfo info;
		if (!p || sceKernelVirtualQuery(p, 0, &info, sizeof(info)) < 0) return false;
		return info.isCommitted && (info.protection & SCE_KERNEL_PROT_CPU_READ) &&
			(uint64_t)info.start <= (uint64_t)p && (uint64_t)info.end >= (uint64_t)p + len;
	}

	uint8_t* AnyScriptThread()
	{
		uint32_t cap = *(volatile uint32_t*)(s_base + kThreadMap);
		uint8_t* e = *(uint8_t**)(s_base + kThreadMap + 8);
		if (!e || !cap || cap > 65536 || !Readable(e, 16ull * cap)) return nullptr;
		for (uint32_t i = 0; i < cap; i++) {
			uint32_t id = *(uint32_t*)(e + 16 * i);
			uint8_t* t = *(uint8_t**)(e + 16 * i + 8);
			if (!id || !t || !Readable(t, kThreadState + 4)) continue;
			if (t[kThreadState] == 7) continue;
			return t;
		}
		return nullptr;
	}

	struct ScriptGuard {
		uint64_t* holder = nullptr;
		bool swapped = false;
		ScriptGuard()
		{
			uint64_t tcb;
			__asm__ volatile("movq %%fs:0, %0" : "=r"(tcb));
			if (!Readable((void*)(tcb - 384), 8)) return;
			holder = *(uint64_t**)(tcb - 384);
			if (!holder || !Readable(holder, 16) || holder[1]) return;
			if (uint8_t* t = AnyScriptThread()) { holder[1] = (uint64_t)t; swapped = true; }
		}
		~ScriptGuard() { if (swapped) holder[1] = 0; }
	};
}

volatile uint64_t g_invokerSeed = 0;
void Init(uint64_t base)
{
	s_base = base;
	g_invokerSeed = 0x440B0340D66FAE15ull ^ base;
	Log("NativeInvoker: %d natives", kNativeCount);
}

bool Has(uint64_t hash) { return Find(hash) >= 0; }
int Count() { return kNativeCount; }
bool Entry(int i, uint64_t* hash, uint32_t* handler)
{
	if (i < 0 || i >= kNativeCount) return false;
	*hash = kNatives[i].hash;
	*handler = kNatives[i].handler;
	return true;
}

bool Call::Run()
{
	int i = Find(m_hash);
	if (i < 0) { Log("NativeInvoker: %016llx not found", (unsigned long long)m_hash); return false; }
	Context ctx = { m_args, m_ret, m_n, 0 };
	ScriptGuard guard;
	((Handler_t)(s_base + kNatives[i].handler))(&ctx);
	return true;
}

}
