#include "NativeWatch.h"
#include "NativeInvoker.h"
#include "Log.h"
#include <kernel.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <atomic>

namespace NativeWatch {
namespace {
const int kNativeCount = 6472;
uint64_t s_base = 0;
const uint64_t kSite = 0xF954CC;
const uint64_t kStub = 0x8F6BE40;
const size_t kSiteLen = 11, kStubMax = 0xC0;
const uint8_t kSiteBytes[kSiteLen] = { 0x44, 0x89, 0xAC, 0xC8, 0x0C, 0xF7, 0xFF, 0xFF, 0x41, 0xFF, 0xD4 };
const uint64_t kBackTo = 0xF954D7;

struct ByHandler { uint32_t handler; uint32_t index; };
ByHandler* s_byHandler = nullptr;
std::atomic<uint32_t>* s_calls = nullptr;
uint64_t* s_args = nullptr;
std::atomic<uint32_t>* s_window = nullptr;

struct Unk { std::atomic<uint32_t> off; std::atomic<uint32_t> count; };
Unk* s_unk = nullptr;
std::atomic<uint32_t> s_unknown{0};
std::atomic<bool> s_running{false};
char s_status[96] = "off";

struct Context { uint64_t* args; void* ret; int32_t argc; uint32_t reserved; };

int Lookup(uint32_t off)
{
	int lo = 0, hi = kNativeCount - 1;
	while (lo <= hi) {
		int mid = (lo + hi) >> 1;
		if (s_byHandler[mid].handler == off) return (int)s_byHandler[mid].index;
		if (s_byHandler[mid].handler < off) lo = mid + 1; else hi = mid - 1;
	}
	return -1;
}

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

int CmpHandler(const void* a, const void* b)
{
	uint32_t x = ((const ByHandler*)a)->handler, y = ((const ByHandler*)b)->handler;
	return x < y ? -1 : x > y ? 1 : 0;
}
bool Prepare()
{
	if (s_byHandler) return true;
	s_byHandler = (ByHandler*)malloc(sizeof(ByHandler) * kNativeCount);
	s_calls = (std::atomic<uint32_t>*)calloc(kNativeCount, sizeof(std::atomic<uint32_t>));
	s_args = (uint64_t*)calloc((size_t)kNativeCount * 4, 8);
	s_window = (std::atomic<uint32_t>*)calloc(kNativeCount, sizeof(std::atomic<uint32_t>));
	s_unk = (Unk*)calloc(1024, sizeof(Unk));
	if (!s_byHandler || !s_calls || !s_args || !s_window || !s_unk) return false;
	for (int i = 0; i < kNativeCount; i++) { uint64_t h; uint32_t off; NativeInvoker::Entry(i, &h, &off); s_byHandler[i] = { off, (uint32_t)i }; }
	qsort(s_byHandler, kNativeCount, sizeof(ByHandler), CmpHandler);
	return true;
}

size_t BuildStub(uint8_t* t, uint64_t at, uint64_t fn, uint64_t back)
{
	size_t n = 0;
	auto put = [&](std::initializer_list<uint8_t> b) { for (uint8_t x : b) t[n++] = x; };
	put({ 0x44, 0x89, 0xAC, 0xC8, 0x0C, 0xF7, 0xFF, 0xFF });
	put({ 0x50, 0x51, 0x52, 0x56, 0x57, 0x41, 0x50, 0x41, 0x51, 0x41, 0x52, 0x41, 0x53 });
	put({ 0x48, 0x83, 0xEC, 0x08 });
	put({ 0x48, 0x89, 0xFE });
	put({ 0x4C, 0x89, 0xE7 });
	put({ 0x48, 0xB8 }); memcpy(t + n, &fn, 8); n += 8;
	put({ 0xFF, 0xD0 });
	put({ 0x48, 0x83, 0xC4, 0x08 });
	put({ 0x41, 0x5B, 0x41, 0x5A, 0x41, 0x59, 0x41, 0x58, 0x5F, 0x5E, 0x5A, 0x59, 0x58 });
	put({ 0x41, 0xFF, 0xD4 });
	t[n++] = 0xE9;
	int32_t rel = (int32_t)(back - (at + n + 4)); memcpy(t + n, &rel, 4); n += 4;
	return n;
}
}

extern "C" void NativeWatchOnNative(uint64_t handler, Context* ctx)
{
	if (!s_running.load(std::memory_order_relaxed)) return;
	int i = Lookup((uint32_t)(handler - s_base));
	if (i < 0) {
		s_unknown.fetch_add(1, std::memory_order_relaxed);
		uint32_t off = (uint32_t)(handler - s_base);
		if (!off) return;
		uint32_t h = (off * 2654435761u) >> 22;
		for (int k = 0; k < 16; k++) {
			Unk& u = s_unk[(h + k) & 1023];
			uint32_t cur = u.off.load(std::memory_order_relaxed);
			if (cur == off) { u.count.fetch_add(1, std::memory_order_relaxed); return; }
			if (!cur) {
				uint32_t z = 0;
				if (u.off.compare_exchange_strong(z, off) || z == off) { u.count.fetch_add(1, std::memory_order_relaxed); return; }
			}
		}
		return;
	}
	s_calls[i].fetch_add(1, std::memory_order_relaxed);
	s_window[i].fetch_add(1, std::memory_order_relaxed);
	if (ctx && ctx->args && ctx->argc > 0) {
		int n = ctx->argc < 4 ? ctx->argc : 4;
		for (int k = 0; k < n; k++) s_args[i * 4 + k] = ctx->args[k];
	}
}

void Init(uint64_t base) { s_base = base; }

bool Start()
{
	if (s_running.load()) return true;
	if (!s_base || !Prepare()) { snprintf(s_status, sizeof(s_status), "not ready"); return false; }
	uint64_t site = s_base + kSite, stub = s_base + kStub;
	if (!Unlock(site, kSiteLen) || !Unlock(stub, kStubMax)) { snprintf(s_status, sizeof(s_status), "can't unlock code"); return false; }
	bool ok = !memcmp((void*)site, kSiteBytes, kSiteLen);
	if (!ok) snprintf(s_status, sizeof(s_status), "call site bytes differ (other build or patched)");
	if (ok) {
		for (size_t i = 0; i < kStubMax; i++) if (((uint8_t*)stub)[i] != 0 && ((uint8_t*)stub)[i] != 0xCC) { ok = false; snprintf(s_status, sizeof(s_status), "stub space in use"); break; }
	}
	if (ok) {
		uint8_t t[kStubMax];
		size_t n = BuildStub(t, stub, (uint64_t)&NativeWatchOnNative, s_base + kBackTo);
		memcpy((void*)stub, t, n);
		s_running.store(true);
		uint8_t j[kSiteLen];
		j[0] = 0xE9; int32_t rel = (int32_t)(stub - (site + 5)); memcpy(j + 1, &rel, 4);
		for (size_t i = 5; i < kSiteLen; i++) j[i] = 0x90;

		uint64_t first; memcpy(&first, j, 8);
		*(volatile uint64_t*)site = first;
		memcpy((void*)(site + 8), j + 8, 3);
		snprintf(s_status, sizeof(s_status), "watching (stub %llx)", (unsigned long long)kStub);
	}
	Relock(stub, kStubMax);
	Relock(site, kSiteLen);
	Log("[watch] %s", s_status);
	return ok;
}

void Stop()
{
	if (!s_running.load()) return;
	uint64_t site = s_base + kSite;
	if (Unlock(site, kSiteLen)) {
		memcpy((void*)(site + 8), kSiteBytes + 8, 3);
		uint64_t first; memcpy(&first, kSiteBytes, 8);
		*(volatile uint64_t*)site = first;
		Relock(site, kSiteLen);
	}
	s_running.store(false);
	snprintf(s_status, sizeof(s_status), "stopped");
	Log("[watch] stopped");
}

bool Running() { return s_running.load(); }

void Reset()
{
	if (!s_calls) return;
	for (int i = 0; i < kNativeCount; i++) s_calls[i].store(0);
	s_unknown.store(0);
	snprintf(s_status, sizeof(s_status), "counts reset");
}

void Dump()
{
	if (!s_calls) { snprintf(s_status, sizeof(s_status), "nothing recorded"); return; }
	int fd = sceKernelOpen("/data/GTA6Menu/native_calls.tsv", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
	if (fd < 0) { snprintf(s_status, sizeof(s_status), "cannot write native_calls.tsv"); return; }
	char line[128];
	int used = 0;
	for (int i = 0; i < kNativeCount; i++) {
		uint32_t c = s_calls[i].load();
		if (!c) continue;
		used++;
		uint64_t hash = 0; uint32_t off = 0; NativeInvoker::Entry(i, &hash, &off);
		const uint64_t* a = s_args + i * 4;
		int len = snprintf(line, sizeof(line), "%016llx\t%u\t%016llx\t%016llx\t%016llx\t%016llx\n", (unsigned long long)hash, c,
			(unsigned long long)a[0], (unsigned long long)a[1], (unsigned long long)a[2], (unsigned long long)a[3]);
		sceKernelWrite(fd, line, len);
	}
	sceKernelClose(fd);

	fd = sceKernelOpen("/data/GTA6Menu/native_unknown.tsv", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
	int unk = 0;
	if (fd >= 0) {
		for (int k = 0; k < 1024; k++) {
			uint32_t off = s_unk[k].off.load();
			if (!off) continue;
			unk++;
			int len = snprintf(line, sizeof(line), "%07x\t%u\n", off, s_unk[k].count.load());
			sceKernelWrite(fd, line, len);
		}
		sceKernelClose(fd);
	}
	snprintf(s_status, sizeof(s_status), "%d natives used, %d other targets: native_calls.tsv", used, unk);
	Log("[watch] dump: %s", s_status);
}

void DumpWindow(const char* label)
{
	if (!s_window || !label) return;
	char path[96];
	snprintf(path, sizeof(path), "/data/GTA6Menu/native_calls_%s.tsv", label);
	int fd = sceKernelOpen(path, SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_APPEND, 0777);
	char line[48];
	for (int i = 0; i < kNativeCount; i++) {
		uint32_t c = s_window[i].exchange(0);
		if (!c || fd < 0) continue;
		uint64_t hash = 0; uint32_t off = 0; NativeInvoker::Entry(i, &hash, &off);
		int len = snprintf(line, sizeof(line), "%016llx\t%u\n", (unsigned long long)hash, c);
		sceKernelWrite(fd, line, len);
	}
	if (fd >= 0) sceKernelClose(fd);
}

const char* Status() { return s_status; }
}
