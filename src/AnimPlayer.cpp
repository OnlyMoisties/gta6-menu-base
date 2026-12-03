#include "AnimPlayer.h"
#include "Movies.h"
#include "NativeInvoker.h"
#include "ScriptHook.h"
#include "Lab4.h"
#include "Lab5.h"
#include "Log.h"
#include <kernel.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <atomic>

namespace AnimPlayer {
namespace {
	using NativeInvoker::Call;
	using NativeInvoker::Ref;

	const uint64_t kPlayerPedId   = 0x6471F11FF69D8A77ull;
	const uint64_t kDictExists    = 0xF280EAF2AC80BB34ull;
	const uint64_t kRequestDict   = 0xCDE06B4B579D5D52ull;
	const uint64_t kDictLoaded    = 0xFF64BF35D8009017ull;
	const uint64_t kRemoveDict    = 0xAC5CC2B9B89CEBAFull;
	const uint64_t kBlockEvents   = 0x9268240B607556B2ull;
	const uint64_t kKeepTask      = 0xF043FD1068E2C789ull;
	const uint64_t kPlayAnim      = 0xB818030E885E113Aull;
	const uint64_t kIsPlaying     = 0x593B6EB7211B62A3ull;
	const uint64_t kClearTasks    = 0xE9500D321E10C3EDull;

	struct Entry { uint16_t cat; const char* dict; const char* clip; };
	char* s_text = nullptr;
	Entry* s_list = nullptr;
	int s_count = 0;
	const char* s_catName[32];
	int s_catFirst[32], s_catCount[32], s_catN = 0;
	bool s_loadTried = false;

	std::atomic<int> s_request{-1};
	std::atomic<bool> s_stopRequest{false};
	std::atomic<bool> s_loop{true};

	enum class State { Idle, Loading, Playing };
	State s_state = State::Idle;
	uint32_t s_dict = 0, s_clip = 0;
	int s_waitTicks = 0, s_verifyIn = 0;
	char s_status[96] = "pick an animation";
	alignas(16) uint8_t s_params[0xA0];

	void Status(const char* fmt, ...)
	{
		va_list ap; va_start(ap, fmt);
		vsnprintf(s_status, sizeof(s_status), fmt, ap);
		va_end(ap);
		Log("Anim: %s", s_status);
	}

	uint32_t Joaat(const char* s)
	{
		uint32_t h = 0;
		for (; *s; s++) { uint8_t c = (uint8_t)*s; if (c >= 'A' && c <= 'Z') c += 32; h += c; h += h << 10; h ^= h >> 6; }
		h += h << 3; h ^= h >> 11; h += h << 15;
		return h;
	}

	Ref PlayerPed() { Call c(kPlayerPedId); return c.Run() ? c.Get<Ref>() : Ref{}; }

	std::atomic<int> s_targets{1};
	int Targets(Ref* out, int cap)
	{
		int n = 0, m = s_targets.load();
		if (m & 1) { Ref me = PlayerPed(); if (me.Valid()) out[n++] = me; }
		if (m & 2) for (int i = 0; i < Lab5::GuardCount() && n < cap; i++) { uint64_t lo, hi; if (Lab5::GuardRef(i, &lo, &hi)) out[n++] = Ref{ lo, hi }; }
		if (m & 4) for (int i = 0; i < Lab4::SpCount() && n < cap; i++) { uint64_t lo, hi; bool ped; if (Lab4::SpEntity(i, &lo, &hi, &ped) && ped) out[n++] = Ref{ lo, hi }; }
		return n;
	}
	bool Native2(uint64_t hash, uint32_t dict) { Call c(hash); c.Arg((uint64_t)dict).Arg(0); return c.Run() && (c.Get<uint64_t>() & 1); }

	void PlayNow()
	{
		Ref tg[40];
		int nt = Targets(tg, 40);
		if (!nt) { Status("no target ped"); s_state = State::Idle; return; }
		for (int t = 0; t < nt; t++) {
			Call b(kBlockEvents); b.Arg(tg[t]).Arg(1).Run();
			Call k(kKeepTask); k.Arg(tg[t]).Arg(1).Run();
		}
		memset(s_params, 0, sizeof(s_params));
		float one = 1.0f, blend = 8.0f;
		int32_t duration = -1;
		uint64_t loop = s_loop.load() ? 1 : 0;

		memcpy(s_params + 0x08, &s_dict, 4);
		memcpy(s_params + 0x0C, &s_clip, 4);
		memcpy(s_params + 0x14, &one, 4);
		memcpy(s_params + 0x18, &one, 4);
		memcpy(s_params + 0x20, &blend, 4);
		memcpy(s_params + 0x24, &blend, 4);
		memcpy(s_params + 0x28, &duration, 4);
		memcpy(s_params + 0x38, &loop, 8);
		memcpy(s_params + 0x50, &blend, 4);
		bool sent = false;
		for (int t = 0; t < nt; t++) { Call p(kPlayAnim); p.Arg(tg[t]).Arg((uint64_t)(uintptr_t)s_params); sent = p.Run() || sent; }
		if (nt > 1) Log("Anim: played on %d peds", nt);
		Status("playing %08x/%08x (%s)%s", s_dict, s_clip, s_loop.load() ? "loop" : "once", sent ? "" : " - native missing");
		s_state = State::Playing;
		s_verifyIn = 20;
	}

	void StopNow()
	{
		Ref tg[40];
		int nt = Targets(tg, 40);
		for (int t = 0; t < nt; t++) {
			{ Call c(kClearTasks); c.Arg(tg[t]).Arg(0).Arg(1).Run(); }
			{ Call c(kBlockEvents); c.Arg(tg[t]).Arg(0).Run(); }
			{ Call c(kKeepTask); c.Arg(tg[t]).Arg(0).Run(); }
		}
		if (s_dict) { Call c(kRemoveDict); c.Arg((uint64_t)s_dict).Arg(0).Run(); }
		s_state = State::Idle;
		Status("stopped");
	}

	void Tick()
	{
		int r = s_request.exchange(-1);
		if (r >= 0 && r < s_count) {
			s_dict = Joaat(s_list[r].dict);
			s_clip = Joaat(s_list[r].clip);
			if (!Native2(kDictExists, s_dict)) { Status("not in this game: %s", s_list[r].clip); s_state = State::Idle; }
			else {
				Call c(kRequestDict); c.Arg((uint64_t)s_dict).Arg(0).Run();
				s_state = State::Loading;
				s_waitTicks = 0;
				Status("loading %s", s_list[r].clip);
			}
		}
		if (s_stopRequest.exchange(false)) StopNow();
		if (s_state == State::Loading) {
			if (Native2(kDictLoaded, s_dict)) PlayNow();
			else if (++s_waitTicks > 300) { Status("dictionary did not load in time"); s_state = State::Idle; }
		}
		if (s_state == State::Playing && s_verifyIn > 0 && --s_verifyIn == 0) {
			Ref me = PlayerPed();
			Call c(kIsPlaying);
			c.Arg(me).Arg((uint64_t)s_dict).Arg((uint64_t)s_clip).Arg(1);
			bool on = c.Run() && (c.Get<uint64_t>() & 1);
			Status("%s %08x/%08x", on ? "playing" : "did not start:", s_dict, s_clip);
		}
	}
}

volatile uint64_t g_animKey = 0;
void Init() { g_animKey = 0x7BC893F00415DA4Aull ^ (uint64_t)&g_animKey; ScriptHook::AddTick(Tick); }
int TargetMask() { return s_targets.load(); }
void SetTargetMask(int m) { s_targets.store(m); }

bool LoadList()
{
	if (s_list) return true;
	if (s_loadTried) return false;
	s_loadTried = true;

	const char* path = "/data/GTA6Menu/anims.txt";
	bool enc = false;
	SceKernelStat st;
	if (sceKernelStat(path, &st) < 0 || st.st_size <= 16) {
		enc = false;
		path = "/data/GTA6Menu/anims.txt";
		if (sceKernelStat(path, &st) < 0 || st.st_size <= 0) { Status("animation list missing - reinstall the menu files"); return false; }
	}
	int fd = sceKernelOpen(path, SCE_KERNEL_O_RDONLY, 0);
	if (fd < 0) { Status("can't open the animation list"); return false; }
	s_text = (char*)malloc((size_t)st.st_size + 1);
	int64_t got = s_text ? sceKernelRead(fd, s_text, (size_t)st.st_size) : -1;
	sceKernelClose(fd);
	if (got <= 0) { free(s_text); s_text = nullptr; Status("read failed"); return false; }
	if (enc) {
		uint64_t nonce = 0;
		if (got <= 16 || memcmp(s_text, "XMV1", 4)) { free(s_text); s_text = nullptr; Status("animation list damaged"); return false; }
		memcpy(&nonce, s_text + 8, 8);
		memmove(s_text, s_text + 16, (size_t)(got - 16));
		got -= 16;
		Movies::DecryptData((uint8_t*)s_text, got, nonce);
	}
	s_text[got] = 0;
	int lines = 0;
	for (int64_t i = 0; i < got; i++) if (s_text[i] == '\n') lines++;
	s_list = (Entry*)calloc((size_t)lines + 1, sizeof(Entry));
	if (!s_list) { free(s_text); s_text = nullptr; Status("out of memory"); return false; }
	char* p = s_text;
	while (*p && s_count <= lines) {
		char* cat = p; char* t1 = strchr(p, '\t'); if (!t1) break; *t1 = 0;
		char* dict = t1 + 1; char* t2 = strchr(dict, '\t'); if (!t2) break; *t2 = 0;
		char* clip = t2 + 1; char* nl = strchr(clip, '\n'); if (nl) *nl = 0;
		char* cr = strchr(clip, '\r'); if (cr) *cr = 0;
		if (!s_catN || strcmp(s_catName[s_catN - 1], cat)) {
			if (s_catN >= 32) break;
			s_catName[s_catN] = cat; s_catFirst[s_catN] = s_count; s_catCount[s_catN] = 0; s_catN++;
		}
		s_list[s_count++] = { (uint16_t)(s_catN - 1), dict, clip };
		s_catCount[s_catN - 1]++;
		if (!nl) break;
		p = nl + 1;
	}
	Status("%d animations in %d groups", s_count, s_catN);
	return s_count > 0;
}

int CategoryCount() { return s_catN; }
const char* CategoryName(int c) { return c >= 0 && c < s_catN ? s_catName[c] : ""; }
int EntryCount(int c) { return c >= 0 && c < s_catN ? s_catCount[c] : 0; }
void EntryLabel(int c, int i, char* out, int len)
{
	if (c < 0 || c >= s_catN || i < 0 || i >= s_catCount[c]) { if (len) out[0] = 0; return; }
	const Entry& e = s_list[s_catFirst[c] + i];

	const char* tail = e.dict;
	int ats = 0;
	for (const char* q = e.dict + strlen(e.dict); q > e.dict; q--) if (q[-1] == '@' && ++ats == 2) { tail = q; break; }
	snprintf(out, len, "%s  %s", e.clip, tail);
}
void Play(int c, int i) { if (c >= 0 && c < s_catN && i >= 0 && i < s_catCount[c]) s_request.store(s_catFirst[c] + i); }
void Stop() { s_stopRequest.store(true); }
bool* Loop() { static bool b = true; s_loop.store(b); return &b; }
void SyncLoop(bool on) { s_loop.store(on); }
const char* StatusText() { return s_status; }
}
