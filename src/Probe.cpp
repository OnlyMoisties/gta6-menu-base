#include "Probe.h"
#include "NativeInvoker.h"
#include "ScriptHook.h"
#include "Gta6.h"
#include "Log.h"
#include "NativeWatch.h"
#include <kernel.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <atomic>

namespace Probe {
namespace {
using NativeInvoker::Call;
using NativeInvoker::Ref;
using NativeInvoker::Vec3;

struct Entry { uint64_t hash; uint8_t kind; char args[6]; };
Entry* s_list = nullptr;
int s_count = 0;
uint64_t s_bad[256];
int s_badN = 0;
char s_status[96] = "idle";
char s_label[32] = "";
std::atomic<bool> s_req{false};
int s_pos = -1;
int s_fd = -1, s_atFd = -1;
int s_done = 0, s_skipped = 0;

int ReadFile(const char* path, char* buf, int cap)
{
	int fd = sceKernelOpen(path, SCE_KERNEL_O_RDONLY, 0);
	if (fd < 0) return -1;
	int n = (int)sceKernelRead(fd, buf, cap - 1);
	sceKernelClose(fd);
	if (n < 0) return -1;
	buf[n] = 0;
	return n;
}
void Append(const char* path, const char* text)
{
	int fd = sceKernelOpen(path, SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_APPEND, 0777);
	if (fd < 0) return;
	sceKernelWrite(fd, text, strlen(text));
	sceKernelClose(fd);
}
bool IsBad(uint64_t h) { for (int i = 0; i < s_badN; i++) if (s_bad[i] == h) return true; return false; }

bool LoadList()
{
	if (s_list) return true;
	SceKernelStat st;
	const char* path = "/data/GTA6Menu/probe.txt";
	if (sceKernelStat(path, &st) < 0 || st.st_size <= 0) return false;
	char* text = (char*)malloc((size_t)st.st_size + 1);
	if (!text || ReadFile(path, text, (int)st.st_size + 1) <= 0) { free(text); return false; }
	int lines = 1;
	for (char* p = text; *p; p++) if (*p == '\n') lines++;
	s_list = (Entry*)calloc((size_t)lines, sizeof(Entry));
	for (char* p = text; *p && s_list;) {
		char* e = p; while (*e && *e != '\n') e++;
		char c = *e; *e = 0;
		unsigned long long h = 0; int k = 0;
		char a[8] = "e";
		if (sscanf(p, "%llx %d %7s", &h, &k, a) >= 2 && h) {
			Entry& n = s_list[s_count++];
			n.hash = (uint64_t)h; n.kind = (uint8_t)k;
			snprintf(n.args, sizeof(n.args), "%s", a);
		}
		if (!c) break;
		p = e + 1;
	}
	free(text);
	return s_count > 0;
}
void LoadBad()
{

	static char at[64];
	if (ReadFile("/data/GTA6Menu/probe_at.txt", at, sizeof(at)) > 0 && strncmp(at, "done", 4)) {
		unsigned long long h = 0;
		if (sscanf(at, "%llx", &h) == 1 && h) {
			char line[32]; snprintf(line, sizeof(line), "%016llx\n", h);
			Append("/data/GTA6Menu/probe_bad.txt", line);
			Log("[probe] %016llx crashed the game last time: skipped from now on", h);
		}
	}
	s_badN = 0;
	static char bad[256 * 18 + 1];
	if (ReadFile("/data/GTA6Menu/probe_bad.txt", bad, sizeof(bad)) > 0)
		for (char* p = bad; *p && s_badN < 256;) {
			unsigned long long h = strtoull(p, &p, 16);
			if (h) s_bad[s_badN++] = h;
			while (*p == '\n' || *p == '\r' || *p == ' ') p++;
			if (!h && *p) p++;
		}
}
void MarkAt(const char* text)
{
	if (s_atFd < 0) return;
	char buf[24];
	snprintf(buf, sizeof(buf), "%-20s", text);
	sceKernelLseek(s_atFd, 0, SEEK_SET);
	sceKernelWrite(s_atFd, buf, 20);
}

void Record(const char* target, const Entry& e, Call& c)
{
	char line[160];
	if (e.kind == 0) { int v = c.Get<int>(); snprintf(line, sizeof(line), "%s\t%016llx\t%s\tint\t%d\n", s_label, (unsigned long long)e.hash, target, v); }
	else if (e.kind == 1) { float v = c.Get<float>(); snprintf(line, sizeof(line), "%s\t%016llx\t%s\tfloat\t%.4f\n", s_label, (unsigned long long)e.hash, target, v); }
	else if (e.kind == 2) { Vec3 v = c.Get<Vec3>(); snprintf(line, sizeof(line), "%s\t%016llx\t%s\tvec\t%.3f %.3f %.3f\n", s_label, (unsigned long long)e.hash, target, v.x, v.y, v.z); }
	else { Ref v = c.Get<Ref>(); snprintf(line, sizeof(line), "%s\t%016llx\t%s\tent\t%016llx %016llx\n", s_label, (unsigned long long)e.hash, target, (unsigned long long)v.lo, (unsigned long long)v.hi); }
	sceKernelWrite(s_fd, line, strlen(line));
}

void Finish(const char* why)
{
	MarkAt("done");
	if (s_fd >= 0) sceKernelClose(s_fd);
	if (s_atFd >= 0) sceKernelClose(s_atFd);
	s_fd = s_atFd = -1;
	s_pos = -1;
	snprintf(s_status, sizeof(s_status), "'%s': %s (%d called, %d skipped)", s_label, why, s_done, s_skipped);
	Log("[probe] snapshot %s", s_status);
}

std::atomic<bool> s_findReq{false};
uint64_t s_gameBase = 0;
void FindCallers()
{
	uint64_t rsp; __asm__ volatile("mov %%rsp, %0" : "=r"(rsp));
	const uint64_t lo = s_gameBase + 0x1000, hi = s_gameBase + 0x8F69000;

	SceKernelVirtualQueryInfo info;
	if (sceKernelVirtualQuery((void*)rsp, 0, &info, sizeof(info)) < 0 || !info.isCommitted) { Log("[probe] caller scan: stack not readable"); return; }
	int words = (int)(((uint64_t)info.end - rsp) / 8);
	if (words > 2048) words = 2048;
	int found = 0;
	for (int i = 0; i < words && found < 64; i++) {
		uint64_t v = ((volatile uint64_t*)rsp)[i];
		if (v < lo + 8 || v >= hi) continue;

		const char* how = "code ptr";
		found++;
		Log("[probe] caller %2d: stack+0x%03x -> 0x%07llx (static) after %s", found, i * 8, (unsigned long long)(v - s_gameBase), how);
	}
	Log("[probe] caller scan done: %d return addresses", found);
	snprintf(s_status, sizeof(s_status), "caller scan: %d addresses logged", found);
}

std::atomic<bool> s_auto{true};
uint64_t s_readySince = 0, s_lastSave = 0;
uint32_t s_autoDone = 0;
bool s_watchTried = false;
void AutoStep(const Ref& ped, const Ref& veh)
{
	uint64_t now = sceKernelGetProcessTime() / 1000;
	if (!s_readySince) s_readySince = now;
	if (now - s_readySince < 20000) return;
	if (!s_watchTried) { s_watchTried = true; NativeWatch::Start(); s_lastSave = now; }
	if (NativeWatch::Running() && now - s_lastSave > 120000) { s_lastSave = now; NativeWatch::Dump(); }
	Gta6::Status st = Gta6::GetStatus();

	{
		static const char* s_sit = nullptr; static const char* s_cand = nullptr; static uint64_t s_candSince = 0;
		float mph = Gta6::SpeedMph();
		const char* sit = st.wanted > 0 ? "wanted" : !veh.Valid() ? "on_foot" : mph > 35.0f ? "driving" : "in_car";
		if (sit != s_cand) { s_cand = sit; s_candSince = now; }
		if (NativeWatch::Running() && s_cand != s_sit && now - s_candSince > 3000) {
			if (s_sit) NativeWatch::DumpWindow(s_sit); else NativeWatch::DumpWindow("start");
			s_sit = s_cand;
		}
	}
	if (s_pos >= 0) return;
	int hp = 0, maxHp = 0;
	{ Call c(0x158C3F087DC97878ull); c.Arg(ped); if (c.Run()) hp = c.Get<int>(); }
	{ Call c(0x17CDB10CB8FF5BE9ull); c.Arg(ped); if (c.Run()) maxHp = c.Get<int>(); }
	struct { uint32_t bit; bool on; const char* label; } states[] = {
		{ 1u << 0, !veh.Valid(), "auto: on foot" },
		{ 1u << 1, veh.Valid() && Gta6::SpeedMph() < 3.0f, "auto: in car" },
		{ 1u << 2, veh.Valid() && Gta6::SpeedMph() > 35.0f, "auto: driving" },
		{ 1u << 3, maxHp > 0 && hp > 0 && hp < maxHp * 7 / 10, "auto: hurt" },
		{ 1u << 4, st.wanted > 0, "auto: wanted" },
		{ 1u << 5, st.hour >= 22 || st.hour < 5, "auto: night" },
		{ 1u << 6, st.hour >= 10 && st.hour < 16, "auto: day" },
	};
	for (auto& x : states)
		if (x.on && !(s_autoDone & x.bit)) { s_autoDone |= x.bit; Snapshot(x.label); return; }
}

void Tick()
{
	if (s_findReq.exchange(false)) FindCallers();
	if (s_req.exchange(false) && s_pos < 0) {
		if (!LoadList()) { snprintf(s_status, sizeof(s_status), "probe.txt missing - redeploy the menu files"); return; }
		LoadBad();
		s_fd = sceKernelOpen("/data/GTA6Menu/probe.tsv", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_APPEND, 0777);
		s_atFd = sceKernelOpen("/data/GTA6Menu/probe_at.txt", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
		if (s_fd < 0 || s_atFd < 0) { Finish("cannot write the files"); return; }
		s_pos = 0; s_done = 0; s_skipped = 0;
		Log("[probe] snapshot '%s': %d natives, %d known bad", s_label, s_count, s_badN);
	}
	if (!Gta6::Ready()) return;
	if (s_pos < 0 && !s_auto.load()) return;
	Ref ped, veh;
	{ Call c(0x6471F11FF69D8A77ull); if (c.Run()) ped = c.Get<Ref>(); }
	if (!ped.Valid()) return;
	{ Call c(0xE5D157829F6B52FEull); c.Arg(ped).Arg(0); if (c.Run()) veh = c.Get<Ref>(); }
	if (s_auto.load()) AutoStep(ped, veh);
	if (s_pos < 0) return;
	for (int n = 0; n < 12 && s_pos < s_count; n++, s_pos++) {
		const Entry& e = s_list[s_pos];
		if (IsBad(e.hash)) { s_skipped++; continue; }
		char at[24]; snprintf(at, sizeof(at), "%016llx", (unsigned long long)e.hash);
		MarkAt(at);
		bool usesEnt = strchr(e.args, 'e') != nullptr;
		for (int pass = 0; pass < (usesEnt && veh.Valid() ? 2 : 1); pass++) {
			const Ref& me = pass ? veh : ped;
			const Ref& other = pass ? ped : (veh.Valid() ? veh : ped);
			Call c(e.hash);
			int ents = 0;
			for (const char* q = e.args; *q && *q != '-'; q++) {
				if (*q == 'e') c.Arg(ents++ ? other : me);
				else if (*q == 'f') c.Arg(0.0f);
				else c.Arg(0);
			}
			if (c.Run()) Record(usesEnt ? (pass ? "veh" : "ped") : "none", e, c);
		}
		s_done++;
	}
	snprintf(s_status, sizeof(s_status), "'%s': %d of %d", s_label, s_pos, s_count);
	if (s_pos >= s_count) Finish("done");
}
}

void Init(uint64_t base) { s_gameBase = base; ScriptHook::AddTick(Tick); }
void SetAuto(bool on) { s_auto.store(on); }
void FindNativeCallers() { s_findReq.store(true); }
void Snapshot(const char* label)
{
	if (s_pos >= 0) return;
	snprintf(s_label, sizeof(s_label), "%s", label && *label ? label : "snapshot");
	s_req.store(true);
	snprintf(s_status, sizeof(s_status), "'%s': starting...", s_label);
}
const char* Status() { return s_status; }
int Progress() { return s_pos < 0 || !s_count ? -1 : s_pos * 100 / s_count; }
}
