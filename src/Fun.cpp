#include "Fun.h"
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

namespace Fun {
namespace {
	using NativeInvoker::Call;
	using NativeInvoker::Ref;
	using NativeInvoker::Vec3;

	uint64_t s_base = 0;
	bool s_on[T_Count] = {}, s_was[T_Count] = {};
	std::atomic<uint32_t> s_actions{0};
	char s_status[96] = "ready";
	uint64_t s_lastMs = 0;
	uint32_t s_rng = 0x58654D6Fu;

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
		Log("[fun] %s", s_status);
	}
	bool Edge(int t) { bool c = s_on[t] != s_was[t]; s_was[t] = s_on[t]; return c; }

	Ref RefOf(uint8_t* e) { Ref r = { 0, 0 }; if (e) Gta6::FunRef(e, &r.lo, &r.hi); return r; }
	Ref s_me = { 0, 0 };

	void Boom(float x, float y, float z, int type, float damage, bool invisible, float shake)
	{
		if (!s_me.Valid()) return;
		Call c(0x9B2B2FE927B56E85ull);
		c.Arg(s_me).Arg(Vec3{ x, y, z, 0 }).Arg(type).Arg(damage).Arg(true).Arg(invisible).Arg(shake).Run();
	}
	void NoFall(bool on)
	{
		if (!s_me.Valid()) return;
		Call c(0x40BE3B9CE6EC01B3ull); c.Arg(s_me).Arg(1049).Arg(on).Run();
	}
	void Alpha(uint8_t* e, int a)
	{
		Ref r = RefOf(e);
		if (!r.Valid()) return;
		Call c(0xE2618458F20896D4ull); c.Arg(r).Arg(a).Arg(false).Run();
	}
	void AlphaReset(uint8_t* e)
	{
		Ref r = RefOf(e);
		if (!r.Valid()) return;
		Call c(0xB88626548BB4610Bull); c.Arg(r).Run();
	}
	void TimeScale(float s) { Call c(0xAF7AB7A9697D509Full); c.Arg(s).Run(); }
	void Lights(uint8_t* car, int state)
	{
		Ref r = RefOf(car);
		if (!r.Valid()) return;
		Call c(0x6AD351829D60F5F1ull); c.Arg(r).Arg(state).Run();
	}
	void Heading(uint8_t* e, float deg)
	{
		Ref r = RefOf(e);
		if (!r.Valid()) return;
		Call c(0x0121BBE16337CEB2ull); c.Arg(r).Arg(Vec3{ 0, 0, deg, 0 }).Arg(2).Arg(true).Run();
	}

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
		static int s_logged = 0;
		out[0] = -12345.0f;
		Call c(0xD77EC09603574DC0ull); c.Arg(Vec3{ x, y, z + 5.0f, 0 }).Arg((uint64_t)&out[0]);
		bool ok = c.Run();
		int ret = ok ? c.Get<int>() : -1;
		float h = out[0];
		if (!ok || !(ret & 0xFF) || h == -12345.0f || h != h) {
			out[0] = -12345.0f;
			Call p(0xE1CEBD1DD4CBAE05ull); p.Arg(Vec3{ x, y, z + 5.0f, 0 }).Arg(1).Arg((uint64_t)&out[0]);
			int pr = p.Run() ? p.Get<int>() : -1;
			h = out[0];
			if (s_logged < 6) { s_logged++; Log("[fun] water height at %.0f %.0f %.0f: GET_WATER_HEIGHT ret %d, probe ret %d z %.2f", x, y, z, ret, pr, h); }
			if (pr != 1) return false;
		} else if (s_logged < 6) { s_logged++; Log("[fun] water height at %.0f %.0f %.0f: %.2f (ret %d)", x, y, z, h, ret); }
		if (h == -12345.0f || h != h || h < -200.0f || h > 1000.0f) return false;
		*wz = h; return true;
	}

	uint8_t* s_ped = nullptr;
	uint8_t* s_car = nullptr;
	float s_px, s_py, s_pz, s_fx, s_fy, s_fz;
	float s_vx, s_vy, s_vz;
	float s_lastX, s_lastY, s_lastZ; uint64_t s_lastPosMs = 0; uint8_t* s_lastEnt = nullptr;
	uint8_t* s_cars[48]; int s_nCars = 0;
	uint8_t* s_peds[48]; int s_nPeds = 0;

	struct Track { uint32_t h; float x, y, z, vz, speed; };
	Track s_track[48];

	void ScanNearby(float r)
	{
		s_nCars = Gta6::FunNearby(2, s_px, s_py, s_pz, r, s_cars, 48);
		s_nPeds = Gta6::FunNearby(3, s_px, s_py, s_pz, r, s_peds, 48);
	}
	float Dist(uint8_t* e, float* ex, float* ey, float* ez)
	{
		Gta6::FunPos(e, ex, ey, ez);
		float dx = *ex - s_px, dy = *ey - s_py, dz = *ez - s_pz;
		return Sqrt(dx * dx + dy * dy + dz * dz);
	}

	void PushFrom(uint8_t* e, float ox, float oy, float oz, float strength, float up)
	{
		float ex, ey, ez;
		Gta6::FunPos(e, &ex, &ey, &ez);
		float dx = ex - ox, dy = ey - oy, dz = ez - oz;
		float d = Sqrt(dx * dx + dy * dy + dz * dz);
		if (d < 0.5f) { dx = 0; dy = 1; d = 1; }
		Gta6::FunSetVel(e, dx / d * strength, dy / d * strength, dz / d * strength * 0.3f + up);
	}
	uint32_t s_held = 0, s_prevHeld = 0;
	bool Pressed(uint32_t b) { return (s_held & b) && !(s_prevHeld & b); }
	bool Held(uint32_t b) { return (s_held & b) == b; }

	struct Best { const char* name; float value; bool higher; };
	Best s_best[] = { { "meteor_survival_s", 0, true }, { "stunt_jump", 0, true }, { "drift_combo", 0, true },
	                  { "zero_to_60_s", 0, false }, { "quarter_mile_s", 0, false }, { "race_s", 0, false }, { "hot_potato_s", 0, true } };
	enum { B_Meteor, B_Stunt, B_Drift, B_060, B_Quarter, B_Race, B_Potato, B_Count };
	bool s_bestLoaded = false;
	void LoadBests()
	{
		s_bestLoaded = true;
		int fd = sceKernelOpen("/data/GTA6Menu/minigames.txt", SCE_KERNEL_O_RDONLY, 0);
		if (fd < 0) return;
		char buf[1024] = {};
		sceKernelRead(fd, buf, sizeof(buf) - 1);
		sceKernelClose(fd);
		for (int i = 0; i < B_Count; i++) {
			const char* p = strstr(buf, s_best[i].name);
			if (p) s_best[i].value = (float)atof(p + strlen(s_best[i].name));
		}
	}
	void SaveBests()
	{
		int fd = sceKernelOpen("/data/GTA6Menu/minigames.txt", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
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
	bool PlayerDead()
	{
		if (!s_me.Valid()) return false;
		Call st(0x7B4746AD264EF619ull); st.Arg(s_me);
		return st.Run() && st.Get<int>() >= 5;
	}

	bool s_slamArmed = false;
	uint8_t* s_gunTarget = nullptr; uint32_t s_gunHandle = 0;
	uint64_t s_pushMs = 0, s_dashUntil = 0, s_noFallUntil = 0;
	bool s_slowOn = false;

	void StepSuperpowers(uint64_t now)
	{
		bool onFoot = !s_car;

		Gta6::FunNoFall(s_on[T_GroundSlam] || s_on[T_Flight] || s_on[T_LowGravity] || (s_noFallUntil && now < s_noFallUntil));

		if (Edge(T_GroundSlam)) NoFall(s_on[T_GroundSlam]);
		if (s_on[T_GroundSlam] && onFoot) {
			if (s_vz < -14.0f) s_slamArmed = true;
			else if (s_slamArmed && s_vz > -2.0f) {
				s_slamArmed = false;
				for (int i = 0; i < s_nPeds; i++) { float x, y, z; if (Dist(s_peds[i], &x, &y, &z) < 16) PushFrom(s_peds[i], s_px, s_py, s_pz, 20, 7); }
				for (int i = 0; i < s_nCars; i++) { float x, y, z; if (Dist(s_cars[i], &x, &y, &z) < 16) PushFrom(s_cars[i], s_px, s_py, s_pz, 18, 8); }
				Result("ground slam");
			}
		}

		Edge(T_ForcePush);
		static bool s_r3Down = false, s_r3Dirty = false;
		static uint64_t s_r3Ms = 0;
		bool r3 = (s_held & SCE_PAD_BUTTON_R3) != 0, r3Tap = false;
		if (r3 && !s_r3Down) { s_r3Down = true; s_r3Dirty = false; s_r3Ms = now; }
		if (r3 && (s_held & SCE_PAD_BUTTON_RIGHT)) s_r3Dirty = true;
		if (!r3 && s_r3Down) { s_r3Down = false; r3Tap = !s_r3Dirty && now - s_r3Ms < 500; }
		if (s_on[T_ForcePush] && r3Tap && now - s_pushMs > 800) {
			s_pushMs = now;
			int n = 0;
			for (int i = 0; i < s_nPeds; i++) { float x, y, z; if (Dist(s_peds[i], &x, &y, &z) < 18) { PushFrom(s_peds[i], s_px, s_py, s_pz, 22, 6); n++; } }
			for (int i = 0; i < s_nCars; i++) { float x, y, z; if (Dist(s_cars[i], &x, &y, &z) < 18) { PushFrom(s_cars[i], s_px, s_py, s_pz, 22, 6); n++; } }
			Result("force push: %d things", n);
		}

		if (Edge(T_GravityGun) && !s_on[T_GravityGun]) s_gunTarget = nullptr;
		float cfx = s_fx, cfy = s_fy, cfz = 0, cpx = s_px, cpy = s_py, cpz = s_pz + 1.5f;
		if (s_on[T_GravityGun] && onFoot) {
			const float* M = (const float*)(s_base + 0xD826970);
			float l = Sqrt(M[4] * M[4] + M[5] * M[5] + M[6] * M[6]);

			if (l > 0.5f && l < 1.5f && M[4] == M[4]) { cfx = M[4] / l; cfy = M[5] / l; cfz = M[6] / l; }
		}
		if (s_on[T_GravityGun] && onFoot) {
			if (Pressed(SCE_PAD_BUTTON_L2)) {
				float best = 0.85f; s_gunTarget = nullptr;

				for (int pass = 0; pass < 4 && !(pass == 2 && s_gunTarget); pass++) {
					if (pass == 2) best = 0.8f;
					uint8_t** arr = (pass & 1) ? s_peds : s_cars; int n = (pass & 1) ? s_nPeds : s_nCars;
					float ax = pass < 2 ? cfx : s_fx, ay = pass < 2 ? cfy : s_fy, az = pass < 2 ? cfz : 0;
					for (int i = 0; i < n; i++) {
						float x, y, z; float d = Dist(arr[i], &x, &y, &z);
						if (d < 2 || d > 35) continue;
						float rx = x - cpx, ry = y - cpy, rz = z + 0.5f - cpz, rl = Sqrt(rx * rx + ry * ry + rz * rz);
						if (rl < 0.1f) continue;
						float dot = (rx * ax + ry * ay + rz * az) / rl;
						if (dot > best) { best = dot; s_gunTarget = arr[i]; }
					}
				}
				s_gunHandle = Gta6::FunHandle(s_gunTarget);
				if (s_gunTarget) Result("gravity gun: grabbed");
			}
			if (s_gunTarget && Gta6::FunHandle(s_gunTarget) != s_gunHandle) s_gunTarget = nullptr;
			if (s_gunTarget && !(s_held & SCE_PAD_BUTTON_L2)) s_gunTarget = nullptr;
			if (s_gunTarget) {
				if (Pressed(SCE_PAD_BUTTON_R2)) {
					Gta6::FunSetVel(s_gunTarget, cfx * 55, cfy * 55, cfz * 55 + 3);
					s_gunTarget = nullptr;
					Result("gravity gun: thrown");
				} else {
					float tx, ty, tz;
					Gta6::FunPos(s_gunTarget, &tx, &ty, &tz);

					float hx = s_px + cfx * 8, hy = s_py + cfy * 8, hz = s_pz + 1.0f + cfz * 8;
					if (hz < s_pz - 1.0f) hz = s_pz - 1.0f;
					float vx = (hx - tx) * 6, vy = (hy - ty) * 6, vz = (hz - tz) * 6;
					float m = Sqrt(vx * vx + vy * vy + vz * vz);
					if (m > 35) { vx *= 35 / m; vy *= 35 / m; vz *= 35 / m; }
					Gta6::FunSetVel(s_gunTarget, vx, vy, vz);
				}
			}
		}

		if (Edge(T_Flight)) NoFall(s_on[T_Flight]);
		if (s_on[T_Flight] && onFoot && s_ped) {
			float vx = 0, vy = 0, vz = 0;
			if (s_held & SCE_PAD_BUTTON_R2) { vx = s_fx * 28; vy = s_fy * 28; }
			if (s_held & SCE_PAD_BUTTON_CROSS) vz = 14;
			if (s_held & SCE_PAD_BUTTON_CIRCLE) vz = -14;
			Gta6::FunSetVel(s_ped, vx, vy, vz);
		}

		if (Edge(T_LowGravity)) NoFall(s_on[T_LowGravity]);
		if ((s_on[T_LowGravity] || now < s_noFallUntil) && s_vz < -4.0f) Gta6::FunSetVel(s_car ? s_car : s_ped, s_vx, s_vy, -4.0f);

		Edge(T_BlackHole);
		if (s_on[T_BlackHole]) {
			float bx = s_px + s_fx * 25, by = s_py + s_fy * 25, bz = s_pz + 8;
			for (int pass = 0; pass < 2; pass++) {
				uint8_t** arr = pass ? s_peds : s_cars; int n = pass ? s_nPeds : s_nCars;
				for (int i = 0; i < n; i++) {
					float ex, ey, ez; Gta6::FunPos(arr[i], &ex, &ey, &ez);
					float dx = bx - ex, dy = by - ey, dz = bz - ez, d = Sqrt(dx * dx + dy * dy + dz * dz);
					if (d > 70) continue;
					float s = d < 4 ? 6 : (600 / d > 30 ? 30 : 600 / d);
					Gta6::FunSetVel(arr[i], dx / (d + 0.1f) * s + (d < 6 ? -dy : 0), dy / (d + 0.1f) * s + (d < 6 ? dx : 0), dz / (d + 0.1f) * s);
				}
			}
		}

		if (Edge(T_BulletTime) && !s_on[T_BulletTime] && s_slowOn) { TimeScale(1.0f); s_slowOn = false; }
		if (s_on[T_BulletTime]) {
			bool want = (s_held & SCE_PAD_BUTTON_L2) != 0;
			if (want != s_slowOn) { s_slowOn = want; TimeScale(want ? 0.35f : 1.0f); }
		}

		Edge(T_Dash);
		if (s_on[T_Dash] && onFoot && Pressed(SCE_PAD_BUTTON_L3)) s_dashUntil = now + 140;
		if (now < s_dashUntil && s_ped) Gta6::FunSetVel(s_ped, s_fx * 40, s_fy * 40, 1);

		Edge(T_HulkPunch);
		if (s_on[T_HulkPunch] && onFoot && Pressed(SCE_PAD_BUTTON_CIRCLE)) {
			uint8_t* best = nullptr; float bd = 5.0f;
			for (int i = 0; i < s_nPeds; i++) {
				float x, y, z; float d = Dist(s_peds[i], &x, &y, &z);
				if (d < bd && ((x - s_px) * s_fx + (y - s_py) * s_fy) > 0) { bd = d; best = s_peds[i]; }
			}
			if (best) { PushFrom(best, s_px, s_py, s_pz, 32, 9); Result("hulk punch"); }
		}
		if (s_noFallUntil && now > s_noFallUntil && !s_on[T_LowGravity] && !s_on[T_Flight] && !s_on[T_GroundSlam]) { s_noFallUntil = 0; NoFall(false); }
	}

	uint64_t s_meteorMs = 0, s_rainMs = 0, s_blastMs = 0, s_burstMs = 0;
	Track* TrackOf(uint8_t* e, bool* fresh)
	{
		uint32_t h = Gta6::FunHandle(e);
		int freeSlot = -1;
		for (int i = 0; i < 48; i++) { if (s_track[i].h == h) { *fresh = false; return &s_track[i]; } if (!s_track[i].h && freeSlot < 0) freeSlot = i; }
		if (freeSlot < 0) freeSlot = (int)(Rand01() * 47);
		s_track[freeSlot] = { h, 0, 0, 0, 0, 0 };
		*fresh = true;
		return &s_track[freeSlot];
	}
	bool WaypointPos(float* x, float* y)
	{
		uint64_t wp = *(volatile uint64_t*)(s_base + 0xAF92958);
		SceKernelVirtualQueryInfo info;
		if (!wp || sceKernelVirtualQuery((void*)wp, 0, &info, sizeof(info)) < 0 || !info.isCommitted) return false;
		if (*(volatile uint8_t*)(wp + 0x14A) != 0) return false;
		*x = *(volatile float*)(wp + 0xD0); *y = *(volatile float*)(wp + 0xD4);
		return *x != 0 || *y != 0;
	}
	void StepChaos(uint64_t now, float dt)
	{

		if (s_on[T_Meteors] && now - s_meteorMs > 350) {
			s_meteorMs = now;
			float a = RandIn(0, 6.2832f), r = RandIn(8, 45);
			static const int kTypes[] = { 0, 1, 2, 4, 5 };
			Boom(s_px + __builtin_cosf(a) * r, s_py + __builtin_sinf(a) * r, s_pz + RandIn(-1, 3), kTypes[(int)(Rand01() * 4.99f)], 1.0f, false, 0.3f);
		}

		if (s_on[T_CarRain] && now - s_rainMs > 2000) {
			s_rainMs = now;
			Gta6::FunSpawnCar(2 + (int)(Rand01() * (Gta6::FunCarModelCount() - 3)), s_px + RandIn(-20, 20), s_py + RandIn(-20, 20), s_pz + 30, 0, 0, -6);
		}

		if (s_on[T_Tornado]) {
			for (int pass = 0; pass < 2; pass++) {
				uint8_t** arr = pass ? s_peds : s_cars; int n = pass ? s_nPeds : s_nCars;
				for (int i = 0; i < n; i++) {
					float ex, ey, ez; Gta6::FunPos(arr[i], &ex, &ey, &ez);
					float rx = ex - s_px, ry = ey - s_py, r = Sqrt(rx * rx + ry * ry);
					if (r > 35 || r < 0.5f) continue;
					float up = ez > s_pz + 40 ? 0 : (r < 20 ? 8 : 2);
					Gta6::FunSetVel(arr[i], -ry / r * 16 - rx / r * 4, rx / r * 16 - ry / r * 4, up);
				}
			}
		}

		if (s_on[T_ImpactExplode] || s_on[T_Bounce]) {
			for (int i = 0; i < s_nCars; i++) {
				bool fresh;
				Track* t = TrackOf(s_cars[i], &fresh);
				float ex, ey, ez; Gta6::FunPos(s_cars[i], &ex, &ey, &ez);
				if (!fresh && dt > 0) {
					float vx = (ex - t->x) / dt, vy = (ey - t->y) / dt, vz = (ez - t->z) / dt;
					float sp = Sqrt(vx * vx + vy * vy + vz * vz);
					if (s_on[T_ImpactExplode] && t->speed > 14 && sp < 4) { Boom(ex, ey, ez, 7, 1.0f, false, 0.4f); Result("impact explosion"); }
					if (s_on[T_Bounce] && t->vz < -6 && vz > -1) Gta6::FunSetVel(s_cars[i], vx, vy, -t->vz * 0.8f);
					t->vz = vz; t->speed = sp;
				}
				t->x = ex; t->y = ey; t->z = ez;
			}
		}

		if (s_on[T_ZeroG] || s_on[T_GravityFlip]) {
			float lift = s_on[T_GravityFlip] ? 6.0f : 1.2f, top = s_on[T_GravityFlip] ? 50.0f : 12.0f, rad = s_on[T_GravityFlip] ? 40.0f : 30.0f;
			for (int pass = 0; pass < 2; pass++) {
				uint8_t** arr = pass ? s_peds : s_cars; int n = pass ? s_nPeds : s_nCars;
				for (int i = 0; i < n; i++) {
					float ex, ey, ez; if (Dist(arr[i], &ex, &ey, &ez) > rad) continue;
					Gta6::FunSetVel(arr[i], 0, 0, ez < s_pz + top ? lift : 0);
				}
			}
		}

		if (s_on[T_MaxTraffic]) {
			for (int i = 0; i < s_nCars; i++) {
				float fx, fy, fz; Gta6::FunFwd(s_cars[i], &fx, &fy, &fz);
				Gta6::FunSetVel(s_cars[i], fx * 35, fy * 35, fz * 35);
			}
		}

		if (s_on[T_WaypointBlast] && now - s_blastMs > 300) {
			s_blastMs = now;
			float wx, wy, gz;
			if (WaypointPos(&wx, &wy)) {
				float x = wx + RandIn(-15, 15), y = wy + RandIn(-15, 15);
				if (GroundZ(x, y, 500, &gz)) Boom(x, y, gz + 0.5f, 4, 1.0f, false, 0.2f);
			}
		}

		if (s_on[T_SkyBursts] && now - s_burstMs > 250) {
			s_burstMs = now;
			Boom(s_px + RandIn(-25, 25), s_py + RandIn(-25, 25), s_pz + RandIn(25, 45), (int)(Rand01() * 8.99f), 0.0f, false, 0.0f);
		}
	}

	uint32_t s_ghosted[48]; int s_nGhosted = 0;
	uint32_t s_disco[32]; int s_nDisco = 0; uint64_t s_discoMs = 0; int s_discoState = 1;
	uint64_t s_carGunMs = 0;
	uint32_t s_alphaCar = 0;
	void StepFun(uint64_t now)
	{

		if (Edge(T_GhostTraffic) && !s_on[T_GhostTraffic]) {
			for (int i = 0; i < s_nGhosted; i++) { uint8_t* c = Gta6::FunResolveCar(s_ghosted[i]); if (c) AlphaReset(c); }
			s_nGhosted = 0;
		}
		if (s_on[T_GhostTraffic]) {
			for (int i = 0; i < s_nCars && s_nGhosted < 48; i++) {
				uint32_t h = Gta6::FunHandle(s_cars[i]);
				bool done = false;
				for (int k = 0; k < s_nGhosted; k++) if (s_ghosted[k] == h) done = true;
				if (!done) { Alpha(s_cars[i], 80); s_ghosted[s_nGhosted++] = h; }
			}
		}

		Edge(T_CarGun);
		if (s_on[T_CarGun] && !s_car && (s_held & SCE_PAD_BUTTON_R2) && now - s_carGunMs > 700) {
			s_carGunMs = now;
			if (Gta6::FunSpawnCar(2 + (int)(Rand01() * (Gta6::FunCarModelCount() - 3)), s_px + s_fx * 6, s_py + s_fy * 6, s_pz + 1.5f, s_fx * 50, s_fy * 50, 3))
				Result("car gun: fire");
		}

		if (Edge(T_Disco) && !s_on[T_Disco]) {
			for (int i = 0; i < s_nDisco; i++) { uint8_t* c = Gta6::FunResolveCar(s_disco[i]); if (c) Lights(c, 0); }
			if (s_car) Lights(s_car, 0);
			s_nDisco = 0;
		}
		if (s_on[T_Disco] && now - s_discoMs > 180) {
			s_discoMs = now;
			s_discoState = s_discoState == 2 ? 1 : 2;
			if (s_car) Lights(s_car, s_discoState);
			for (int i = 0; i < s_nCars && i < 16; i++) {
				Lights(s_cars[i], s_discoState);
				uint32_t h = Gta6::FunHandle(s_cars[i]);
				bool known = false;
				for (int k = 0; k < s_nDisco; k++) if (s_disco[k] == h) known = true;
				if (!known && s_nDisco < 32) s_disco[s_nDisco++] = h;
			}
		}

		Edge(T_CarJump); Edge(T_RocketBoost); Edge(T_Magnet);
		if (s_car) {
			if (s_on[T_CarJump] && Pressed(SCE_PAD_BUTTON_L3)) Gta6::FunSetVel(s_car, s_vx, s_vy, s_vz + 9);
			if (s_on[T_RocketBoost] && Held(SCE_PAD_BUTTON_L2 | SCE_PAD_BUTTON_R2)) {
				float nx = s_vx + s_fx * 1.6f, ny = s_vy + s_fy * 1.6f, sp = Sqrt(nx * nx + ny * ny);
				if (sp < 80) Gta6::FunSetVel(s_car, nx, ny, s_vz);
			}
			if (s_on[T_Magnet]) for (int i = 0; i < s_nCars; i++) {
				float x, y, z; if (Dist(s_cars[i], &x, &y, &z) < 30) PushFrom(s_cars[i], s_px, s_py, s_pz, -12, 0);
			}
		}

		bool wantInv = s_on[T_InvisibleCar], wantGhost = s_on[T_GhostCar];
		uint32_t carH = Gta6::FunHandle(s_car);
		if ((Edge(T_InvisibleCar) | Edge(T_GhostCar)) || carH != s_alphaCar) {
			if (s_alphaCar && s_alphaCar != carH) { uint8_t* old = Gta6::FunResolveCar(s_alphaCar); if (old) AlphaReset(old); }
			s_alphaCar = carH;
			if (s_car) { if (wantInv) Alpha(s_car, 0); else if (wantGhost) Alpha(s_car, 110); else AlphaReset(s_car); }
		}
	}

	const uint32_t kWaterSet = 0x45C49D82u;
	const uint64_t kWxTypes = 0xD796A38, kWxCount = 0xD796A00, kSetMap = 0xD797188, kSetCount = 0xD797190;
	const uint64_t kWxSlots[3] = { 0xD796D10, 0xD796D14, 0xD796D4C };
	uint8_t s_waterBackup[0x60]; uint64_t s_waterRecs = 0; bool s_waterSaved = false, s_waterApplied = false;
	uint32_t s_wxSaved[256];
	uint64_t s_wxArr = 0;
	bool MemOk(uint64_t p, uint64_t len, bool write)
	{
		if (!p || (p & 3)) return false;
		SceKernelVirtualQueryInfo info;
		if (sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) < 0 || !info.isCommitted) return false;
		if ((uint64_t)info.start > p || (uint64_t)info.end < p + len) return false;
		if (!(info.protection & SCE_KERNEL_PROT_CPU_READ)) return false;
		return !write || (info.protection & SCE_KERNEL_PROT_CPU_WRITE);
	}
	uint64_t FindWaterRecords(bool logWhy)
	{
		uint64_t arr = *(volatile uint64_t*)(s_base + kSetMap);
		uint32_t n = *(volatile uint16_t*)(s_base + kSetCount);
		if (!arr || n == 0 || n >= 0x2000 || !MemOk(arr, 16ull * n, false)) {
			if (logWhy) Log("[fun] water: set map not ready (arr %llx n %u)", (unsigned long long)arr, n);
			return 0;
		}
		uint32_t lo = 0, hi = n;
		while (lo < hi) {
			uint32_t mid = (lo + hi) >> 1, k = *(const uint32_t*)(arr + 16ull * mid);
			if (k == kWaterSet) { lo = mid; break; }
			if (k < kWaterSet) lo = mid + 1; else hi = mid;
		}
		if (lo >= n || *(const uint32_t*)(arr + 16ull * lo) != kWaterSet) {
			if (logWhy) Log("[fun] water: set %08X not in the map (n %u, first %08X last %08X)", kWaterSet, n,
				*(const uint32_t*)arr, *(const uint32_t*)(arr + 16ull * (n - 1)));
			return 0;
		}
		uint64_t set = *(const uint64_t*)(arr + 16ull * lo + 8);
		if (!MemOk(set, 0x30, false)) { if (logWhy) Log("[fun] water: set ptr %llx unreadable", (unsigned long long)set); return 0; }
		uint32_t kind = *(const uint32_t*)(set + 4);
		uint64_t extra = *(const uint64_t*)(set + 0x28), recs = *(const uint64_t*)(set + 8);
		if (kind != 8 || extra != 0 || !MemOk(recs, 0x60, true)) {
			if (logWhy) Log("[fun] water: set %llx shape wrong (+4 %u, +0x28 %llx, rec %llx)", (unsigned long long)set, kind,
				(unsigned long long)extra, (unsigned long long)recs);
			return 0;
		}
		return recs;
	}
	void WaterRec(uint64_t d, int idx, uint32_t id, float v) { uint8_t* r = (uint8_t*)(d + 12 * idx); memcpy(r, &id, 4); memcpy(r + 4, &v, 4); memset(r + 8, 0, 4); }

	uint64_t WxTypes(uint32_t* count)
	{
		uint32_t n = *(volatile uint32_t*)(s_base + kWxCount);
		uint64_t arr = *(volatile uint64_t*)(s_base + kWxTypes);
		if (n == 0 || n > 0x100 || !MemOk(arr, 0x38ull * n, true)) return 0;
		*count = n; return arr;
	}
	void WxRedirect()
	{
		uint32_t n = 0; uint64_t arr = WxTypes(&n);
		if (!arr) return;
		if (arr != s_wxArr) { memset(s_wxSaved, 0, sizeof(s_wxSaved)); s_wxArr = arr; }
		for (int s = 0; s < 3; s++) {
			uint32_t idx = *(volatile uint32_t*)(s_base + kWxSlots[s]);
			if (idx >= n) continue;
			uint32_t* h = (uint32_t*)(arr + 0x38ull * idx + 0x20);
			if (*h == kWaterSet) continue;
			if (!s_wxSaved[idx]) s_wxSaved[idx] = *h;
			*h = kWaterSet;
		}
	}
	void WxRestore()
	{
		uint32_t n = 0; uint64_t arr = WxTypes(&n);
		if (arr && arr == s_wxArr)
			for (uint32_t i = 0; i < n; i++)
				if (s_wxSaved[i]) { uint32_t* h = (uint32_t*)(arr + 0x38ull * i + 0x20); if (*h == kWaterSet) *h = s_wxSaved[i]; }
		memset(s_wxSaved, 0, sizeof(s_wxSaved));
	}
	void StepWater()
	{
		bool any = s_on[T_FlatSea] || s_on[T_StormSea] || s_on[T_BloodWater] || s_on[T_ToxicWater];
		bool changed = Edge(T_FlatSea) | Edge(T_StormSea) | Edge(T_BloodWater) | Edge(T_ToxicWater);
		if (!changed) { if (any && s_waterApplied) WxRedirect(); return; }
		uint64_t recs = FindWaterRecords(true);
		if (s_waterSaved && recs != s_waterRecs) s_waterSaved = false;
		if (!any) {
			if (s_waterApplied) {
				WxRestore();
				if (recs && s_waterSaved) memcpy((void*)recs, s_waterBackup, 0x60);
				s_waterApplied = false;
			}
			Result("water: back to normal");
			return;
		}
		if (!recs) { Result("water: water settings set %08X not found (see log)", kWaterSet); return; }
		if (!s_waterSaved) { memcpy(s_waterBackup, (void*)recs, 0x60); s_waterSaved = true; s_waterRecs = recs; }

		static const float kNone[6] = { 0, 0, 0, 1, 1, 1 }, kBlood[6] = { 60, 0, 0, 1, 1, 1 }, kToxic[6] = { 20, 99, 22, 100, 199, 400 };
		const float* look = s_on[T_BloodWater] ? kBlood : s_on[T_ToxicWater] ? kToxic : nullptr;
		WaterRec(recs, 0, 0x504, look ? 1.0f : 0.0f);
		for (int i = 0; i < 6; i++) WaterRec(recs, 1 + i, 0x505 + i, (look ? look : kNone)[i]);
		if (s_on[T_FlatSea] || s_on[T_StormSea]) WaterRec(recs, 7, 0x4DA, s_on[T_FlatSea] ? 0.0f : 3.0f);
		else memcpy((void*)(recs + 0x54), (void*)recs, 12);
		WxRedirect();
		s_waterApplied = true;
		Log("[fun] water: recs %llx set (look %s, waves %s)", (unsigned long long)recs, look == kBlood ? "red" : look ? "green" : "game",
			s_on[T_FlatSea] ? "0.0" : s_on[T_StormSea] ? "3.0" : "game");
		Result("water: %s%s", s_on[T_FlatSea] ? "flat sea " : s_on[T_StormSea] ? "storm sea " : "",
			s_on[T_BloodWater] ? "blood red" : s_on[T_ToxicWater] ? "toxic green" : "");
	}

	float s_levelOrig = 0; bool s_levelSaved = false;
	void SetSeaOffset(float v) { Call c(0x0E6AB09603F21411ull); c.Arg(v); c.Run(); }
	void StepSeaLevel()
	{
		bool changed = Edge(T_RaiseWater) | Edge(T_LowerWater);
		if (!changed) return;
		float* cur = (float*)(s_base + 0xDC8B864);
		bool on = s_on[T_RaiseWater] || s_on[T_LowerWater];
		if (!on) {
			if (s_levelSaved) { SetSeaOffset(s_levelOrig); s_levelSaved = false; }
			Result("sea level: back to normal (%.1f)", *cur);
			return;
		}
		if (!s_levelSaved) { s_levelOrig = *cur; if (s_levelOrig != s_levelOrig) s_levelOrig = 0; s_levelSaved = true; }
		float off = s_on[T_RaiseWater] ? 5.0f : -5.0f;
		SetSeaOffset(s_levelOrig + off);
		Log("[fun] sea level: offset %.2f -> %.2f", s_levelOrig, *cur);
		Result("sea level: %+.0f m (now %.1f)", off, *cur);
	}

	bool s_wActive = false; float s_wSpeed = 0;
	bool WaterUnder(float x, float y, float z, float* wz)
	{
		static float out[4];
		out[0] = -12345.0f;
		Call p(0xE1CEBD1DD4CBAE05ull); p.Arg(Vec3{ x, y, z + 3.0f, 0 }).Arg(1).Arg((uint64_t)&out[0]);
		int pr = p.Run() ? p.Get<int>() : -1;
		if (pr == 2) return false;
		if (pr == 1 && out[0] == out[0] && out[0] > -200.0f && out[0] < 1000.0f) { *wz = out[0]; return true; }
		return WaterZ(x, y, z, wz);
	}
	void StepDriveOnWater(float dt)
	{
		if (Edge(T_DriveOnWater)) {
			if (!s_on[T_DriveOnWater]) s_wActive = false;
			Result(s_on[T_DriveOnWater] ? "drive on water: on (cars only - drive into the sea)" : "drive on water: off");
		}
		if (!s_on[T_DriveOnWater]) return;
		if (!s_car) { s_wActive = false; return; }
		float wz;
		const float lift = 0.6f;
		if (!WaterUnder(s_px, s_py, s_pz, &wz) || s_pz > wz + 3.0f || s_pz < wz - 4.0f) {
			if (s_wActive) { s_wActive = false; Log("[fun] drive on water: back on land"); }
			return;
		}
		float fl = Sqrt(s_fx * s_fx + s_fy * s_fy);
		if (fl < 0.2f) return;
		float fx = s_fx / fl, fy = s_fy / fl;
		if (!s_wActive) {
			s_wActive = true;
			s_wSpeed = s_vx * fx + s_vy * fy;
			Log("[fun] drive on water: on the water at %.0f %.0f (surface %.2f), %.0f mph", s_px, s_py, wz, s_wSpeed * 2.237f);
		}
		uint32_t tr = Input::Triggers();
		float l2 = (tr & 0xFF) / 255.0f, r2 = ((tr >> 8) & 0xFF) / 255.0f;
		if (s_held & SCE_PAD_BUTTON_R2) r2 = r2 > 0.6f ? r2 : 1.0f;
		if (s_held & SCE_PAD_BUTTON_L2) l2 = l2 > 0.6f ? l2 : 1.0f;
		uint32_t st = Input::Sticks();
		float lx = ((int)(st & 0xFF) - 128) / 128.0f;
		if (lx > -0.12f && lx < 0.12f) lx = 0;
		s_wSpeed += r2 * 9.0f * dt;
		if (l2 > 0.05f) s_wSpeed -= l2 * (s_wSpeed > 0.5f ? 14.0f : 5.0f) * dt;
		s_wSpeed -= s_wSpeed * 0.25f * dt;
		if (s_wSpeed > 50.0f) s_wSpeed = 50.0f;
		if (s_wSpeed < -8.0f) s_wSpeed = -8.0f;
		float vz = (wz + lift - s_pz) * 6.0f;
		if (vz > 4.0f) vz = 4.0f;
		if (vz < -4.0f) vz = -4.0f;
		Gta6::FunSetVel(s_car, fx * s_wSpeed, fy * s_wSpeed, vz);
		float sp = s_wSpeed < 0 ? -s_wSpeed : s_wSpeed, amt = sp / 6.0f;
		if (amt > 1.0f) amt = 1.0f;
		float yaw = -lx * 1.4f * amt * (s_wSpeed >= 0 ? 1.0f : -1.0f);
		Ref car = RefOf(s_car);
		if (car.Valid()) { Call av(0x6C024422F1CAC1EAull); av.Arg(car).Arg(Vec3{ 0, 0, yaw, 0 }).Run(); }
		const float* up = (const float*)(s_car + 0x60);
		if (up[2] < 0.97f) Heading(s_car, __builtin_atan2f(-fx, fy) * 57.2958f);
		char line[96]; snprintf(line, sizeof(line), "%.0f mph   R2 throttle   L2 brake / reverse", sp * 2.237f);
		HudDraw::SetGameText("DRIVE ON WATER", line);
	}

	uint64_t s_mgStart = 0;

	void StepMeteorSurvival(uint64_t now)
	{
		if (Edge(T_MeteorSurvival)) { s_mgStart = s_on[T_MeteorSurvival] ? now : 0; }
		if (!s_on[T_MeteorSurvival]) return;
		float t = (now - s_mgStart) / 1000.0f;
		static uint64_t s_ms = 0;
		uint64_t gap = (uint64_t)(t > 90 ? 120 : 600 - t * 5);
		if (now - s_ms > gap) {
			s_ms = now;
			float a = RandIn(0, 6.2832f), r = RandIn(6, 35);
			Boom(s_px + __builtin_cosf(a) * r, s_py + __builtin_sinf(a) * r, s_pz, 4, 1.0f, false, 0.3f);
		}
		char line[96];
		if (PlayerDead()) {
			bool rec = Record(B_Meteor, t);
			Result("meteor survival: %.1f s%s", t, rec ? " - NEW BEST" : "");
			s_on[T_MeteorSurvival] = false; s_was[T_MeteorSurvival] = false;
			return;
		}
		snprintf(line, sizeof(line), "Survived %.1f s   Best %.1f s", t, BestOf(B_Meteor));
		HudDraw::SetGameText("METEOR SURVIVAL", line);
	}

	float s_lastVz = 0, s_air = 0, s_jumpScore = 0, s_total = 0; int s_airTicks = 0, s_groundTicks = 0, s_flips = 0; bool s_inAir = false, s_upNeg = false;
	void StepStunt(float dt)
	{
		Edge(T_Stunt);
		if (!s_on[T_Stunt]) return;
		if (!s_car) { HudDraw::SetGameText("STUNTS", "Get in a car and jump something"); return; }
		float acc = dt > 0 ? (s_vz - s_lastVz) / dt : 0;
		s_lastVz = s_vz;
		bool falling = acc < -6.0f;
		if (falling) { s_airTicks++; s_groundTicks = 0; } else { s_groundTicks++; s_airTicks = 0; }
		const float* up = (const float*)(s_car + 0x60);
		bool upNeg = up[2] < 0;
		if (!s_inAir && s_airTicks >= 3) { s_inAir = true; s_air = 0; s_flips = 0; s_upNeg = upNeg; }
		if (s_inAir) {
			s_air += dt;
			if (upNeg != s_upNeg) { s_upNeg = upNeg; if (!upNeg) s_flips++; }
			if (s_groundTicks >= 3) {
				s_inAir = false;
				s_jumpScore = s_air * 100 + s_flips * 500;
				if (s_air > 0.4f) { s_total += s_jumpScore; bool rec = Record(B_Stunt, s_jumpScore); Result("stunt: %.1f s air, %d flips = %.0f%s", s_air, s_flips, s_jumpScore, rec ? " NEW BEST" : ""); }
			}
		}
		char line[110];
		snprintf(line, sizeof(line), "%s%.1f s air  %d flips   last %.0f  total %.0f  best %.0f", s_inAir ? "AIR " : "", s_air, s_flips, s_jumpScore, s_total, BestOf(B_Stunt));
		HudDraw::SetGameText("STUNT SCORE", line);
	}

	float s_combo = 0, s_driftTotal = 0, s_straightT = 0, s_lastSpeed = 0;
	void StepDrift(float dt)
	{
		Edge(T_Drift);
		if (!s_on[T_Drift]) return;
		if (!s_car) { HudDraw::SetGameText("DRIFT", "Get in a car"); return; }
		float sp = Sqrt(s_vx * s_vx + s_vy * s_vy), ang = 0;
		if (sp > 8) {
			float fl = Sqrt(s_fx * s_fx + s_fy * s_fy) + 1e-4f;
			float c = (s_fx * s_vx + s_fy * s_vy) / (fl * sp);
			if (c > 1) c = 1; if (c < -1) c = -1;
			ang = __builtin_acosf(c) * 57.2958f;
		}
		if (s_lastSpeed - sp > 8) { s_combo = 0; Result("drift: crashed - combo lost"); }
		s_lastSpeed = sp;
		if (ang >= 12 && ang <= 80) { s_combo += (ang - 10) * sp * dt * 2; s_straightT = 0; }
		else if (s_combo > 0 && (s_straightT += dt) > 1.2f) {
			s_driftTotal += s_combo;
			bool rec = Record(B_Drift, s_combo);
			Result("drift combo %.0f%s", s_combo, rec ? " NEW BEST" : "");
			s_combo = 0;
		}
		char line[110];
		snprintf(line, sizeof(line), "Combo %.0f   angle %.0f deg   total %.0f   best %.0f", s_combo, ang, s_driftTotal, BestOf(B_Drift));
		HudDraw::SetGameText("DRIFT", line);
	}

	int s_runState = 0; uint64_t s_runStart = 0; float s_runDist = 0, s_t60 = 0, s_tQ = 0;
	void StepSprint(uint64_t now, float dt)
	{
		if (Edge(T_Sprint060)) { s_runState = 0; }
		if (!s_on[T_Sprint060]) return;
		if (!s_car) { HudDraw::SetGameText("0-60 / QUARTER MILE", "Get in a car"); return; }
		float sp = Sqrt(s_vx * s_vx + s_vy * s_vy), mph = sp * 2.23694f;
		char line[110];
		if (s_runState == 0) { if (sp < 0.5f) s_runState = 1; snprintf(line, sizeof(line), "Stop the car to arm the timer"); }
		else if (s_runState == 1) {
			snprintf(line, sizeof(line), "Ready - go!   best 0-60 %.2f s  1/4 %.2f s", BestOf(B_060), BestOf(B_Quarter));
			if (sp > 0.5f) { s_runState = 2; s_runStart = now; s_runDist = 0; s_t60 = s_tQ = 0; }
		} else {
			float t = (now - s_runStart) / 1000.0f;
			s_runDist += sp * dt;
			if (!s_t60 && mph >= 60) { s_t60 = t; bool r = Record(B_060, t); Result("0-60 mph: %.2f s%s", t, r ? " NEW BEST" : ""); }
			if (!s_tQ && s_runDist >= 402.3f) { s_tQ = t; bool r = Record(B_Quarter, t); Result("quarter mile: %.2f s at %.0f mph%s", t, mph, r ? " NEW BEST" : ""); s_runState = 0; }
			snprintf(line, sizeof(line), "%.2f s  %.0f mph  %.0f m   0-60 %s", t, mph, s_runDist, s_t60 ? "done" : "...");
			if (t > 60) s_runState = 0;
		}
		HudDraw::SetGameText("0-60 / QUARTER MILE", line);
	}

	float s_cp[16][3]; int s_nCp = 0, s_cpNext = 0; uint64_t s_raceStart = 0; bool s_raceGo = false;
	void StepRace(uint64_t now)
	{
		if (Edge(T_Race)) { s_cpNext = 0; s_raceGo = false; }
		if (!s_on[T_Race]) return;
		char line[110];
		if (s_nCp < 2) { HudDraw::SetGameText("CHECKPOINT RACE", "Add at least 2 checkpoints first"); return; }
		if (!s_raceGo) {
			s_raceGo = true; s_raceStart = now; s_cpNext = 0;
		}
		float t = (now - s_raceStart) / 1000.0f;
		float dx = s_cp[s_cpNext][0] - s_px, dy = s_cp[s_cpNext][1] - s_py, dz = s_cp[s_cpNext][2] - s_pz, d = Sqrt(dx * dx + dy * dy + dz * dz);
		if (d < 10) {
			s_cpNext++;
			if (s_cpNext >= s_nCp) {
				bool rec = Record(B_Race, t);
				Result("race finished: %.2f s%s", t, rec ? " NEW BEST" : "");
				s_on[T_Race] = false; s_was[T_Race] = false;
				return;
			}
			Result("checkpoint %d/%d at %.2f s", s_cpNext, s_nCp, t);
		}
		snprintf(line, sizeof(line), "CP %d/%d   %.0f m   %.2f s   best %.2f s", s_cpNext + 1, s_nCp, d, t, BestOf(B_Race));
		HudDraw::SetGameText("CHECKPOINT RACE", line);
	}

	uint64_t s_potatoStart = 0, s_potatoSlow = 0;
	void StepHotPotato(uint64_t now)
	{
		if (Edge(T_HotPotato)) { s_potatoStart = now; s_potatoSlow = 0; }
		if (!s_on[T_HotPotato]) return;
		if (!s_car) { HudDraw::SetGameText("HOT POTATO", "Get in a car"); s_potatoStart = now; return; }
		float mph = Sqrt(s_vx * s_vx + s_vy * s_vy) * 2.23694f, t = (now - s_potatoStart) / 1000.0f;
		char line[110];
		if (t > 6 && mph < 40) {
			if (!s_potatoSlow) s_potatoSlow = now;
			float left = 3.0f - (now - s_potatoSlow) / 1000.0f;
			if (left <= 0) {
				Boom(s_px, s_py, s_pz, 7, 1.0f, false, 1.0f);
				bool rec = Record(B_Potato, t);
				Result("hot potato: lasted %.1f s%s", t, rec ? " NEW BEST" : "");
				s_on[T_HotPotato] = false; s_was[T_HotPotato] = false;
				return;
			}
			snprintf(line, sizeof(line), "SPEED UP!  %.0f mph   %.1f s left   lasted %.1f s", mph, left, t);
		} else {
			s_potatoSlow = 0;
			snprintf(line, sizeof(line), "%.0f mph   %.1f s   best %.1f s%s", mph, t, BestOf(B_Potato), t <= 6 ? "  (get above 40!)" : "");
		}
		HudDraw::SetGameText("HOT POTATO", line);
	}

	const int kChaosPool[] = { T_Meteors, T_Tornado, T_ZeroG, T_LowGravity, T_BlackHole, T_Bounce, T_MaxTraffic, T_GhostTraffic,
	                           T_Disco, T_SkyBursts, T_GravityFlip, T_ImpactExplode, T_CarRain };
	const char* const kChaosName[] = { "Meteor shower", "Tornado", "Zero gravity", "Moon gravity", "Black hole", "Bouncy cars",
	                                   "Traffic at full speed", "Ghost traffic", "Disco lights", "Fireworks", "Gravity flip",
	                                   "Explosive crashes", "Raining cars" };
	int s_chaosCur = -1; uint64_t s_chaosMs = 0;
	void StepChaosMode(uint64_t now)
	{
		if (Edge(T_Chaos) && !s_on[T_Chaos] && s_chaosCur >= 0) { s_on[kChaosPool[s_chaosCur]] = false; s_chaosCur = -1; }
		if (!s_on[T_Chaos]) return;
		const int n = sizeof(kChaosPool) / sizeof(kChaosPool[0]);
		if (s_chaosCur < 0 || now - s_chaosMs > 30000) {
			if (s_chaosCur >= 0) s_on[kChaosPool[s_chaosCur]] = false;
			int next = (int)(Rand01() * (n - 0.01f));
			if (next == s_chaosCur) next = (next + 1) % n;
			s_chaosCur = next; s_chaosMs = now;
			s_on[kChaosPool[s_chaosCur]] = true;
			Result("chaos: %s", kChaosName[s_chaosCur]);
		}
		char line[96];
		snprintf(line, sizeof(line), "%s   %d s", kChaosName[s_chaosCur], (int)((30000 - (now - s_chaosMs)) / 1000));
		HudDraw::SetGameText("CHAOS MODE", line);
	}

	void RunActions(uint64_t now)
	{
		uint32_t acts = s_actions.exchange(0);
		if (!acts) return;
		auto has = [&](int a) { return (acts >> a) & 1; };
		if (has(A_Kamikaze)) { Boom(s_px, s_py, s_pz, 4, 1.0f, false, 1.5f); Result("kamikaze"); }
		if (has(A_RagdollLaunch) && s_ped) { NoFall(true); s_noFallUntil = now + 12000; Gta6::FunSetVel(s_car ? s_car : s_ped, s_fx * 15, s_fy * 15, 30); Result("launched (no landing damage for 12 s)"); }
		if (has(A_LaunchNpc)) {
			uint8_t* best = nullptr; float bd = 30;
			for (int i = 0; i < s_nPeds; i++) { float x, y, z; float d = Dist(s_peds[i], &x, &y, &z); if (d < bd) { bd = d; best = s_peds[i]; } }
			if (best) { PushFrom(best, s_px, s_py, s_pz, 8, 25); Result("launched the nearest person"); } else Result("nobody near");
		}
		if (has(A_PedsToSky)) { for (int i = 0; i < s_nPeds; i++) Gta6::FunSetVel(s_peds[i], 0, 0, 30); Result("%d people into the sky", s_nPeds); }
		if (has(A_CarsJump)) { int n = 0; for (int i = 0; i < s_nCars; i++) { float x, y, z; if (Dist(s_cars[i], &x, &y, &z) < 40) { Gta6::FunSetVel(s_cars[i], 0, 0, 12); n++; } } Result("%d cars jumped", n); }
		if (has(A_TrafficLaunch)) { for (int i = 0; i < s_nCars; i++) Gta6::FunSetVel(s_cars[i], 0, 0, 25); Result("%d cars launched", s_nCars); }
		if (has(A_PedsFire)) {
			int n = 0;
			for (int i = 0; i < s_nPeds && n < 12; i++) {
				float x, y, z; if (Dist(s_peds[i], &x, &y, &z) > 25) continue;
				Ref r = RefOf(s_peds[i]); if (!r.Valid()) continue;
				Call c(0x5BB297DD3B238BE7ull); c.Arg(r).Arg(1.0f).Arg(0).Arg(0).Run();
				n++;
			}
			Result("%d people set on fire", n);
		}
		if (has(A_KillEngines)) {
			int n = 0;
			for (int i = 0; i < s_nCars && n < 16; i++) {
				Ref r = RefOf(s_cars[i]); if (!r.Valid()) continue;
				Call c(0x74B9AB107423A466ull); c.Arg(r).Arg(0.0f).Run();
				n++;
			}
			Result("%d engines killed", n);
		}
		if (has(A_Instant180) && s_car) {
			float h = __builtin_atan2f(-s_fx, s_fy) * 57.2958f;
			Heading(s_car, h + 180.0f);
			Gta6::FunSetVel(s_car, -s_vx, -s_vy, s_vz);
			Result("instant 180");
		}
		if (has(A_SkyDrop)) {
			uint8_t* e = s_car ? s_car : s_ped;
			if (e) { Gta6::FunSetPos(e, s_px, s_py, s_pz + 150); NoFall(true); s_noFallUntil = now + 30000; Result("sky drop: 150 m up, slow fall for 30 s"); }
		}
		if (has(A_AddCheckpoint)) {
			if (s_nCp < 16) { s_cp[s_nCp][0] = s_px; s_cp[s_nCp][1] = s_py; s_cp[s_nCp][2] = s_pz; s_nCp++; Result("checkpoint %d added", s_nCp); }
			else Result("16 checkpoints max");
		}
		if (has(A_ClearCheckpoints)) { s_nCp = 0; Result("checkpoints cleared"); }
	}

	bool NeedScan()
	{
		static const int kNeed[] = { T_GroundSlam, T_ForcePush, T_GravityGun, T_BlackHole, T_HulkPunch, T_Tornado, T_ImpactExplode, T_Bounce,
		                             T_ZeroG, T_MaxTraffic, T_GravityFlip, T_GhostTraffic, T_Disco, T_Magnet };
		for (int t : kNeed) if (s_on[t]) return true;
		return s_actions.load() != 0;
	}

	void Tick()
	{
		uint64_t now = NowMs();
		float dt = s_lastMs ? (now - s_lastMs) / 1000.0f : 0.016f;
		if (dt > 0.2f) dt = 0.2f;
		if (dt < 0.001f) return;
		s_lastMs = now;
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
		static uint64_t s_scanMs = 0;
		if (NeedScan() && now - s_scanMs >= 33) { s_scanMs = now; ScanNearby(80.0f); }
		else if (!NeedScan()) { s_nCars = s_nPeds = 0; }
		RunActions(now);
		StepChaosMode(now);
		StepSuperpowers(now);
		StepChaos(now, dt);
		StepFun(now);
		StepWater();
		StepSeaLevel();
		StepDriveOnWater(dt);
		StepMeteorSurvival(now);
		StepStunt(dt);
		StepDrift(dt);
		StepSprint(now, dt);
		StepRace(now);
		StepHotPotato(now);
	}
}

static int RainbowGroup()
{
	static const char* kPref[][2] = { { "paint1", "colour" }, { "paint1", "color" }, { "paint1", "premix" }, { "colour", "" }, { "color", "" }, { "paint", "" } };
	int ng = Gta6::CarGroupCount();
	for (auto& pr : kPref) {
		for (int g = 0; g < ng; g++) {
			const char* n = Gta6::CarGroupName(g);
			char low[64]; int i = 0;
			for (; n && n[i] && i < 63; i++) low[i] = (n[i] >= 'A' && n[i] <= 'Z') ? n[i] + 32 : n[i];
			low[i] = 0;
			if (strstr(low, pr[0]) && (!pr[1][0] || strstr(low, pr[1])) && Gta6::CarGroupSize(g) > 0) return g;
		}
	}
	return -1;
}

void MenuTick()
{
	static uint64_t s_ms = 0, s_loadMs = 0;
	static int s_k = 0, s_last = -1, s_grpLogged = -2;
	static bool s_was = false;
	if (!s_on[T_Rainbow]) {
		if (s_was) { s_was = false; s_last = -1; Log("[fun] rainbow: off"); }
		return;
	}
	if (!s_was) { s_was = true; s_grpLogged = -2; Log("[fun] rainbow: on"); }
	if (!Gta6::InVehicle()) return;
	Gta6::SetCarOptionsActive();
	uint64_t now = NowMs();
	if (now - s_ms < 2600) return;
	s_ms = now;
	if (!Gta6::CarTokenCount()) {
		s_last = -1;
		if (!s_loadMs || now - s_loadMs > 4000) { s_loadMs = now; Gta6::Queue(Gta6::Op::CarTokensLoad, 1); Log("[fun] rainbow: loading this car's options"); }
		return;
	}
	int grp = RainbowGroup();
	if (grp != s_grpLogged) {
		s_grpLogged = grp;
		if (grp < 0) Log("[fun] rainbow: no paint group on this car (%d groups)", Gta6::CarGroupCount());
		else Log("[fun] rainbow: using group '%s' (%d colours)", Gta6::CarGroupName(grp), Gta6::CarGroupSize(grp));
	}
	if (grp < 0) { Result("rainbow: this car has no paint options"); return; }
	int idx = Gta6::CarGroupFirst(grp) + (s_k++ % Gta6::CarGroupSize(grp));

	Gta6::Queue(Gta6::Op::CarTokenApply, idx | (1 << 16));
	s_last = idx;
}

void Init(uint64_t ebootBase) { s_base = ebootBase; ScriptHook::AddTick(Tick); }
bool* Switch(int t) { return (t >= 0 && t < T_Count) ? &s_on[t] : &s_on[0]; }
void Do(int a) { if (a >= 0 && a < A_Count) s_actions.fetch_or(1u << a); }
const char* Status() { return s_status; }
}
