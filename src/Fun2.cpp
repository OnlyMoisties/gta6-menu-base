#include "Fun2.h"
#include "Gta6.h"
#include "HudDraw.h"
#include "Input.h"
#include "Log.h"
#include "NativeInvoker.h"
#include "ScriptHook.h"
#include <kernel.h>
#include <pad.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <atomic>

namespace Fun2 {
namespace {
	using NativeInvoker::Call;
	using NativeInvoker::Ref;
	using NativeInvoker::Vec3;

	uint64_t s_base = 0;
	bool s_on[T_Count] = {}, s_was[T_Count] = {};
	std::atomic<uint32_t> s_actions{0};
	char s_status[96] = "ready";
	uint64_t s_lastMs = 0;
	uint32_t s_rng = 0x2D6F4E21u;
	float s_seaLevel = -20.0f;
	int s_jumpHeight = 16;

	uint64_t NowMs() { return sceKernelGetProcessTime() / 1000; }
	float Rand01() { s_rng ^= s_rng << 13; s_rng ^= s_rng >> 17; s_rng ^= s_rng << 5; return (s_rng & 0xFFFFFF) / 16777216.0f; }
	float RandIn(float a, float b) { return a + (b - a) * Rand01(); }
	float Sqrt(float v) { return __builtin_sqrtf(v > 0 ? v : 0); }
	void Result(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
	void Result(const char* fmt, ...)
	{
		va_list ap; va_start(ap, fmt);
		vsnprintf(s_status, sizeof(s_status), fmt, ap);
		va_end(ap);
		Log("[fun2] %s", s_status);
	}
	bool Edge(int t) { bool c = s_on[t] != s_was[t]; s_was[t] = s_on[t]; return c; }
	void Stop(int t) { s_on[t] = false; s_was[t] = false; }
	uint32_t Joaat(const char* s)
	{
		uint32_t h = 0;
		for (; *s; s++) { uint8_t c = (uint8_t)*s; if (c >= 'A' && c <= 'Z') c += 32; h += c; h += h << 10; h ^= h >> 6; }
		h += h << 3; h ^= h >> 11; h += h << 15;
		return h;
	}
	bool MemOk(uint64_t p, uint64_t len)
	{
		if (!p) return false;
		SceKernelVirtualQueryInfo info;
		if (sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) < 0 || !info.isCommitted) return false;
		if ((uint64_t)info.start > p || (uint64_t)info.end < p + len) return false;
		return (info.protection & SCE_KERNEL_PROT_CPU_READ) != 0;
	}

	Ref RefOf(uint8_t* e) { Ref r = { 0, 0 }; if (e) Gta6::FunRef(e, &r.lo, &r.hi); return r; }
	Ref s_me = { 0, 0 };

	void Boom(float x, float y, float z, int type, float damage, float shake)
	{
		if (!s_me.Valid()) return;
		Call c(0x9B2B2FE927B56E85ull);
		c.Arg(s_me).Arg(Vec3{ x, y, z, 0 }).Arg(type).Arg(damage).Arg(true).Arg(false).Arg(shake).Run();
	}
	void TimeScale(float s) { Call c(0xAF7AB7A9697D509Full); c.Arg(s).Run(); }
	void Lights(const Ref& car, int state) { if (!car.Valid()) return; Call c(0x6AD351829D60F5F1ull); c.Arg(car).Arg(state).Run(); }
	void AngVel(uint8_t* e, float x, float y, float z)
	{
		Ref r = RefOf(e); if (!r.Valid()) return;
		Call c(0x6C024422F1CAC1EAull); c.Arg(r).Arg(Vec3{ x, y, z, 0 }).Run();
	}
	float HeightAboveGround(const Ref& e)
	{
		if (!e.Valid()) return 0;
		Call c(0x5F709C16F2C4A451ull); c.Arg(e).Arg(0);
		return c.Run() ? c.Get<float>() : 0;
	}
	bool PedFlag(uint64_t hash, const Ref& p) { Call c(hash); c.Arg(p); return c.Run() && (c.Get<int>() & 1); }
	void ClearTasks(const Ref& p) { if (!p.Valid()) return; Call c(0xE9500D321E10C3EDull); c.Arg(p).Arg(0).Arg(1).Run(); }
	void BlockEvents(const Ref& p, bool on) { Call c(0x9268240B607556B2ull); c.Arg(p).Arg(on ? 1 : 0).Run(); }
	void KeepTask(const Ref& p, bool on) { Call c(0xF043FD1068E2C789ull); c.Arg(p).Arg(on ? 1 : 0).Run(); }
	void Invincible(const Ref& e, bool on) { Call c(0x3BD903475A3C78C9ull); c.Arg(e).Arg(on).Run(); }
	void CombatPed(const Ref& p, const Ref& target)
	{
		Call c(0xF8453B7B0E991B7Bull); c.Arg(p).Arg(target).Arg(0).Arg(0).Arg(0).Arg(0).Run();
	}

	Ref PedVehicle(const Ref& p)
	{
		Ref r = { 0, 0 };
		if (!p.Valid()) return r;
		Call c(0x1BAF6545A8D34CFDull); c.Arg(p);
		if (c.Run()) r = c.Get<Ref>();
		return r;
	}
	bool SameRef(const Ref& a, const Ref& b) { return a.lo == b.lo && a.hi == b.hi; }
	uint32_t RelOf(const Ref& p) { Call c(0x9D26A0FB82422FB7ull); c.Arg(p); return c.Run() ? c.Get<uint32_t>() : 0; }
	void SetRel(const Ref& p, uint32_t h) { Call c(0x7D62226D37F58B53ull); c.Arg(p).Arg((uint64_t)h).Run(); }
	Ref PlayerGroup()
	{
		Ref r = { 0, 0 };
		Call c(0x4B18598A0E9D1ECCull); c.Arg(s_me);
		if (c.Run()) r = c.Get<Ref>();
		return r;
	}
	void JoinGroup(const Ref& p, const Ref& grp) { Call c(0x9A24CE4A60CB7F01ull); c.Arg(p).Arg(grp).Run(); }
	bool InGroup(const Ref& p, const Ref& grp) { Call c(0xF3E3D5CA78749769ull); c.Arg(p).Arg(grp); return c.Run() && (c.Get<int>() & 1); }
	void LeaveGroup(const Ref& p) { Call c(0x04EB943D128BFF80ull); c.Arg(p).Run(); }
	void GiveGun(const Ref& p, uint32_t w)
	{

		Call g(0x770BD74372134FD0ull); g.Arg(p).Arg((uint64_t)w).Arg(0).Arg(0);
		if (!g.Run() || !(g.Get<int>() & 1)) return;
		Call e(0xAB6883F352096D4Dull); e.Arg(p).Arg((uint64_t)w).Arg(1).Arg(0).Arg(0).Arg(0).Arg(0).Run();
	}
	void FollowMe(const Ref& p, float ox, float oy, float speed)
	{
		Call c(0xCA847381CFB51BD1ull);
		c.Arg(p).Arg(s_me).Arg(Vec3{ ox, oy, 0, 0 }).Arg(speed).Arg(-1).Arg(1.5f).Arg(0).Arg(0).Arg(1).Arg(0).Arg(0).Run();
	}
	void EnterCar(const Ref& p, const Ref& car, int seat)
	{
		Call c(0xB92F63573DF1AF55ull); c.Arg(p).Arg(car).Arg(-1).Arg(seat).Arg(2.0f).Arg(1).Run();
	}
	void IntoCar(const Ref& p, const Ref& car, int seat) { Call c(0xEE3A097B6582F6EBull); c.Arg(p).Arg(car).Arg(seat).Run(); }
	void LeaveCar(const Ref& p) { Call c(0xC090DDB8AFB2AB20ull); c.Arg(p).Arg(0).Arg(0).Run(); }
	int SeatCount(const Ref& car) { Call c(0xEA19D1F9563AA0E3ull); c.Arg(car); return c.Run() ? c.Get<int>() : 0; }
	bool Shooting(const Ref& p) { Call c(0x32F80E5ECB9E97D7ull); c.Arg(p); return c.Run() && (c.Get<int>() & 1); }
	bool Meleeing(const Ref& p) { Call c(0xED6802C6E75C1611ull); c.Arg(p); return c.Run() && (c.Get<int>() & 1); }
	bool Dead(const Ref& p) { Call c(0x7B4746AD264EF619ull); c.Arg(p); return c.Run() && c.Get<int>() >= 5; }
	alignas(16) Ref s_aimOut;
	Ref AimTarget()
	{
		Ref r = { 0, 0 };
		s_aimOut = r;
		Call c(0xF47CF152597E83EEull); c.Arg(0).Arg((uint64_t)(uintptr_t)&s_aimOut);
		if (c.Run() && (c.Get<int>() & 1)) r = s_aimOut;
		return r;
	}
	void DrunkWalk(const Ref& p, bool on) { Call c(0xA4FB052CBF9330AAull); c.Arg(p).Arg(on ? 1 : 0).Arg(1.0f).Run(); }
	void Flee(const Ref& p) { Call c(0xD0E214F52A3E6759ull); c.Arg(p).Run(); }
	void GoToEntity(const Ref& p, const Ref& target)
	{
		Call c(0x14F2E77D95F8EDBAull); c.Arg(p).Arg(target).Arg(-1).Arg(4.0f).Arg(3.0f).Run();
	}
	void SetWeather(uint32_t hash)
	{
		Call c(0x01F6A4A5A6E8B0E5ull); c.Arg((uint64_t)hash).Arg(1).Arg(0).Arg(0).Arg(0).Arg(0).Arg(0).Run();
	}
	uint32_t NextWeather() { Call c(0x09D5557CAEFDE2C9ull); return c.Run() ? c.Get<uint32_t>() : 0; }
	void SetClock(int h, int m) { Call c(0x04D21127C5AD3A60ull); c.Arg(h).Arg(m).Arg(0).Arg(0).Run(); }
	void SetDate(int day, int month0)
	{
		Call y(0x73B5B7451EC9235Dull); int year = y.Run() ? y.Get<int>() : 2026;
		if (year < 1900 || year > 2200) year = 2026;
		Call c(0xA9D6BE1DFD52CF6Dull); c.Arg(day).Arg(month0).Arg(year).Run();
	}
	void SetSeaOffset(float v) { Call c(0x0E6AB09603F21411ull); c.Arg(v); c.Run(); }

	bool GroundZ(float x, float y, float fromZ, float* z)
	{
		static float out[4];
		out[0] = -12345.0f;
		Call c(0xE1CEBD1DD4CBAE05ull); c.Arg(Vec3{ x, y, fromZ, 0 }).Arg(1).Arg((uint64_t)&out[0]);
		if (!c.Run()) return false;
		float g = out[0];
		if (g == -12345.0f || g != g || g == 0.0f || g >= fromZ || g < -200.0f) return false;
		*z = g; return true;
	}
	bool WaterZ(float x, float y, float z, float* wz)
	{
		static float out[4];
		out[0] = -12345.0f;
		Call c(0xD77EC09603574DC0ull); c.Arg(Vec3{ x, y, z + 5.0f, 0 }).Arg((uint64_t)&out[0]);
		bool ok = c.Run();
		int ret = ok ? c.Get<int>() : 0;
		float h = out[0];
		if (!ok || !(ret & 0xFF) || h == -12345.0f || h != h || h < -200.0f || h > 1000.0f) return false;
		*wz = h; return true;
	}

	struct alignas(16) ProbeOut { int32_t hit; int32_t pad[3]; Vec3 pos; Vec3 normal; Ref ent; };
	ProbeOut s_probe;
	int StartProbe(const Vec3& a, const Vec3& b, int flags, const Ref& ignore)
	{
		Call c(0x5CE1AA79C886F927ull); c.Arg(a).Arg(b).Arg(flags).Arg(ignore).Arg(0);
		return c.Run() ? c.Get<int>() : 0;
	}
	int ProbeResult(int h)
	{
		memset(&s_probe, 0, sizeof(s_probe));
		Call c(0xAEF704E212175383ull);
		c.Arg(h).Arg((uint64_t)&s_probe.hit).Arg((uint64_t)&s_probe.pos).Arg((uint64_t)&s_probe.normal).Arg((uint64_t)&s_probe.ent).Arg(0);
		return c.Run() ? c.Get<int>() : 0;
	}

	bool Camera(float* fx, float* fy, float* fz, float* px, float* py, float* pz)
	{
		uint64_t m = s_base + 0xD826970;
		if (!MemOk(m, 64)) return false;
		const volatile float* f = (const volatile float*)m;
		float x = f[4], y = f[5], z = f[6], l = Sqrt(x * x + y * y + z * z);
		if (l < 0.5f || l > 1.5f || l != l) return false;
		*fx = x / l; *fy = y / l; *fz = z / l; *px = f[12]; *py = f[13]; *pz = f[14];
		return true;
	}
	bool PlayerDead()
	{
		if (!s_me.Valid()) return false;
		Call st(0x7B4746AD264EF619ull); st.Arg(s_me);
		return st.Run() && st.Get<int>() >= 5;
	}

	uint8_t* s_ped = nullptr;
	uint8_t* s_car = nullptr;
	Ref s_carRef = { 0, 0 };
	float s_px, s_py, s_pz, s_fx, s_fy, s_fz, s_vx, s_vy, s_vz;
	float s_lastX, s_lastY, s_lastZ; uint64_t s_lastPosMs = 0; uint8_t* s_lastEnt = nullptr;
	uint8_t* s_cars[32]; int s_nCars = 0;
	uint8_t* s_peds[32]; int s_nPeds = 0;
	uint32_t s_held = 0, s_prevHeld = 0;
	bool Pressed(uint32_t b) { return (s_held & b) && !(s_prevHeld & b); }
	bool Held(uint32_t b) { return (s_held & b) == b; }
	float Dist(uint8_t* e, float* ex, float* ey, float* ez)
	{
		Gta6::FunPos(e, ex, ey, ez);
		float dx = *ex - s_px, dy = *ey - s_py, dz = *ez - s_pz;
		return Sqrt(dx * dx + dy * dy + dz * dz);
	}
	void PushFrom(uint8_t* e, float ox, float oy, float oz, float strength, float up)
	{
		float ex, ey, ez; Gta6::FunPos(e, &ex, &ey, &ez);
		float dx = ex - ox, dy = ey - oy, dz = ez - oz, d = Sqrt(dx * dx + dy * dy + dz * dz);
		if (d < 0.5f) { dx = 0; dy = 1; d = 1; }
		Gta6::FunSetVel(e, dx / d * strength, dy / d * strength, dz / d * strength * 0.3f + up);
	}
	int RandomCarModel() { int n = Gta6::FunCarModelCount(); return n > 3 ? 2 + (int)(Rand01() * (n - 3)) : 0; }

	const char* DirWord(float tx, float ty)
	{
		float dx = tx - s_px, dy = ty - s_py, d = Sqrt(dx * dx + dy * dy) + 1e-3f;
		float dot = (dx * s_fx + dy * s_fy) / d, cross = (s_fx * dy - s_fy * dx) / d;
		if (dot > 0.7f) return "ahead";
		if (dot < -0.6f) return "behind";
		return cross > 0 ? "to the left" : "to the right";
	}

	struct Best { const char* name; float value; bool higher; };
	Best s_best[] = { { "collect_cars", 0, true }, { "survival_waves", 0, true }, { "king_of_hill_s", 0, true },
	                  { "time_attack", 0, true }, { "long_jump_m", 0, true }, { "top_speed_mph", 0, true } };
	enum { B_Collect, B_Survival, B_King, B_TimeAttack, B_LongJump, B_TopSpeed, B_Count };
	bool s_bestLoaded = false;
	void LoadBests()
	{
		s_bestLoaded = true;
		int fd = sceKernelOpen("/data/GTA6Menu/minigames2.txt", SCE_KERNEL_O_RDONLY, 0);
		if (fd < 0) return;
		char buf[512] = {};
		sceKernelRead(fd, buf, sizeof(buf) - 1);
		sceKernelClose(fd);
		for (int i = 0; i < B_Count; i++) { const char* p = strstr(buf, s_best[i].name); if (p) s_best[i].value = (float)atof(p + strlen(s_best[i].name)); }
	}
	void SaveBests()
	{
		int fd = sceKernelOpen("/data/GTA6Menu/minigames2.txt", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
		if (fd < 0) return;
		char line[64];
		for (int i = 0; i < B_Count; i++) { int n = snprintf(line, sizeof(line), "%s %.2f\n", s_best[i].name, s_best[i].value); sceKernelWrite(fd, line, n); }
		sceKernelClose(fd);
	}
	bool Record(int i, float v)
	{
		if (!s_bestLoaded) LoadBests();
		Best& b = s_best[i];
		bool better = b.value == 0 || (b.higher ? v > b.value : v < b.value);
		if (better && v > 0) { b.value = v; SaveBests(); return true; }
		return false;
	}
	float BestOf(int i) { if (!s_bestLoaded) LoadBests(); return s_best[i].value; }

	struct Tracked { uint32_t h; Ref r; int mate; uint32_t rel; };
	struct PedSet { Tracked e[24]; int n; };
	PedSet s_riot = {}, s_panic = {}, s_zomb = {}, s_guard = {}, s_dance = {}, s_waveSet = {};
	bool Has(const PedSet& s, uint32_t h) { for (int i = 0; i < s.n; i++) if (s.e[i].h == h) return true; return false; }
	bool Add(PedSet& s, uint8_t* p) { if (s.n >= 24) return false; s.e[s.n++] = { Gta6::FunHandle(p), RefOf(p), -1, 0 }; return true; }

	uint32_t* s_wxHashes = nullptr; uint32_t s_wxN = 0;
	bool ReadWeatherTypes()
	{
		uint32_t n = *(volatile uint32_t*)(s_base + 0xD796A00);
		uint64_t arr = *(volatile uint64_t*)(s_base + 0xD796A38);
		if (n == 0 || n > 0x100 || !MemOk(arr, 0x38ull * n)) return false;
		if (!s_wxHashes) s_wxHashes = (uint32_t*)calloc(0x100, 4);
		if (!s_wxHashes) return false;
		for (uint32_t i = 0; i < n; i++) s_wxHashes[i] = *(const uint32_t*)(arr + 0x38ull * i);
		s_wxN = n;
		return true;
	}
	bool WeatherExists(uint32_t h) { for (uint32_t i = 0; i < s_wxN; i++) if (s_wxHashes[i] == h) return true; return false; }
	const char* const kSnowNames[] = { "snow", "snowlight", "snow_light", "light_snow", "snowy", "blizzard", "xmas", "christmas",
		"heavy_snow", "snowstorm", "snow_storm", "winter", "frost", "freezing", "sleet" };
	uint32_t FindSnow(const char** name)
	{
		if (!ReadWeatherTypes()) return 0;
		for (const char* n : kSnowNames) { uint32_t h = Joaat(n); if (WeatherExists(h)) { *name = n; return h; } }
		return 0;
	}
	void LogWeatherTypes()
	{
		if (!ReadWeatherTypes()) { Result("weather types not readable yet"); return; }
		static const char* const kKnown[] = { "sunny", "clear", "clouds", "overcast", "overcast_dark", "misty", "fog", "foggy", "drizzle",
			"shower", "rain", "thunder", "thunderstorm", "hurricane", "sandstorm", "hail", "smog", "extrasunny", "neutral" };
		int named = 0;
		for (uint32_t i = 0; i < s_wxN; i++) {
			const char* nm = nullptr;
			for (const char* k : kKnown) if (Joaat(k) == s_wxHashes[i]) nm = k;
			for (const char* k : kSnowNames) if (Joaat(k) == s_wxHashes[i]) nm = k;
			if (nm) named++;
			Log("[fun2] weather type %3u: %08X %s", i, s_wxHashes[i], nm ? nm : "");
		}
		const char* sn = nullptr;
		uint32_t snow = FindSnow(&sn);
		Result("%u weather types logged (%d named), snow: %s", s_wxN, named, snow ? sn : "none");
	}
	uint32_t s_wxSaved = 0; bool s_wxSavedOk = false;
	void SaveWeatherOnce() { if (!s_wxSavedOk) { s_wxSaved = NextWeather(); s_wxSavedOk = s_wxSaved != 0; } }
	void RestoreWeather() { if (s_wxSavedOk) { SetWeather(s_wxSaved); Log("[fun2] weather back to %08X", s_wxSaved); } s_wxSavedOk = false; }
	const uint32_t kHail = 0x75A9E268u;
	const uint32_t kRoulette[] = { 0x614A1F91, 0x30FDAF5C, 0xBB898D2D, 0x5974E8E5, 0xD61BDE01, 0x995C7F44, 0x54A69840,
		0xB677829F, 0x7C1C4A13, 0x320D0951, 0xB17F6111, kHail };
	const char* const kRouletteName[] = { "Sunny", "Clouds", "Overcast", "Misty", "Fog", "Drizzle", "Rain", "Thunder",
		"Thunderstorm", "Hurricane", "Sandstorm", "Hail" };
	uint64_t s_rouletteMs = 0; int s_rouletteK = -1;
	int s_mpmSaved = 0; bool s_mpmOk = false;
	bool s_slowActive = false; uint64_t s_slowUntil = 0, s_slowNext = 0;

	float s_seaOrig = 0; bool s_seaSaved = false; float s_seaApplied = 12345.0f;
	int s_tsuStage = 0; uint64_t s_tsuStart = 0;
	void SeaSet(float off)
	{
		float* cur = (float*)(s_base + 0xDC8B864);
		if (!s_seaSaved) { s_seaOrig = *cur; if (s_seaOrig != s_seaOrig) s_seaOrig = 0; s_seaSaved = true; Log("[fun2] sea level: game offset %.2f saved", s_seaOrig); }
		if (off == s_seaApplied) return;
		s_seaApplied = off;
		SetSeaOffset(s_seaOrig + off);
	}
	void SeaRestore()
	{
		if (s_seaSaved) { SetSeaOffset(s_seaOrig); Log("[fun2] sea level: back to %.2f", s_seaOrig); }
		s_seaSaved = false; s_seaApplied = 12345.0f;
	}
	void StepWorld(uint64_t now)
	{

		Stop(T_Snow);

		if (Edge(T_WeatherRoulette)) {
			if (s_on[T_WeatherRoulette]) { SaveWeatherOnce(); s_rouletteMs = 0; }
			else { RestoreWeather(); Result("weather roulette off: weather put back"); }
		}
		if (s_on[T_WeatherRoulette] && (!s_rouletteMs || now - s_rouletteMs > 20000)) {
			s_rouletteMs = now;
			int n = sizeof(kRoulette) / sizeof(kRoulette[0]);
			int k = (int)(Rand01() * (n - 0.01f)); if (k == s_rouletteK) k = (k + 1) % n;
			s_rouletteK = k;
			SetWeather(kRoulette[k]);
			Result("weather roulette: %s", kRouletteName[k]);
		}
		if (s_on[T_WeatherRoulette]) { char line[64]; snprintf(line, sizeof(line), "%s   next in %d s", s_rouletteK >= 0 ? kRouletteName[s_rouletteK] : "", (int)((20000 - (now - s_rouletteMs)) / 1000)); HudDraw::SetGameText("WEATHER ROULETTE", line); }

		if (Edge(T_TimeLapse)) {
			if (s_on[T_TimeLapse]) {
				Call g(0x9AFE13AD1B3472EDull); s_mpmSaved = g.Run() ? g.Get<int>() : 0; s_mpmOk = true;
				Call s(0xB7253097FB1124C7ull); s.Arg(100).Run();
				Result("time-lapse on (was %d ms per game minute)", s_mpmSaved);
			} else if (s_mpmOk) {
				int v = (s_mpmSaved >= 200 && s_mpmSaved <= 600000) ? s_mpmSaved : 5000;
				Call s(0xB7253097FB1124C7ull); s.Arg(v).Run();
				s_mpmOk = false;
				Result("time-lapse off (%d ms per game minute)", v);
			}
		}

		if (Edge(T_SlowMoBooms) && !s_on[T_SlowMoBooms] && s_slowActive) { TimeScale(1.0f); s_slowActive = false; }
		if (s_on[T_SlowMoBooms]) {
			if (s_slowActive && now > s_slowUntil) { TimeScale(1.0f); s_slowActive = false; s_slowNext = now + 2500; }
			if (!s_slowActive && now > s_slowNext) {
				Call c(0x27D3446F29D227B9ull); c.Arg(-1).Arg(Vec3{ s_px, s_py, s_pz, 0 }).Arg(50.0f);
				if (c.Run() && (c.Get<int>() & 1)) { TimeScale(0.3f); s_slowActive = true; s_slowUntil = now + 1500; Result("slow-mo explosion"); }
			}
		}

		bool seaEdge = Edge(T_SeaLevel), tsuEdge = Edge(T_Tsunami), dryEdge = Edge(T_NoWater);
		seaEdge = seaEdge || dryEdge;
		if (tsuEdge && s_on[T_Tsunami]) { s_tsuStage = 1; s_tsuStart = now; Result("tsunami: the sea is rising"); }
		float want = 0; bool any = false;
		if (s_on[T_SeaLevel]) { want = s_seaLevel; any = true; }
		if (s_on[T_Tsunami]) {
			float t = (now - s_tsuStart) / 1000.0f, h;
			if (t < 15) h = t / 15 * 20; else if (t < 25) h = 20; else if (t < 40) h = 20 - (t - 25) / 15 * 20; else { h = 0; Stop(T_Tsunami); Result("tsunami over"); }
			want += h; any = true;
			char line[64]; snprintf(line, sizeof(line), "Sea level +%.1f m", h); HudDraw::SetGameText("TSUNAMI", line);
		}
		if (s_on[T_NoWater]) { want = -1000.0f; any = true; }
		if (dryEdge && s_on[T_NoWater]) Result("no water: sea / rivers / lakes moved 1 km down");
		if (any) {
			static uint64_t s_seaMs = 0;
			if (seaEdge || tsuEdge || now - s_seaMs > 200) { s_seaMs = now; SeaSet(want); }
			if (seaEdge && s_on[T_SeaLevel]) Result("sea level %+.0f m (now %.1f)", s_seaLevel, *(float*)(s_base + 0xDC8B864));
		} else if (s_seaSaved) { SeaRestore(); Result("sea level back to normal"); }
	}
	void Season(int which)
	{
		static const int kDay[] = { 25, 31, 4, 1 }, kMonth[] = { 11, 9, 6, 3 }, kHour[] = { 19, 23, 13, 9 };
		static const char* const kName[] = { "Christmas", "Halloween", "Summer (4th of July)", "Spring" };
		SetDate(kDay[which], kMonth[which]);
		SetClock(kHour[which], 0);
		uint32_t wx = 0; const char* wn = "";
		if (which == 0) {
			const char* sn = nullptr;
			wx = FindSnow(&sn);
			if (wx) wn = sn; else { wx = 0xD61BDE01; wn = "fog (no snow type)"; }
		} else if (which == 1) { wx = 0x7C1C4A13; wn = "thunderstorm"; }
		else if (which == 2) { wx = 0x614A1F91; wn = "sunny"; }
		else { wx = 0x995C7F44; wn = "drizzle"; }
		SetWeather(wx);
		Result("%s: %d/%d %02d:00, %s", kName[which], kDay[which], kMonth[which] + 1, kHour[which], wn);
	}

	uint32_t s_danceDict[2]; uint32_t s_danceClip; int s_danceState = 0, s_danceWait = 0; uint64_t s_crowdMs = 0;
	alignas(16) uint8_t s_animParams[0xA0];
	void PlayDance(const Ref& p, uint32_t dict)
	{
		BlockEvents(p, true); KeepTask(p, true);
		memset(s_animParams, 0, sizeof(s_animParams));
		float one = 1.0f, blend = 8.0f; int32_t dur = -1; uint64_t loop = 1;
		memcpy(s_animParams + 0x08, &dict, 4); memcpy(s_animParams + 0x0C, &s_danceClip, 4);
		memcpy(s_animParams + 0x14, &one, 4); memcpy(s_animParams + 0x18, &one, 4);
		memcpy(s_animParams + 0x20, &blend, 4); memcpy(s_animParams + 0x24, &blend, 4);
		memcpy(s_animParams + 0x28, &dur, 4); memcpy(s_animParams + 0x38, &loop, 8); memcpy(s_animParams + 0x50, &blend, 4);
		Call c(0xB818030E885E113Aull); c.Arg(p).Arg((uint64_t)(uintptr_t)s_animParams).Run();
	}
	void UndoSet(PedSet& s, bool drunk, bool invinc, bool events)
	{
		for (int i = 0; i < s.n; i++) {
			if (drunk) DrunkWalk(s.e[i].r, false);
			if (invinc) Invincible(s.e[i].r, false);
			if (events) { BlockEvents(s.e[i].r, false); KeepTask(s.e[i].r, false); }
			ClearTasks(s.e[i].r);
		}
		s.n = 0;
	}
	bool NeedScan();

	Ref s_group = { 0, 0 }; uint32_t s_myRel = 0; bool s_groupOk = false;
	const uint32_t kGuardGun = 0xD5DC4865u;
	const int kGuardMax = 3;
	uint64_t s_gBusy[24], s_gEnter[24], s_gFollow[24], s_gJoinMs[24], s_guardMs = 0, s_aimMs = 0, s_riotMs = 0, s_recruitMs = 0;
	bool s_gWarped[24], s_gMember[24];
	uint8_t s_gMiss[24], s_gJoinTries[24];
	uint32_t s_gRecent[8]; uint64_t s_gRecentUntil[8]; int s_gRecentK = 0;
	const float kOffX[3] = { -1.4f, 1.4f, 0.0f }, kOffY[3] = { -1.8f, -1.8f, -3.0f };
	bool IsGuardRef(const Ref& r) { for (int k = 0; k < s_guard.n; k++) if (SameRef(s_guard.e[k].r, r)) return true; return false; }
	bool RecentGuard(uint32_t h, uint64_t now) { for (int i = 0; i < 8; i++) if (s_gRecent[i] == h && now < s_gRecentUntil[i]) return true; return false; }
	void DropGuard(int k, uint64_t now)
	{
		s_gRecent[s_gRecentK] = s_guard.e[k].h; s_gRecentUntil[s_gRecentK] = now + 60000; s_gRecentK = (s_gRecentK + 1) & 7;
		int last = s_guard.n - 1;
		if (k != last) {
			s_guard.e[k] = s_guard.e[last]; s_gBusy[k] = s_gBusy[last]; s_gEnter[k] = s_gEnter[last]; s_gFollow[k] = s_gFollow[last];
			s_gWarped[k] = s_gWarped[last]; s_gMember[k] = s_gMember[last]; s_gMiss[k] = s_gMiss[last];
			s_gJoinMs[k] = s_gJoinMs[last]; s_gJoinTries[k] = s_gJoinTries[last];
		}
		s_guard.n--;
	}
	void ReleaseGuard(const Tracked& g)
	{
		if (PedVehicle(g.r).Valid()) LeaveCar(g.r); else ClearTasks(g.r);
		LeaveGroup(g.r);
		if (g.rel) SetRel(g.r, g.rel);
		Invincible(g.r, false); BlockEvents(g.r, false); KeepTask(g.r, false);
	}

	bool GroupHas(uint32_t h, int* count)
	{
		*count = -1;
		if (!s_groupOk) return false;
		uint64_t arr = s_base + 0xB0F7508 + 8ull * (s_group.lo & 0x1F);
		uint64_t pl = MemOk(arr, 8) ? *(volatile uint64_t*)arr : 0;
		if (!pl || !MemOk(pl + 64, 192ull * 19) || !MemOk(pl + 4080, 32) || !MemOk(pl + 4840, 4)) return false;
		if (!(*(uint8_t*)(pl + 4840) & 1)) return false;
		int n = *(int*)(pl + 4100);
		if (n < 0 || n > 19) return false;
		bool found = false; int live = 0;
		for (int i = 0; i < n; i++) {
			uint8_t sl = *(uint8_t*)(pl + 4080 + i);
			if (sl > 0x12) break;
			uint32_t mh = *(uint32_t*)(pl + 192ull * sl + 64);
			if (mh == 0x1FFFF) continue;
			live++;
			if (mh == h) found = true;
		}
		*count = live;
		return found;
	}
	void GuardsOn()
	{
		s_group = PlayerGroup(); s_groupOk = s_group.Valid() && (s_group.hi >> 48) == 5;
		s_myRel = RelOf(s_me);
		s_guard.n = 0; s_guardMs = 0; s_recruitMs = 0;
		Log("[fun2] bodyguards: player ref %016llx %016llx (%s), player relationship %08X", (unsigned long long)s_group.lo,
			(unsigned long long)s_group.hi, s_groupOk ? "ok" : "none - follow tasks only", s_myRel);
		Result("bodyguards: recruiting up to 3 people near you");
	}
	void GuardsOff()
	{
		int n = s_guard.n, rel = 0;
		for (int k = 0; k < s_guard.n; k++) if (Gta6::FunResolvePed(s_guard.e[k].h)) { ReleaseGuard(s_guard.e[k]); rel++; }
		Result("bodyguards dismissed (%d, %d released)", n, rel);
		s_guard.n = 0;
	}
	void GuardsAttack(const Ref& t, const char* why, uint64_t now)
	{
		if (!t.Valid() || IsGuardRef(t) || SameRef(t, s_me)) return;
		int n = 0;
		for (int k = 0; k < s_guard.n; k++) {
			if (now < s_gBusy[k] && s_gBusy[k] - now > 9000) continue;
			if (PedVehicle(s_guard.e[k].r).Valid()) continue;
			CombatPed(s_guard.e[k].r, t); s_gBusy[k] = now + 10000; n++;
		}
		if (n) Result("bodyguards: %d attacking (%s)", n, why);
	}
	void RecruitGuard(uint64_t now)
	{
		uint8_t* best = nullptr; float bd = 35;
		for (int i = 0; i < s_nPeds; i++) {
			uint32_t h = Gta6::FunHandle(s_peds[i]);
			if (Has(s_guard, h) || Has(s_riot, h) || Has(s_zomb, h) || RecentGuard(h, now)) continue;
			float x, y, z; float d = Dist(s_peds[i], &x, &y, &z);
			if (d >= bd) continue;
			bd = d; best = s_peds[i];
		}
		if (!best) return;
		Ref r = RefOf(best);
		if (!r.Valid() || PedVehicle(r).Valid() || Dead(r)) { s_recruitMs = now - 2000; return; }
		if (!Add(s_guard, best)) return;
		s_recruitMs = now;
		int k = s_guard.n - 1;
		Tracked& g = s_guard.e[k];
		g.rel = RelOf(g.r);
		ClearTasks(g.r);
		if (s_groupOk) JoinGroup(g.r, s_group);
		if (s_myRel) SetRel(g.r, s_myRel);
		Invincible(g.r, true); BlockEvents(g.r, true); KeepTask(g.r, true);
		GiveGun(g.r, kGuardGun);
		FollowMe(g.r, kOffX[k % 3], kOffY[k % 3], 2.0f);
		s_gBusy[k] = s_gEnter[k] = 0; s_gFollow[k] = now; s_gWarped[k] = false;
		s_gMember[k] = false; s_gMiss[k] = 0; s_gJoinMs[k] = now; s_gJoinTries[k] = s_groupOk ? 1 : 0;
		Log("[fun2] bodyguard %d: handle %08X, %.0f m away, rel %08X -> %08X", s_guard.n, g.h, bd, g.rel, s_myRel);
		Result("bodyguard %d recruited (%.0f m away)", s_guard.n, bd);
	}
	void StepGuards(uint64_t now)
	{

		if ((s_held & SCE_PAD_BUTTON_L2) && s_guard.n && now - s_aimMs > 250) {
			s_aimMs = now;
			Ref t = AimTarget();
			if (t.Valid()) GuardsAttack(t, "your target", now);
		}
		if (now - s_guardMs < 1000) return;
		s_guardMs = now;
		if (!NeedScan()) s_nPeds = Gta6::FunNearby(3, s_px, s_py, s_pz, 60, s_peds, 32);

		for (int k = 0; k < s_guard.n; k++) {
			Tracked& g = s_guard.e[k];
			uint8_t* obj = Gta6::FunResolvePed(g.h);
			if (!obj) {
				if (++s_gMiss[k] >= 3) { Log("[fun2] bodyguard %d (%08X) gone (not in the ped pool for 3 s)", k + 1, g.h); DropGuard(k, now); k--; }
				continue;
			}
			s_gMiss[k] = 0;
			if (Dead(g.r)) { Log("[fun2] bodyguard %d (%08X) died: released", k + 1, g.h); ReleaseGuard(g); DropGuard(k, now); k--; continue; }
			if (s_gJoinTries[k] && !s_gMember[k] && now - s_gJoinMs[k] >= 2000) {
				int cnt; s_gMember[k] = GroupHas(g.h, &cnt);
				Log("[fun2] bodyguard %d (%08X): in your group %d (followers %d, try %d)", k + 1, g.h, (int)s_gMember[k], cnt, s_gJoinTries[k]);
				if (!s_gMember[k] && s_gJoinTries[k] < 2) { JoinGroup(g.r, s_group); s_gJoinTries[k]++; s_gJoinMs[k] = now; }
				else s_gJoinTries[k] = 0;
			}
		}

		if (s_guard.n < kGuardMax && now - s_recruitMs >= 3000) RecruitGuard(now);
		if (!s_guard.n) return;

		for (int i = 0; i < s_nPeds; i++) {
			uint32_t h = Gta6::FunHandle(s_peds[i]);
			if (Has(s_guard, h)) continue;
			float x, y, z; float d = Dist(s_peds[i], &x, &y, &z);
			if (d > 50) continue;
			Ref r = RefOf(s_peds[i]);
			if (!r.Valid()) continue;
			if (Shooting(r)) { GuardsAttack(r, "someone shooting", now); break; }
			if (d < 4 && Meleeing(r)) { GuardsAttack(r, "someone fighting you", now); break; }
		}

		bool meInCar = s_car != nullptr && s_carRef.Valid();
		int seats = meInCar ? SeatCount(s_carRef) : 0;
		for (int k = 0; k < s_guard.n; k++) {
			Tracked& g = s_guard.e[k];
			uint8_t* obj = Gta6::FunResolvePed(g.h);
			if (!obj) continue;
			float x, y, z; float d = Dist(obj, &x, &y, &z);
			bool gInCar = PedVehicle(g.r).Valid();
			if (meInCar) {
				if (gInCar) { s_gEnter[k] = 0; continue; }
				int seat = k;
				if (seats > 0 && seat + 2 > seats) { if (d > 6 && now - s_gFollow[k] > 4000) { FollowMe(g.r, kOffX[k % 3], kOffY[k % 3], 3.0f); s_gFollow[k] = now; } continue; }
				if (!s_gEnter[k]) { EnterCar(g.r, s_carRef, seat); s_gEnter[k] = now; s_gWarped[k] = false; Log("[fun2] bodyguard %d: getting in (seat %d of %d)", k + 1, seat, seats); }
				else if (!s_gWarped[k] && (now - s_gEnter[k] > 9000 || d > 60)) { IntoCar(g.r, s_carRef, -2); s_gWarped[k] = true; Log("[fun2] bodyguard %d: put in a free seat", k + 1); }
				continue;
			}
			if (gInCar) { if (s_gEnter[k] != 1) { LeaveCar(g.r); s_gEnter[k] = 1; s_gFollow[k] = now; } continue; }
			s_gEnter[k] = 0;
			if (now < s_gBusy[k] && d < 40) continue;
			if (d > 80) {
				Gta6::FunSetPos(obj, s_px - s_fx * 3 + kOffX[k % 3], s_py - s_fy * 3 + kOffY[k % 3] * 0.3f, s_pz + 0.3f);
				FollowMe(g.r, kOffX[k % 3], kOffY[k % 3], 2.0f); s_gFollow[k] = now;
				Log("[fun2] bodyguard %d: %.0f m behind, placed next to you", k + 1, d);
			} else if (d > 6 && (now - s_gFollow[k] > 4000 || (d > 20 && now - s_gFollow[k] > 1500))) {
				FollowMe(g.r, kOffX[k % 3], kOffY[k % 3], d > 15 ? 3.0f : 2.0f); s_gFollow[k] = now;
			}
		}
	}
	void StepPeople(uint64_t now)
	{
		if (Edge(T_Riot)) { if (s_on[T_Riot]) { s_riotMs = 0; Result("riot: people near you start fighting"); } else { UndoSet(s_riot, false, false, true); Result("riot over"); } }
		if (Edge(T_Panic) && !s_on[T_Panic]) { UndoSet(s_panic, false, false, false); Result("panic over"); }
		if (Edge(T_Zombies) && !s_on[T_Zombies]) { UndoSet(s_zomb, true, false, false); Result("zombies off"); }
		if (Edge(T_Bodyguards)) { if (s_on[T_Bodyguards]) GuardsOn(); else GuardsOff(); }
		if (s_on[T_Bodyguards]) StepGuards(now);
		if (s_on[T_Riot]) { char line[64]; snprintf(line, sizeof(line), "%d people fighting", s_riot.n); HudDraw::SetGameText("RIOT", line); }
		if (Edge(T_Dance)) {
			if (s_on[T_Dance]) {
				s_danceDict[0] = Joaat("ambient@scenarios@stand@dance@hiphop@high@female_a@average@base");
				s_danceDict[1] = Joaat("ambient@scenarios@stand@dance@hiphop@cringe@med@male_a@average@base");
				s_danceClip = Joaat("base");
				for (uint32_t d : s_danceDict) { Call c(0xCDE06B4B579D5D52ull); c.Arg((uint64_t)d).Arg(0).Run(); }
				s_danceState = 1; s_danceWait = 0;
				Result("dance party: loading the dances");
			} else {
				UndoSet(s_dance, false, false, true);
				for (uint32_t d : s_danceDict) { Call c(0xAC5CC2B9B89CEBAFull); c.Arg((uint64_t)d).Arg(0).Run(); }
				s_danceState = 0;
				Result("dance party over");
			}
		}
		Edge(T_Levitate);
		if (s_on[T_Dance] && s_danceState == 1) {
			bool ok = true;
			for (uint32_t d : s_danceDict) { Call c(0xFF64BF35D8009017ull); c.Arg((uint64_t)d).Arg(0); ok = ok && c.Run() && (c.Get<uint64_t>() & 1); }
			if (ok) { s_danceState = 2; Result("dance party: dances loaded"); }
			else if (++s_danceWait > 400) { Result("dance party: the dance clips did not load"); Stop(T_Dance); s_danceState = 0; }
		}

		if (s_on[T_Levitate]) for (int i = 0; i < s_nPeds; i++) {
			float x, y, z; if (Dist(s_peds[i], &x, &y, &z) > 25) continue;
			float vz = (s_pz + 4 - z) * 2; if (vz > 6) vz = 6; if (vz < -3) vz = -3;
			Gta6::FunSetVel(s_peds[i], 0, 0, vz);
		}
		if (now - s_crowdMs < 1000) return;
		s_crowdMs = now;
		int riot = 0, panic = 0, zomb = 0, dance = 0;
		for (int i = 0; i < s_nPeds; i++) {
			float x, y, z; float d = Dist(s_peds[i], &x, &y, &z);
			uint32_t h = Gta6::FunHandle(s_peds[i]);
			Ref r = RefOf(s_peds[i]);
			if (!r.Valid()) continue;
			if (s_on[T_Riot] && d < 45 && !Has(s_riot, h) && !Has(s_guard, h) && s_riot.n < 23 && !PedVehicle(r).Valid()) {

				for (int j = 0; j < s_nPeds; j++) {
					if (j == i) continue;
					uint32_t h2 = Gta6::FunHandle(s_peds[j]);
					float x2, y2, z2; if (Dist(s_peds[j], &x2, &y2, &z2) > 45 || Has(s_riot, h2) || Has(s_guard, h2)) continue;
					Ref r2 = RefOf(s_peds[j]);
					if (!r2.Valid() || PedVehicle(r2).Valid()) continue;
					int a = s_riot.n; Add(s_riot, s_peds[i]); Add(s_riot, s_peds[j]);
					s_riot.e[a].mate = a + 1; s_riot.e[a + 1].mate = a;
					for (int q = a; q <= a + 1; q++) { BlockEvents(s_riot.e[q].r, true); KeepTask(s_riot.e[q].r, true); }
					CombatPed(r, r2); CombatPed(r2, r);
					riot += 2;
					break;
				}
			}
			if (s_on[T_Panic] && d < 45 && !Has(s_panic, h) && Add(s_panic, s_peds[i])) { Flee(r); panic++; }
			if (s_on[T_Zombies] && d < 50 && !Has(s_zomb, h) && Add(s_zomb, s_peds[i])) { DrunkWalk(r, true); CombatPed(r, s_me); zomb++; }
			if (s_on[T_Dance] && s_danceState == 2 && d < 25 && !Has(s_dance, h) && Add(s_dance, s_peds[i])) { PlayDance(r, s_danceDict[s_dance.n & 1]); dance++; }
		}
		if (riot || panic || zomb || dance) Log("[fun2] crowd: riot +%d panic +%d zombies +%d dancing +%d (peds near %d)", riot, panic, zomb, dance, s_nPeds);

		if (s_on[T_Riot] && now - s_riotMs > 4000) {
			s_riotMs = now;
			int alive = 0;
			for (int k = 0; k < s_riot.n; k++) {
				int m = s_riot.e[k].mate;
				if (m < 0 || m >= s_riot.n || Dead(s_riot.e[k].r) || Dead(s_riot.e[m].r)) continue;
				CombatPed(s_riot.e[k].r, s_riot.e[m].r); alive++;
			}
			if (s_riot.n) Log("[fun2] riot: %d tracked, %d re-tasked", s_riot.n, alive);
		}
	}

	struct Hit { uint32_t h; uint64_t ms; };
	Hit s_hits[16];
	float s_prevLx = 0, s_prevLy = 0; bool s_driftPrev = false;
	float s_cruise = 0, s_cruiseLastF = 0; uint64_t s_hydroMs = 0, s_cannonMs = 0, s_meteorMs = 0, s_lightMs = 0; int s_lightState = 0;
	struct Pending { float x, y, z; uint64_t at; } s_booms[6];
	int s_tsunamiLeft = 0; uint64_t s_tsunamiMs = 0;
	Ref s_policeCar = { 0, 0 };
	uint32_t s_blueChecked = 0; std::atomic<bool> s_blueOk{false};
	const uint32_t kBlueNeon = 0x3AE60A65u;
	bool HitRecently(uint32_t h, uint64_t now)
	{
		int freeI = 0; uint64_t oldest = ~0ull;
		for (int i = 0; i < 16; i++) {
			if (s_hits[i].h == h) { if (now - s_hits[i].ms < 1000) return true; s_hits[i].ms = now; return false; }
			if (s_hits[i].ms < oldest) { oldest = s_hits[i].ms; freeI = i; }
		}
		s_hits[freeI] = { h, now };
		return false;
	}
	void StepVehicle(uint64_t now, float dt)
	{
		Edge(T_Wheelie); Edge(T_AirControl); Edge(T_Pinball); Edge(T_Hydraulics); Edge(T_CarCannon); Edge(T_CarMeteors);
		if (Edge(T_Drift)) s_driftPrev = false;

		if (Edge(T_PoliceLights)) {
			if (s_on[T_PoliceLights]) s_blueChecked = 0;
			else { Lights(s_policeCar, 0); if (s_carRef.Valid()) Lights(s_carRef, 0); s_policeCar = { 0, 0 }; }
		}
		if (s_on[T_PoliceLights] && s_car) {
			if (s_blueChecked != Gta6::FunHandle(s_car)) {
				s_blueChecked = Gta6::FunHandle(s_car);
				Call ok(0x2A3EF9B7C56C783Aull); ok.Arg(s_carRef).Arg((int)kBlueNeon);
				s_blueOk = ok.Run() && (ok.Get<int>() & 1);
				Log("[fun2] police lights: blue neon %08X accepted %d", kBlueNeon, (int)s_blueOk);
			}
			static const uint16_t kPat[] = { 2, 1, 2, 1, 1, 1 };
			if (now - s_lightMs > 110) {
				s_lightMs = now; s_lightState = (s_lightState + 1) % 6;
				Lights(s_carRef, kPat[s_lightState]); s_policeCar = s_carRef;
			}
		}
		if (Edge(T_Cruise)) {
			if (s_on[T_Cruise]) {
				float f = s_vx * s_fx + s_vy * s_fy + s_vz * s_fz;
				if (!s_car || f < 5) { Result("cruise control: drive above 11 mph first"); Stop(T_Cruise); }
				else { s_cruise = f; s_cruiseLastF = f; Result("cruise control set: %.0f mph (R2 = faster, L2 / R1 = off)", f * 2.237f); }
			} else Result("cruise control off");
		}
		if (s_car) {
			float sp = Sqrt(s_vx * s_vx + s_vy * s_vy);
			const float* R = (const float*)(s_car + 0x40);
			float rx = R[0], ry = R[1], rz = R[2];
			float hag = (s_on[T_AirControl] || s_on[T_Drift]) ? HeightAboveGround(s_carRef) : 0;

			if (s_on[T_Wheelie] && (s_held & SCE_PAD_BUTTON_L1) && sp > 3) {
				float rate = s_fz < 0.5f ? 2.4f : 0.3f;
				AngVel(s_car, rx * rate, ry * rate, rz * rate);
			}

			if (s_on[T_AirControl] && hag > 2.5f) {
				uint32_t st = Input::Sticks();
				float lx = ((int)(st & 0xFF) - 128) / 128.0f, ly = ((int)((st >> 8) & 0xFF) - 128) / 128.0f;
				if (lx * lx + ly * ly > 0.04f) {
					float roll = lx * 4.0f, pitch = -ly * 3.0f;
					AngVel(s_car, s_fx * roll + rx * pitch, s_fy * roll + ry * pitch, s_fz * roll + rz * pitch);
				}
			}

			if (s_on[T_Drift]) {
				float fl = Sqrt(s_fx * s_fx + s_fy * s_fy) + 1e-4f, fx = s_fx / fl, fy = s_fy / fl;
				float f = s_vx * fx + s_vy * fy, lx = s_vx - f * fx, ly = s_vy - f * fy;
				if (sp > 8 && hag < 1.5f && s_driftPrev) {
					float keepX = s_prevLx * 0.9f, keepY = s_prevLy * 0.9f;
					if (keepX * keepX + keepY * keepY > lx * lx + ly * ly) { lx = keepX; ly = keepY; Gta6::FunSetVel(s_car, f * fx + lx, f * fy + ly, s_vz); }
				}
				s_prevLx = lx; s_prevLy = ly; s_driftPrev = true;
			}

			if (s_on[T_Pinball]) for (int i = 0; i < s_nCars; i++) {
				float x, y, z; if (Dist(s_cars[i], &x, &y, &z) > 6.5f) continue;
				if (HitRecently(Gta6::FunHandle(s_cars[i]), now)) continue;
				PushFrom(s_cars[i], s_px, s_py, s_pz, 30, 8);
				Result("pinball: boing");
			}

			if (s_on[T_Hydraulics] && sp < 1.5f && now - s_hydroMs > 650) { s_hydroMs = now; Gta6::FunSetVel(s_car, 0, 0, 3.4f); }

				if (s_on[T_Cruise]) {
					uint32_t tr = Input::Triggers();
					int l2 = tr & 0xFF, r2 = (tr >> 8) & 0xFF;
					float f = s_vx * s_fx + s_vy * s_fy + s_vz * s_fz;
					if (l2 > 40 || (s_held & SCE_PAD_BUTTON_L2)) { Stop(T_Cruise); Result("cruise control off (brake)"); }
					else if (s_held & SCE_PAD_BUTTON_R1) { Stop(T_Cruise); Result("cruise control off (handbrake)"); }
					else if (s_cruiseLastF > 8 && f < s_cruiseLastF * 0.5f) { Stop(T_Cruise); Result("cruise control off (crash)"); }
					else {
						if (r2 > 40) { if (f > s_cruise) s_cruise = f; }
						else if (HeightAboveGround(s_carRef) < 1.0f && f > 0 && f < s_cruise - 0.2f) {
							float add = s_cruise - f, maxAdd = 7.0f * dt;
							if (add > maxAdd) add = maxAdd;
							Gta6::FunSetVel(s_car, s_vx + s_fx * add, s_vy + s_fy * add, s_vz + s_fz * add);
						}
						char line[96]; snprintf(line, sizeof(line), "Set %.0f mph   now %.0f mph   R2 faster   L2 / R1 off", s_cruise * 2.237f, (f > 0 ? f : 0) * 2.237f);
						HudDraw::SetGameText("CRUISE CONTROL", line);
					}
					s_cruiseLastF = f;
				}
		} else if (s_on[T_Cruise]) { Stop(T_Cruise); Result("cruise control off (left the car)"); }

		if (s_on[T_CarCannon] && !s_car && Held(SCE_PAD_BUTTON_L2) && Pressed(SCE_PAD_BUTTON_R2) && now - s_cannonMs > 600) {
			float cx, cy, cz, px, py, pz;
			if (!Camera(&cx, &cy, &cz, &px, &py, &pz)) { cx = s_fx; cy = s_fy; cz = 0; }
			if (Gta6::FunSpawnCar(RandomCarModel(), s_px + cx * 6, s_py + cy * 6, s_pz + 1.5f + cz * 6, cx * 55, cy * 55, cz * 55 + 3)) { s_cannonMs = now; Result("car cannon: fire"); }
		}

		if (s_on[T_CarMeteors] && now - s_meteorMs > 2500) {
			float x = s_px + RandIn(-25, 25), y = s_py + RandIn(-25, 25), gz;
			if (!GroundZ(x, y, s_pz + 40, &gz)) gz = s_pz - 1;
			if (Gta6::FunSpawnCar(RandomCarModel(), x, y, s_pz + 45, 0, 0, -30)) {
				s_meteorMs = now;
				for (auto& b : s_booms) if (!b.at) { b = { x, y, gz + 0.5f, now + 300 + (uint64_t)((s_pz + 45 - gz) / 30.0f * 1000) }; break; }
			}
		}
		for (auto& b : s_booms) if (b.at && now >= b.at) { Boom(b.x, b.y, b.z, 7, 1.0f, 0.6f); b.at = 0; }

		if (s_tsunamiLeft > 0 && now - s_tsunamiMs > 350) {
			float side = RandIn(-8, 8), ox = -s_fy * side, oy = s_fx * side;
			if (Gta6::FunSpawnCar(RandomCarModel(), s_px + s_fx * 45 + ox, s_py + s_fy * 45 + oy, s_pz + 1.0f, -s_fx * 32, -s_fy * 32, 1)) { s_tsunamiMs = now; s_tsunamiLeft--; }
		}
	}

	int s_wallProbe = 0, s_wallFrames = 0; bool s_wallHit = false, s_wallRunning = false; uint64_t s_wallStart = 0;
	int s_airJumps = 0; bool s_jumpWas = false; uint64_t s_jumpBoostUntil = 0;
	bool s_noFallMine = false;
	uint64_t s_gunMs = 0;
	void StepSuper(uint64_t now)
	{
		Edge(T_WallRun); Edge(T_DoubleJump); Edge(T_Glide); Edge(T_FastSwim); Edge(T_JumpHeight); Edge(T_PeopleGun);
		bool wantNoFall = s_on[T_WallRun] || s_on[T_DoubleJump] || s_on[T_Glide] || s_on[T_JumpHeight];
		if (wantNoFall != s_noFallMine) { s_noFallMine = wantNoFall; Gta6::TpNoFall(wantNoFall); }
		if (s_car || !s_ped) { s_wallRunning = false; return; }
		float hs = Sqrt(s_vx * s_vx + s_vy * s_vy);
		bool needH = s_on[T_DoubleJump] || s_on[T_Glide] || s_on[T_JumpHeight];
		float hag = needH ? HeightAboveGround(s_me) : 0;

		if (s_on[T_WallRun]) {
			if (s_wallProbe) { int r = ProbeResult(s_wallProbe); if (r == 2 || ++s_wallFrames > 8) { s_wallHit = r == 2 && s_probe.hit; s_wallProbe = 0; } }
			if (!s_wallProbe) {
				s_wallFrames = 0;
				s_wallProbe = StartProbe(Vec3{ s_px, s_py, s_pz + 0.2f, 0 }, Vec3{ s_px + s_fx * 1.1f, s_py + s_fy * 1.1f, s_pz + 0.2f, 0 }, 19, s_me);
			}
			if (!s_wallRunning && s_wallHit && PedFlag(0xD3F03E97A81BA832ull, s_me)) { s_wallRunning = true; s_wallStart = now; Result("wall-run"); }
			if (s_wallRunning) {
				if (!s_wallHit) { Gta6::FunSetVel(s_ped, s_fx * 5, s_fy * 5, 5); s_wallRunning = false; }
				else if (now - s_wallStart > 3000) s_wallRunning = false;
				else Gta6::FunSetVel(s_ped, s_fx * 1.5f, s_fy * 1.5f, 6.5f);
			}
		}

		if (s_on[T_JumpHeight]) {
			bool j = PedFlag(0xFF5F4068312543A6ull, s_me);
			if (j && !s_jumpWas) s_jumpBoostUntil = now + 100;
			s_jumpWas = j;
			if (now < s_jumpBoostUntil) {
				float target = Sqrt(19.62f * (float)s_jumpHeight + 0.962361f) - 0.981f;
				if (s_vz < target) Gta6::FunSetVel(s_ped, s_vx, s_vy, target);
			}
		}

		if (s_on[T_DoubleJump]) {
			if (hag < 1.2f && s_vz > -1) s_airJumps = 0;
			else if (Pressed(SCE_PAD_BUTTON_CROSS) && s_airJumps < 2 && hag > 1.2f) {
				s_airJumps++;
				Gta6::FunSetVel(s_ped, s_vx * 1.1f + s_fx * 2, s_vy * 1.1f + s_fy * 2, 9.5f);
				Result("air jump %d", s_airJumps);
			}
		}

		if (s_on[T_Glide] && hag > 4 && s_vz < -3 && (s_held & SCE_PAD_BUTTON_CROSS)) Gta6::FunSetVel(s_ped, s_fx * 17, s_fy * 17, -2.2f);

		if (s_on[T_FastSwim] && hs > 0.6f) {
			float wz;
			if (WaterZ(s_px, s_py, s_pz, &wz) && s_pz < wz + 0.4f && s_pz > wz - 30) {
				float fl = Sqrt(s_fx * s_fx + s_fy * s_fy) + 1e-4f;
				Gta6::FunSetVel(s_ped, s_fx / fl * 9, s_fy / fl * 9, s_vz);
			}
		}

		if (s_on[T_PeopleGun] && Held(SCE_PAD_BUTTON_L2) && Pressed(SCE_PAD_BUTTON_R2) && now - s_gunMs > 500) {
			uint8_t* best = nullptr; float bd = 40;
			for (int i = 0; i < s_nPeds; i++) { float x, y, z; float d = Dist(s_peds[i], &x, &y, &z); if (d < bd) { bd = d; best = s_peds[i]; } }
			if (best) {
				float cx, cy, cz, px, py, pz;
				if (!Camera(&cx, &cy, &cz, &px, &py, &pz)) { cx = s_fx; cy = s_fy; cz = 0; }
				Gta6::FunSetPos(best, s_px + cx * 2.5f, s_py + cy * 2.5f, s_pz + 0.8f + cz * 2.5f);
				Gta6::FunSetVel(best, cx * 40, cy * 40, cz * 40 + 3);
				s_gunMs = now;
				Result("people gun: fired");
			} else Result("people gun: nobody within 40 m");
		}
	}

	uint64_t s_mgStart = 0;

	float s_tx, s_ty, s_tz; bool s_tPlaced = false, s_tSpawnPending = false; int s_score = 0;
	void NewTarget(float rmin, float rmax)
	{
		float a = RandIn(0, 6.2832f), r = RandIn(rmin, rmax);
		s_tx = s_px + __builtin_cosf(a) * r; s_ty = s_py + __builtin_sinf(a) * r;
		if (!GroundZ(s_tx, s_ty, s_pz + 80, &s_tz)) s_tz = s_pz;
		s_tPlaced = true;
	}
	void StepCollect(uint64_t now)
	{
		if (Edge(T_Collect) && s_on[T_Collect]) { s_mgStart = now; s_score = 0; NewTarget(60, 140); s_tSpawnPending = true; Result("collect the cars: go!"); }
		if (!s_on[T_Collect]) return;
		if (s_tSpawnPending && Gta6::FunSpawnCar(RandomCarModel(), s_tx, s_ty, s_tz + 1.5f, 0, 0, 0)) s_tSpawnPending = false;
		float left = 120 - (now - s_mgStart) / 1000.0f;
		float dx = s_tx - s_px, dy = s_ty - s_py, d = Sqrt(dx * dx + dy * dy);
		if (d < 7) { s_score++; NewTarget(60, 140); s_tSpawnPending = true; Result("collected %d", s_score); }
		if (left <= 0 || PlayerDead()) {
			bool rec = Record(B_Collect, (float)s_score);
			Result("collect the cars: %d cars%s", s_score, rec ? " - NEW BEST" : "");
			Stop(T_Collect); return;
		}
		char line[110]; snprintf(line, sizeof(line), "Car %.0f m %s   collected %d   %.0f s left   best %.0f", d, DirWord(s_tx, s_ty), s_score, left, BestOf(B_Collect));
		HudDraw::SetGameText("COLLECT THE CARS", line);
	}

	int s_wave = 0; uint64_t s_waveStart = 0, s_waveBoomMs = 0;
	void EndSurvival(const char* why)
	{
		int done = s_wave - 1;
		bool rec = Record(B_Survival, (float)done);
		Result("survival: %s - %d waves survived%s", why, done, rec ? " - NEW BEST" : "");
		UndoSet(s_waveSet, false, false, false);
		Stop(T_Survival);
	}
	void StepSurvival(uint64_t now)
	{
		if (Edge(T_Survival)) {
			if (s_on[T_Survival]) { s_wave = 1; s_waveStart = now; s_waveSet.n = 0; Result("survival: wave 1"); }
			else { UndoSet(s_waveSet, false, false, false); Result("survival stopped"); }
		}
		if (!s_on[T_Survival]) return;
		if (PlayerDead()) { EndSurvival("you died"); return; }
		float t = (now - s_waveStart) / 1000.0f;
		if (t >= 30) { s_wave++; s_waveStart = now; Result("survival: wave %d", s_wave); t = 0; }
		uint64_t gap = (uint64_t)(900 - (s_wave > 10 ? 10 : s_wave) * 70);
		if (now - s_waveBoomMs > gap) {
			s_waveBoomMs = now;
			float a = RandIn(0, 6.2832f), r = RandIn(7, 30);
			Boom(s_px + __builtin_cosf(a) * r, s_py + __builtin_sinf(a) * r, s_pz, 4, 1.0f, 0.3f);
		}
		int attackers = 2 + s_wave * 2;
		for (int i = 0; i < s_nPeds && s_waveSet.n < attackers && s_waveSet.n < 24; i++) {
			uint32_t h = Gta6::FunHandle(s_peds[i]);
			float x, y, z; if (Dist(s_peds[i], &x, &y, &z) > 60 || Has(s_waveSet, h)) continue;
			if (Add(s_waveSet, s_peds[i])) CombatPed(s_waveSet.e[s_waveSet.n - 1].r, s_me);
		}
		char line[110]; snprintf(line, sizeof(line), "Wave %d   %.0f s left   attackers %d   best %.0f waves", s_wave, 30 - t, s_waveSet.n, BestOf(B_Survival));
		HudDraw::SetGameText("SURVIVAL", line);
	}

	float s_hx, s_hy, s_hz; uint64_t s_outSince = 0, s_hillCarMs = 0, s_hillBoomMs = 0; float s_inZone = 0;
	void StepKingHill(uint64_t now, float dt)
	{
		if (Edge(T_KingHill) && s_on[T_KingHill]) { s_hx = s_px; s_hy = s_py; s_hz = s_pz; s_mgStart = now; s_outSince = 0; s_inZone = 0; Result("king of the hill: hold this spot!"); }
		if (!s_on[T_KingHill]) return;
		float t = (now - s_mgStart) / 1000.0f;
		float dx = s_px - s_hx, dy = s_py - s_hy, d = Sqrt(dx * dx + dy * dy);
		bool in = d < 15;
		if (in) { s_inZone += dt; s_outSince = 0; } else if (!s_outSince) s_outSince = now;
		bool lost = PlayerDead() || (s_outSince && now - s_outSince > 5000);
		if (lost) {
			bool rec = Record(B_King, s_inZone);
			Result("king of the hill: %.1f s on the hill%s", s_inZone, rec ? " - NEW BEST" : "");
			Stop(T_KingHill); return;
		}
		uint64_t carGap = (uint64_t)(t > 60 ? 1500 : 3500 - t * 33);
		if (now - s_hillCarMs > carGap) {
			float a = RandIn(0, 6.2832f), sx = s_hx + __builtin_cosf(a) * 45, sy = s_hy + __builtin_sinf(a) * 45;
			float vx = (s_hx - sx) / 45 * 30, vy = (s_hy - sy) / 45 * 30;
			if (Gta6::FunSpawnCar(RandomCarModel(), sx, sy, s_hz + 2, vx, vy, 2)) s_hillCarMs = now;
		}
		if (t > 20 && now - s_hillBoomMs > 1800) {
			s_hillBoomMs = now;
			Boom(s_hx + RandIn(-14, 14), s_hy + RandIn(-14, 14), s_hz, 4, 1.0f, 0.3f);
		}
		char line[110];
		if (in) snprintf(line, sizeof(line), "On the hill %.1f s   best %.1f s", s_inZone, BestOf(B_King));
		else snprintf(line, sizeof(line), "GET BACK! %.0f m out   %.1f s   (%.1f s on the hill)", d - 15, 5 - (now - s_outSince) / 1000.0f, s_inZone);
		HudDraw::SetGameText("KING OF THE HILL", line);
	}

	float s_taLeft = 0;
	void StepTimeAttack(uint64_t now, float dt)
	{
		if (Edge(T_TimeAttack) && s_on[T_TimeAttack]) {
			s_score = 0; NewTarget(200, 450);
			float dx = s_tx - s_px, dy = s_ty - s_py; s_taLeft = Sqrt(dx * dx + dy * dy) / 14.0f + 15;
			Result("time attack: go!");
		}
		if (!s_on[T_TimeAttack]) return;
		s_taLeft -= dt;
		float dx = s_tx - s_px, dy = s_ty - s_py, d = Sqrt(dx * dx + dy * dy);
		if (d < 12) {
			s_score++; NewTarget(200, 450);
			float nx = s_tx - s_px, ny = s_ty - s_py; s_taLeft += Sqrt(nx * nx + ny * ny) / 16.0f + 5;
			Result("time attack: point %d", s_score);
		}
		if (s_taLeft <= 0 || PlayerDead()) {
			bool rec = Record(B_TimeAttack, (float)s_score);
			Result("time attack: %d points%s", s_score, rec ? " - NEW BEST" : "");
			Stop(T_TimeAttack); return;
		}
		char line[110]; snprintf(line, sizeof(line), "Point %.0f m %s   %.1f s left   points %d   best %.0f", d, DirWord(s_tx, s_ty), s_taLeft, s_score, BestOf(B_TimeAttack));
		HudDraw::SetGameText("TIME ATTACK", line);
	}

	bool s_ljAir = false; int s_ljTicks = 0; float s_ljX, s_ljY, s_ljLast = 0;
	void StepLongJump()
	{
		Edge(T_LongJump);
		if (!s_on[T_LongJump]) return;
		if (!s_car) { HudDraw::SetGameText("LONG JUMP", "Get in a car and jump something"); return; }
		float h = HeightAboveGround(s_carRef);
		if (!s_ljAir) {
			if (h > 1.2f) { if (++s_ljTicks >= 3) { s_ljAir = true; s_ljX = s_px; s_ljY = s_py; } } else s_ljTicks = 0;
		} else if (h < 0.8f) {
			s_ljAir = false; s_ljTicks = 0;
			float dx = s_px - s_ljX, dy = s_py - s_ljY; s_ljLast = Sqrt(dx * dx + dy * dy);
			if (s_ljLast > 5) { bool rec = Record(B_LongJump, s_ljLast); Result("long jump %.1f m%s", s_ljLast, rec ? " - NEW BEST" : ""); }
		}
		char line[110];
		if (s_ljAir) { float dx = s_px - s_ljX, dy = s_py - s_ljY; snprintf(line, sizeof(line), "AIR  %.1f m   best %.1f m", Sqrt(dx * dx + dy * dy), BestOf(B_LongJump)); }
		else snprintf(line, sizeof(line), "Last %.1f m   best %.1f m", s_ljLast, BestOf(B_LongJump));
		HudDraw::SetGameText("LONG JUMP", line);
	}

	float s_topMph = 0;
	void StepTopSpeed()
	{
		if (Edge(T_TopSpeed) && s_on[T_TopSpeed]) s_topMph = 0;
		if (!s_on[T_TopSpeed]) return;
		if (!s_car) { HudDraw::SetGameText("TOP SPEED", "Get in a car"); return; }
		float mph = Sqrt(s_vx * s_vx + s_vy * s_vy + s_vz * s_vz) * 2.23694f;
		if (mph > s_topMph && mph < 400) {
			s_topMph = mph;
			static uint64_t s_saveMs = 0;
			uint64_t now = NowMs();
			if (now - s_saveMs > 2000 && s_topMph > BestOf(B_TopSpeed)) { s_saveMs = now; Record(B_TopSpeed, s_topMph); }
		}
		char line[110]; snprintf(line, sizeof(line), "%.0f mph   top %.0f mph   record %.0f mph", mph, s_topMph, BestOf(B_TopSpeed));
		HudDraw::SetGameText("TOP SPEED", line);
	}

	int s_orbitalProbe = 0, s_orbitalFrames = 0;
	void RunActions(uint64_t now)
	{
		if (s_orbitalProbe) {
			int r = ProbeResult(s_orbitalProbe);
			if (r == 2 || ++s_orbitalFrames > 10) {
				s_orbitalProbe = 0;
				if (r == 2 && s_probe.hit) {
					Vec3 p = s_probe.pos;
					Boom(p.x, p.y, p.z, 4, 1.0f, 1.5f);
					Boom(p.x + 4, p.y, p.z, 7, 1.0f, 1.0f);
					Boom(p.x - 3, p.y + 3, p.z, 7, 1.0f, 1.0f);
					Boom(p.x, p.y - 4, p.z + 1, 4, 1.0f, 1.0f);
					Result("orbital strike at %.0f %.0f %.0f", p.x, p.y, p.z);
				} else Result("orbital strike: nothing hit where you look (400 m)");
			}
		}
		uint32_t acts = s_actions.exchange(0);
		if (!acts) return;
		auto has = [&](int a) { return (acts >> a) & 1; };
		if (has(A_Christmas)) Season(0);
		if (has(A_Halloween)) Season(1);
		if (has(A_Summer)) Season(2);
		if (has(A_Spring)) Season(3);
		if (has(A_ListWeather)) LogWeatherTypes();
		if (has(A_CarTsunami)) { s_tsunamiLeft = 6; s_tsunamiMs = 0; Result("car tsunami incoming"); }
		if (has(A_BarrelRoll)) {
			if (!s_car) Result("barrel roll: get in a car");
			else { Gta6::FunSetVel(s_car, s_vx, s_vy, s_vz + 7); AngVel(s_car, s_fx * 9, s_fy * 9, s_fz * 9); Result("barrel roll"); }
		}
		if (has(A_Backflip)) {
			if (!s_car) Result("backflip: get in a car");
			else {
				const float* R = (const float*)(s_car + 0x40);
				Gta6::FunSetVel(s_car, s_vx, s_vy, s_vz + 9);
				AngVel(s_car, -R[0] * 7, -R[1] * 7, -R[2] * 7);
				Result("backflip");
			}
		}
		if (has(A_OrbitalStrike)) {
			float cx, cy, cz, px, py, pz;
			if (!Camera(&cx, &cy, &cz, &px, &py, &pz)) Result("orbital strike: camera not readable");
			else {
				s_orbitalFrames = 0;
				s_orbitalProbe = StartProbe(Vec3{ px + cx * 2, py + cy * 2, pz + cz * 2, 0 }, Vec3{ px + cx * 400, py + cy * 400, pz + cz * 400, 0 }, 31, s_me);
				if (!s_orbitalProbe) Result("orbital strike: probe failed");
			}
		}
	}

	bool NeedScan()
	{
		static const int kNeed[] = { T_Riot, T_Panic, T_Zombies, T_Dance, T_Levitate, T_Pinball, T_PeopleGun, T_Survival };
		for (int t : kNeed) if (s_on[t]) return true;
		return false;
	}
	bool AnyOn() { for (int i = 0; i < T_Count; i++) if (s_on[i] || s_was[i]) return true; return false; }

	void Tick()
	{
		uint64_t now = NowMs();
		float dt = s_lastMs ? (now - s_lastMs) / 1000.0f : 0.016f;
		if (dt > 0.2f) dt = 0.2f;
		if (dt < 0.001f) return;
		s_lastMs = now;
		if (!AnyOn() && !s_actions.load() && !s_orbitalProbe && !s_tsunamiLeft && !s_seaSaved && !s_noFallMine) {
			for (auto& b : s_booms) if (b.at) goto busy;
			return;
		}
	busy:
		s_prevHeld = s_held;
		s_held = Input::Held();
		s_ped = Gta6::FunPed();
		if (!s_ped) return;
		s_car = Gta6::FunCar();
		uint8_t* me = s_car ? s_car : s_ped;
		Gta6::FunPos(me, &s_px, &s_py, &s_pz);
		Gta6::FunFwd(me, &s_fx, &s_fy, &s_fz);
		if (me == s_lastEnt && s_lastPosMs && now > s_lastPosMs) {
			float t = (now - s_lastPosMs) / 1000.0f;
			float vx = (s_px - s_lastX) / t, vy = (s_py - s_lastY) / t, vz = (s_pz - s_lastZ) / t;
			if (vx * vx + vy * vy + vz * vz < 200.0f * 200.0f) { s_vx = vx; s_vy = vy; s_vz = vz; }
		} else { s_vx = s_vy = s_vz = 0; }
		s_lastEnt = me; s_lastX = s_px; s_lastY = s_py; s_lastZ = s_pz; s_lastPosMs = now;
		s_me = RefOf(s_ped);
		s_carRef = RefOf(s_car);
		static uint64_t s_scanMs = 0;
		if (NeedScan()) { if (now - s_scanMs >= 50) { s_scanMs = now; s_nCars = Gta6::FunNearby(2, s_px, s_py, s_pz, 60, s_cars, 32); s_nPeds = Gta6::FunNearby(3, s_px, s_py, s_pz, 60, s_peds, 32); } }
		else s_nCars = s_nPeds = 0;
		RunActions(now);
		StepWorld(now);
		StepPeople(now);
		StepVehicle(now, dt);
		StepSuper(now);
		StepCollect(now);
		StepSurvival(now);
		StepKingHill(now, dt);
		StepTimeAttack(now, dt);
		StepLongJump();
		StepTopSpeed();
	}
}

namespace {
	struct Cyc { int t; const char* pats[3]; bool once; int k, last, grpLogged; bool was; };
	Cyc s_cyc[1] = {
		{ T_RainbowNeon,   { "neon", "underglow", nullptr },        false, 0, -1, -2, false },
	};
	int FindGroup(const Cyc& c)
	{
		int ng = Gta6::CarGroupCount();
		for (int p = 0; p < 3 && c.pats[p]; p++)
			for (int g = 0; g < ng; g++) {
				const char* n = Gta6::CarGroupName(g);
				char low[64]; int i = 0;
				for (; n && n[i] && i < 63; i++) low[i] = (n[i] >= 'A' && n[i] <= 'Z') ? n[i] + 32 : n[i];
				low[i] = 0;
				if (strstr(low, c.pats[p]) && Gta6::CarGroupSize(g) > 0) return g;
			}
		return -1;
	}

	struct SlotState { uint32_t slot; uint32_t opts[48]; int n, k; uint32_t orig, last; bool picked, restored; };
	const uint32_t kSlotHeadlights = 0xDBA01671u, kSlotTaillights = 0xCCA81837u;
	const uint32_t kSlotSirenRoof = 0x3DF45510u, kSlotSirenInside = 0x89FF4ACFu;
	SlotState s_lights = {}, s_sirens[2] = {};
	struct Toggle2 { int t; bool was; } s_tl = { T_RainbowLights, false }, s_tp = { T_PoliceLights, false };
	int s_blueState = 0;
	bool PickSlot(SlotState& st, uint32_t slot)
	{
		st.slot = slot; st.k = 0; st.last = 0; st.restored = false;
		st.n = Gta6::CarSlotOptions(slot, st.opts, 48);
		st.orig = Gta6::CarAppliedInSlot(slot);
		st.picked = true;
		char line[200]; int p = snprintf(line, sizeof(line), "[fun2] slot %08X: %d options, on the car now %08X:", slot, st.n, st.orig);
		for (int i = 0; i < st.n && i < 12 && p < (int)sizeof(line) - 10; i++) p += snprintf(line + p, sizeof(line) - p, " %08X", st.opts[i]);
		Log("%s", line);
		return st.n > 0;
	}
	void ApplyHash(uint32_t h, bool add) { Gta6::Queue(Gta6::Op::CarHashApply, (int64_t)h | ((int64_t)(add ? 1 : 0) << 32)); }

	bool RestoreSlot(SlotState& st)
	{
		if (!st.picked || st.restored) return false;
		st.restored = true; st.picked = false;
		if (!st.last) return false;
		if (st.orig && st.orig != st.last) { ApplyHash(st.orig, true); Log("[fun2] slot %08X: original %08X put back", st.slot, st.orig); }
		else if (!st.orig) { ApplyHash(st.last, false); Log("[fun2] slot %08X: %08X removed", st.slot, st.last); }
		else return false;
		return true;
	}
}

void MenuTick()
{
	static uint64_t s_ms = 0, s_loadMs = 0;
	static int s_turn = 0;
	uint64_t now = NowMs();
	bool ready = now - s_ms >= 2600;

	for (auto& c : s_cyc) {
		bool on = s_on[c.t];
		if (c.was && !on) {
			c.was = false;
			if (c.last >= 0 && Gta6::InVehicle() && Gta6::CarTokenCount() > c.last && ready) {
				Gta6::Queue(Gta6::Op::CarTokenApply, c.last);
				Log("[fun2] cycler %d off: removing option %d", c.t, c.last);
				s_ms = now; ready = false;
			}
			c.last = -1; c.k = 0;
		}
		if (on && !c.was) { c.was = true; c.grpLogged = -2; c.last = -1; Log("[fun2] cycler %d on", c.t); }
	}

	if (s_tl.was && !s_on[s_tl.t]) {
		if (!Gta6::InVehicle() || !Gta6::CarTokenCount()) { s_lights.picked = false; s_tl.was = false; }
		else if (ready) { if (RestoreSlot(s_lights)) { s_ms = now; ready = false; } if (!s_lights.picked) s_tl.was = false; }
	}
	if (s_tp.was && !s_on[s_tp.t]) {
		if (!Gta6::InVehicle() || !Gta6::CarTokenCount()) { s_sirens[0].picked = s_sirens[1].picked = false; s_blueState = 0; s_tp.was = false; }
		else if (ready) {
			bool did = false;
			if (s_blueState) { ApplyHash(kBlueNeon, false); s_blueState = 0; did = true; }
			for (auto& st : s_sirens) if (!did && st.picked) did = RestoreSlot(st);
			if (did) { s_ms = now; ready = false; }
			if (!did && !s_sirens[0].picked && !s_sirens[1].picked) { s_tp.was = false; Result("police lights off"); }
		}
	}
	if (s_on[s_tl.t] && !s_tl.was) { s_tl.was = true; s_lights.picked = false; Log("[fun2] rainbow lights on"); }
	if (s_on[s_tp.t] && !s_tp.was) { s_tp.was = true; s_sirens[0].picked = s_sirens[1].picked = false; s_blueState = 0; Log("[fun2] police lights on"); }

	bool any = s_on[T_RainbowNeon] || s_on[T_RainbowLights] || s_on[T_PoliceLights];
	if (any && Gta6::InVehicle()) Gta6::SetCarOptionsActive();
	if (!any || !Gta6::InVehicle() || !ready) return;
	if (!Gta6::CarTokenCount()) {
		for (auto& c : s_cyc) c.last = -1;
		s_lights.picked = false; s_sirens[0].picked = s_sirens[1].picked = false; s_blueState = 0;
		if (!s_loadMs || now - s_loadMs > 4000) { s_loadMs = now; Gta6::Queue(Gta6::Op::CarTokensLoad, 1); Log("[fun2] cyclers: loading this car's options"); }
		return;
	}
	for (int n = 0; n < 3; n++) {
		int which = (s_turn + n) % 3;
		if (which == 0) {
			Cyc& c = s_cyc[0];
			if (!s_on[c.t]) continue;
			int grp = FindGroup(c);
			if (grp != c.grpLogged) {
				c.grpLogged = grp;
				if (grp < 0) { Log("[fun2] cycler %d: no matching group on this car (%d groups)", c.t, Gta6::CarGroupCount()); Result("this car has no %s options", c.pats[0]); }
				else Log("[fun2] cycler %d: group '%s' (%d options)", c.t, Gta6::CarGroupName(grp), Gta6::CarGroupSize(grp));
			}
			if (grp < 0) continue;
			int idx = Gta6::CarGroupFirst(grp) + (c.k++ % Gta6::CarGroupSize(grp));
			Gta6::Queue(Gta6::Op::CarTokenApply, idx | (1 << 16));
			c.last = idx;
		} else if (which == 1) {
			if (!s_on[T_RainbowLights]) continue;
			if (!s_lights.picked) {
				bool ok = PickSlot(s_lights, kSlotHeadlights) && s_lights.n >= 2;
				if (!ok) ok = PickSlot(s_lights, kSlotTaillights) && s_lights.n >= 2;
				if (!ok) { Result("rainbow lights: this car has no headlight / taillight colour options"); Stop(T_RainbowLights); s_tl.was = false; s_lights.picked = false; continue; }
				Result("rainbow lights: %d %s options", s_lights.n, s_lights.slot == kSlotHeadlights ? "headlight" : "taillight");
			}
			uint32_t h = s_lights.opts[s_lights.k++ % s_lights.n];
			ApplyHash(h, true); s_lights.last = h;
		} else {
			if (!s_on[T_PoliceLights]) continue;
			bool did = false;
			for (int i = 0; i < 2 && !did; i++) {
				SlotState& st = s_sirens[i];
				if (st.picked) continue;
				PickSlot(st, i == 0 ? kSlotSirenRoof : kSlotSirenInside);
				if (st.n > 0 && !st.orig) { ApplyHash(st.opts[0], true); st.last = st.opts[0]; did = true;
					Result("police lights: %s siren part fitted", i == 0 ? "roof" : "interior"); }
			}
			if (!did) {
				if (!s_blueOk.load()) {
					static uint64_t s_noteMs = 0;
					if (now - s_noteMs > 10000) { s_noteMs = now; Result("police lights: %s, flashing headlights", (s_sirens[0].n || s_sirens[1].n) ? "siren part on" : "no siren part for this car"); }
					continue;
				}
				ApplyHash(kBlueNeon, s_blueState == 0); s_blueState ^= 1;
			}
		}
		s_ms = now;
		s_turn = (which + 1) % 3;
		return;
	}
}

volatile uint64_t g_funNonce = 0;
void Init(uint64_t ebootBase) { s_base = ebootBase; g_funNonce = 0x57D32D2E2A58BD02ull ^ ebootBase; ScriptHook::AddTick(Tick); }
bool* Switch(int t) { return (t >= 0 && t < T_Count) ? &s_on[t] : &s_on[0]; }
void Do(int a) { if (a >= 0 && a < A_Count) s_actions.fetch_or(1u << a); }
const char* Status() { return s_status; }
float* SeaLevel() { return &s_seaLevel; }
int* JumpHeight() { return &s_jumpHeight; }
}
