#include "Lab3.h"
#include "Features.h"
#include "Gta6.h"
#include "Gta6More.h"
#include "Input.h"
#include "Log.h"
#include "Menu.h"
#include "NativeInvoker.h"
#include "ScriptHook.h"
#include "Lab4.h"
#include <kernel.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <atomic>

namespace Lab3 {
uint64_t s_modelReq = 0;
namespace {
	using NativeInvoker::Call;
	using NativeInvoker::Ref;
	using NativeInvoker::Vec3;

	uint64_t s_base = 0;
	char s_status[96] = "";
	bool s_on[T_Count] = {}, s_was[T_Count] = {};
	int s_val[S_Count] = {};
	struct Req { int op; int arg; };
	Req s_ring[32];
	std::atomic<uint32_t> s_head{0}, s_tail{0};
	uint64_t s_frame = 0, s_lastMs = 0;
	float s_dt = 1.0f / 30.0f;

	const uint32_t kPadL3 = 0x0002, kPadR3 = 0x0004, kPadL2 = 0x0100, kPadR2 = 0x0200, kPadL1 = 0x0400, kPadR1 = 0x0800,
		kPadTriangle = 0x1000, kPadCircle = 0x2000, kPadCross = 0x4000, kPadSquare = 0x8000;

	void Result(const char* fmt, ...)
	{
		va_list ap;
		va_start(ap, fmt);
		vsnprintf(s_status, sizeof(s_status), fmt, ap);
		va_end(ap);
		Log("[lab3] %s", s_status);
	}
	uint64_t NowMs() { return sceKernelGetProcessTime() / 1000; }
	bool Readable(uint64_t p, uint64_t n)
	{
		SceKernelVirtualQueryInfo info;
		return p && sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) >= 0 && info.isCommitted &&
			(info.protection & SCE_KERNEL_PROT_CPU_READ) && (uint64_t)info.end >= p + n;
	}
	bool Writable(uint64_t p, uint64_t n)
	{
		SceKernelVirtualQueryInfo info;
		return p && sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) >= 0 && info.isCommitted &&
			(info.protection & SCE_KERNEL_PROT_CPU_WRITE) && (uint64_t)info.end >= p + n;
	}
	bool Same(const Ref& a, const Ref& b) { return a.lo == b.lo && a.hi == b.hi; }
	float Clamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }
	template <typename T> T Fn(uint64_t staticAddr) { return (T)(s_base + staticAddr); }

	uint32_t Joaat(const char* s)
	{
		uint32_t h = 0;
		for (; *s; s++) {
			uint8_t c = (uint8_t)*s;
			if (c >= 'A' && c <= 'Z') c += 0x20;
			h += c; h += h << 10; h ^= h >> 6;
		}
		h += h << 3; h ^= h >> 11; h += h << 15;
		return h;
	}

	Ref Ped() { Call c(0x6471F11FF69D8A77ull); return c.Run() ? c.Get<Ref>() : Ref{}; }
	Ref Veh(const Ref& ped) { Call c(0xE5D157829F6B52FEull); c.Arg(ped).Arg(0); return c.Run() ? c.Get<Ref>() : Ref{}; }
	Vec3 Coords(const Ref& e) { Call c(0x6C660BB25792A0F9ull); c.Arg(e).Arg(1); c.Run(); return c.Get<Vec3>(); }
	void SetVel(const Ref& e, const Vec3& v) { Call c(0x91692E90E3664484ull); c.Arg(e).Arg(Vec3{ v.x, v.y, v.z, 0 }).Run(); }
	Vec3 GetVel(const Ref& e) { Call c(0x95BE623A0D24F67Eull); c.Arg(e).Arg(0); c.Run(); return c.Get<Vec3>(); }
	void SetAngVel(const Ref& e, const Vec3& a) { Call c(0x6C024422F1CAC1EAull); c.Arg(e).Arg(a).Run(); }
	float HeightAboveGround(const Ref& e) { Call c(0x5F709C16F2C4A451ull); c.Arg(e).Arg(0); return c.Run() ? c.Get<float>() : 99.0f; }
	void Collision(const Ref& e, bool on) { Call c(0xB7EC78A51FA7F137ull); c.Arg(e).Arg(on).Arg(0).Run(); }
	void VehRebuild(const Ref& v) { Call c(0x588ADBCC60B33179ull); c.Arg(v).Arg(1).Run(); }
	void RecipeAdd(const Ref& v, uint32_t h) { Call c(0xF8D9720AB9633C40ull); c.Arg(v).Arg((int)h).Run(); }
	void RecipeRemove(const Ref& v, uint32_t h) { Call c(0xBAF45734DD937C4Eull); c.Arg(v).Arg((int)h).Run(); }
	bool IsDriver(const Ref& ped) { Call c(0xDDD5FF1AB18934A8ull); c.Arg(ped); return c.Run() && c.Get<int>() == -1; }

	uint32_t Pad() { return Menu::IsOpen() ? 0 : Input::LiveButtons(); }
	void Stick(float* lx, float* ly, float dead)
	{
		uint32_t s = Input::Sticks();
		float x = ((int)(s & 0xFF) - 128) / 127.0f, y = ((int)((s >> 8) & 0xFF) - 128) / 127.0f;
		*lx = fabsf(x) < dead ? 0 : x; *ly = fabsf(y) < dead ? 0 : y;
		if (Menu::IsOpen()) *lx = *ly = 0;
	}

	struct Fly { Ref car; bool air, glide, r1; float sinceR1; uint64_t logMs; } s_fly = {};
	void FlyStop(const char* why)
	{
		if (s_fly.car.Valid()) { VehRebuild(s_fly.car); Log("[lab3] flying car off (%s)", why); }
		s_fly = {};
	}
	void FlyStep(const Ref& ped, const Ref& veh)
	{
		if (!s_on[T_FlyCar] || !veh.Valid()) { if (s_fly.car.Valid() || s_fly.air) FlyStop(!s_on[T_FlyCar] ? "switch" : "left the car"); return; }
		if (!Same(veh, s_fly.car)) { s_fly = {}; s_fly.car = veh; Collision(veh, true); Result("flying car: R1 lifts off"); }
		uint8_t* e = Gta6::FunCar();
		if (!e || !Readable((uint64_t)e + 0x40, 0x30)) return;
		const float* rgt = (const float*)(e + 0x40);
		const float* fwd = (const float*)(e + 0x50);
		uint32_t b = Pad();
		float r1 = (b & kPadR1) ? 1.0f : 0.0f, l1 = (b & kPadL1) ? 1.0f : 0.0f;
		float throttle = ((b & kPadR2) ? 1.0f : 0.0f) - ((b & kPadL2) ? 1.0f : 0.0f);
		float sx, sy; Stick(&sx, &sy, 0.12f);
		float dt = s_dt;

		bool r1Down = (b & kPadR1) != 0;
		if (r1Down && !s_fly.r1) { s_fly.glide = s_fly.air && !s_fly.glide && s_fly.sinceR1 < 0.35f; s_fly.sinceR1 = 0; }
		s_fly.sinceR1 += dt;
		s_fly.r1 = r1Down;
		float vert = s_fly.glide ? -l1 : r1 - l1;
		if (!s_fly.air && vert <= 0) return;
		float h = HeightAboveGround(veh);
		Vec3 v = GetVel(veh);
		if (s_fly.air) {
			if (vert < 0 && h < 0.8f && v.z < 0.5f) { s_fly.air = s_fly.glide = false; VehRebuild(veh); Result("flying car: landed (%d cm)", (int)(h * 100)); return; }
		} else { s_fly.air = true; Result("flying car: lift off (%d cm)", (int)(h * 100)); }

		{
			uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(0x174910)(*(uint32_t*)(e + 0x9C));
			if (comp && Writable((uint64_t)comp + 0x438, 4)) *(volatile uint32_t*)(comp + 0x438) = 0;
		}
		float vel[3] = { v.x, v.y, v.z };
		if (throttle > 0) for (int i = 0; i < 3; i++) vel[i] += fwd[i] * 14.0f * dt;
		else if (throttle < 0) {
			float s = vel[0] * fwd[0] + vel[1] * fwd[1] + vel[2] * fwd[2];
			float a = s > 1.0f ? -20.0f : s > -12.0f ? -6.0f : 0.0f;
			for (int i = 0; i < 3; i++) vel[i] += fwd[i] * a * dt;
		} else for (int i = 0; i < 2; i++) vel[i] += vel[i] * -0.25f * dt;
		vel[2] += 12.0f * vert * dt;
		if (s_fly.glide && vert == 0) vel[2] += (-4.0f - vel[2]) * fminf(1.0f, 2.0f * dt);
		else if (vert == 0) vel[2] += vel[2] * dt * (throttle != 0 ? -0.5f : -1.5f);

		float fl = sqrtf(fwd[0] * fwd[0] + fwd[1] * fwd[1]);
		if (fl > 0.1f) {
			float fx = fwd[0] / fl, fy = fwd[1] / fl, along = vel[0] * fx + vel[1] * fy, k = fminf(1.0f, 2.5f * dt);
			vel[0] -= (vel[0] - fx * along) * k; vel[1] -= (vel[1] - fy * along) * k;
		}
		float sp = sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]), top = (float)s_val[S_FlyTop] / 3.6f;
		if (sp > top && sp > 0.01f) { float k = top / sp; for (int i = 0; i < 3; i++) vel[i] *= k; }
		SetVel(veh, Vec3{ vel[0], vel[1], vel[2], 0 });

		float pitch = (-0.35f * sy - fwd[2]) * 3.0f, roll = (0.45f * sx + rgt[2]) * 3.0f, yaw = -1.3f * sx;
		SetAngVel(veh, Vec3{ rgt[0] * pitch + fwd[0] * roll, rgt[1] * pitch + fwd[1] * roll, rgt[2] * pitch + fwd[2] * roll + yaw, 0 });
		uint64_t now = NowMs();
		if (now - s_fly.logMs > 1000) {
			s_fly.logMs = now;
			Log("[lab3] fly: speed %d cm/s max %d h %d vz %d glide %d", (int)(sp * 100), (int)(top * 100), (int)(h * 100), (int)(vel[2] * 100), (int)s_fly.glide);
		}
	}

	uint8_t* s_capInfo = nullptr; float s_capWas = 0;
	float* CapField(uint8_t* car)
	{
		if (!car || !Readable((uint64_t)car + 0x30, 0x10) || car[0x30] != 2) return nullptr;
		uint64_t info = *(uint64_t*)(car + 0x38);
		if ((info & 7) || info < 0x10000 || !Readable(info, 0x240)) return nullptr;
		if (*(uint64_t*)(info + 8) != info + 0x1D0) return nullptr;
		return (float*)(info + 0x1D0 + 0x64);
	}
	void CapRestore()
	{
		if (!s_capInfo) return;
		float* f = CapField(s_capInfo);
		if (f && *f == 1000.0f) *f = s_capWas;
		Log("[lab3] speed cap back: %d m/s", (int)s_capWas);
		s_capInfo = nullptr;
	}
	void SpeedCapStep(const Ref& veh)
	{
		uint8_t* car = veh.Valid() ? Gta6::FunCar() : nullptr;
		bool want = s_on[T_NoSpeedCap] || s_val[S_BoostKmh] > 0;
		if (s_capInfo && (!want || car != s_capInfo)) CapRestore();
		if (!want || !car) return;
		float* f = CapField(car);
		if (!f || !Writable((uint64_t)f, 4)) return;
		if (*f >= 100.0f && *f <= 300.0f) {
			if (!s_capInfo) { s_capInfo = car; s_capWas = *f; Result("speed cap lifted: was %d m/s", (int)*f); }
			*f = 1000.0f;
		}
	}

	void BoostStep(const Ref& veh)
	{
		int kmh = s_val[S_BoostKmh];
		if (kmh <= 0 || !veh.Valid() || !(Pad() & kPadR2) || (s_on[T_FlyCar] && s_fly.air)) return;
		uint8_t* e = Gta6::FunCar();
		if (!e || !Readable((uint64_t)e + 0x50, 0x10)) return;
		const float* fwd = (const float*)(e + 0x50);
		Vec3 v = GetVel(veh);
		float fs = v.x * fwd[0] + v.y * fwd[1] + v.z * fwd[2];
		if (fs * 3.6f >= (float)kmh) return;
		float a = 20.0f * s_dt;
		SetVel(veh, Vec3{ v.x + fwd[0] * a, v.y + fwd[1] * a, v.z + fwd[2] * a, 0 });
	}

	const char* const kStanceKind[6] = { "suspension", "wheel_camber", "wheel_spacing", "rim_size", "wheel_size", "wheel_width" };
	const int kStanceMin[6] = { -30, -10, -8, -15, -8, -6 }, kStanceMax[6] = { 30, 10, 30, 20, 15, 10 };
	const char* const kTint[13] = { "none", "red_01", "black_30", "black_50", "black_70", "black_90", "blue_01", "cyan_01",
		"green_01", "orange_01", "pink_01", "purple_01", "yellow_01" };

	const uint32_t kStanceSlot[20] = { 0xE6DE018F, 0x5DABD1FE, 0xD2BA6A19, 0x22102152, 0xF75A745A, 0x96C92330, 0x2709D15C,
		0x45331854, 0x7C20A488, 0x39D5E253, 0xC603838C, 0x8CBB1281, 0x70CC453C, 0x011A656D, 0xF58F0E57, 0xAFF34718,
		0x5B3D6626, 0x3E67C803, 0x1EAD7C99, 0x95786AEB };
	struct StanceRow { int applied; uint32_t ours, orig; bool origRead; uint64_t frame; } s_st[20] = {};
	Ref s_stCar{};
	uint64_t s_stReadyMs = 0;
	uint32_t StanceToken(int row, int v)
	{
		char name[96];
		if (row >= 18) {
			if (v < 1 || v > 13) return 0;
			snprintf(name, sizeof(name), "%s%s", row == 18 ? "light_tint_front_" : "light_tint_rear_", kTint[v - 1]);
			return Joaat(name);
		}
		int k = row / 3, side = row % 3, a = v < 0 ? -v : v;
		const char* dir = k == 0 ? (v < 0 ? "lower" : "raise") : (v < 0 ? "decrease" : "increase");
		bool noSep = row >= 15 && side != 0 && v >= 4;
		snprintf(name, sizeof(name), "cmn_statmod_%s%s%s%s%02d", kStanceKind[k], side == 0 ? "_" : side == 1 ? "_front_" : "_rear_",
			dir, noSep ? "" : "_", a);
		return Joaat(name);
	}
	void StanceStep(const Ref& veh)
	{
		if (!veh.Valid()) return;
		if (!Same(veh, s_stCar)) { memset(s_st, 0, sizeof(s_st)); s_stCar = veh; s_stReadyMs = 0; }
		bool any = false;
		for (int i = 0; i < 20; i++) any |= s_val[S_Stance0 + i] != 0 || s_st[i].applied != 0;
		if (!any) { s_stReadyMs = 0; return; }
		Gta6::SetCarOptionsActive();
		if (!s_stReadyMs) s_stReadyMs = NowMs() + 700;
		if (NowMs() < s_stReadyMs) return;
		for (int i = 0; i < 20; i++) {
			StanceRow& r = s_st[i];
			int v = s_val[S_Stance0 + i];
			if (v == r.applied || s_frame - r.frame < 8) continue;
			if (!r.origRead) { r.orig = Gta6::CarAppliedInSlot(kStanceSlot[i]); r.origRead = true; }
			uint32_t want = v ? StanceToken(i, v) : r.orig;
			uint32_t cur = r.ours ? r.ours : r.orig;
			if (cur && cur != want) RecipeRemove(veh, cur);
			if (want && want != cur) RecipeAdd(veh, want);
			VehRebuild(veh);
			Log("[lab3] stance %d %d: %08x -> %08x", i, v, cur, want);
			r.ours = v ? want : 0;
			r.applied = v;
			r.frame = s_frame;
			break;
		}
	}

	struct WeapRow { uint32_t weapon, item, ammo; };
	const WeapRow kWeap[111] = {
		{ 0x63701876, 0x62FDA717, 0x743D4F54 }, { 0x29EB8AE0, 0xDF1F5308, 0x743D4F54 }, { 0xB46F4EFE, 0xD5DC4865, 0x743D4F54 },
		{ 0x362C337E, 0xD5DC4865, 0x743D4F54 }, { 0x5875B5DC, 0x63573CFA, 0x743D4F54 }, { 0x58A6DAA2, 0x63573CFA, 0x743D4F54 },
		{ 0x9FCAD864, 0x20BEE50F, 0x743D4F54 }, { 0xA0F6D6A7, 0x809294A5, 0x743D4F54 }, { 0x63900E61, 0x02D20B5C, 0x64356159 },
		{ 0xB0942FB7, 0xF1C1575A, 0x64356159 }, { 0x796A1F2A, 0xA5DBC466, 0x64356159 }, { 0xA96D4140, 0xDF7BBA8C, 0x64356159 },
		{ 0x40C2BFB8, 0x904E93C4, 0x64356159 }, { 0x78F78BAD, 0x3841E9AE, 0x6C7D23B8 }, { 0x5EA6E528, 0xE0F3BAF0, 0x6C7D23B8 },
		{ 0x3B209582, 0x25C3E55B, 0x6C7D23B8 }, { 0x42A2194A, 0xE0C9BF6C, 0x6C7D23B8 }, { 0x9B877501, 0x2600A487, 0x6C7D23B8 },
		{ 0xEDDA1BF8, 0x2600A487, 0x6C7D23B8 }, { 0x241C85A2, 0x19849D5C, 0x6C7D23B8 }, { 0x817F229B, 0x1808B7E2, 0x6C7D23B8 },
		{ 0x73C0E6BD, 0x24690BAA, 0x90083D3B }, { 0xF238661C, 0x24690BAA, 0x90083D3B }, { 0x2E40179C, 0x6D9BB970, 0x90083D3B },
		{ 0xA4C51AAE, 0x78FC1023, 0x90083D3B }, { 0x218CBD7D, 0x6D9BB970, 0x90083D3B }, { 0x8A47693C, 0x69CBA836, 0x90083D3B },
		{ 0x62315124, 0xC619B3F6, 0x90083D3B }, { 0x6EE185AC, 0x77710C3E, 0x90083D3B }, { 0xDD26FA33, 0x77710C3E, 0x90083D3B },
		{ 0x3A7F4DE1, 0x3D2B5E55, 0x90083D3B }, { 0xF6A49C8C, 0x3D2B5E55, 0x90083D3B }, { 0xD20C3144, 0x2DC278D6, 0x0D05319F },
		{ 0x298D4E30, 0x90B5D44C, 0x0D05319F }, { 0x1CDD313E, 0x9FDF45FC, 0x0D05319F }, { 0x01B42DD9, 0x77CB0C4D, 0x0D05319F },
		{ 0x5DD5E66D, 0x77CB0C4D, 0x0D05319F }, { 0xB371B958, 0x99099ECD, 0x0D05319F }, { 0xE685E32F, 0xABAAB924, 0x7BCB8955 },
		{ 0xACBF3E81, 0x26CE0483, 0x7BCB8955 }, { 0xCF339C0D, 0x26CE0483, 0x7BCB8955 }, { 0x77080F3E, 0xDA6EA1DD, 0x7BCB8955 },
		{ 0x5694B416, 0x1EF1556B, 0x0FBFDA6F }, { 0xF6F083A9, 0xA1AF081F, 0x4C98087B }, { 0x2F824957, 0x681AF4EE, 0x4C98087B },
		{ 0x13A8DC79, 0x785B75A9, 0x4C98087B }, { 0x3DB03763, 0xFE6C6C73, 0x4C98087B }, { 0xC4E9D4ED, 0xFE6C6C73, 0x4C98087B },
		{ 0xD1882243, 0x65DCF7A5, 0x6AA1343F }, { 0xF2FB85F4, 0x13B12163, 0x6AA1343F }, { 0x9C7767FE, 0xC2053771, 0x785B097B },
		{ 0x7115D13A, 0xCCE1EA26, 0x57BD498F }, { 0x1FEF3CBD, 0x81F9D8A3, 0x96A68870 }, { 0x5DDF8E20, 0x81F9D8A3, 0x96A68870 },
		{ 0x9A605B86, 0x75086B75, 0x57BD498F }, { 0x82ACE2D4, 0x19CCE48B, 0x9AAA64AC }, { 0xC24E18BF, 0xE973717C, 0x2144350E },
		{ 0x517AB3F0, 0x7067E7A7, 0x5633F9D5 }, { 0x25EAE03C, 0xCF9294B8, 0xF84B15C2 }, { 0xA13BCF8E, 0x99099ECD, 0x0D05319F },
		{ 0x7F0243FE, 0xDF1F5308, 0x743D4F54 }, { 0xE33BF980, 0x69CBA836, 0x90083D3B }, { 0xCECD88AB, 0xBD241CA3, 0x171F0CF9 },
		{ 0xF591E1D5, 0x4B741DB7, 0x7EE6CAA1 }, { 0xA856495A, 0x9F870712, 0x00000000 }, { 0x29E48687, 0x9F870712, 0x00000000 },
		{ 0x304358ED, 0x42E64E68, 0x00000000 }, { 0xE9578D10, 0xA219CC0B, 0x00000000 }, { 0x8D6185FC, 0xDB21AC8C, 0x00000000 },
		{ 0x98E79C22, 0xDB21AC8C, 0x00000000 }, { 0xF59F9D17, 0xEE655336, 0x00000000 }, { 0xD5B28DE0, 0x00000000, 0x00000000 },
		{ 0x92B24A47, 0x00000000, 0x00000000 }, { 0x4969611C, 0xDB21AC8C, 0x00000000 }, { 0xD39BACD9, 0x0365E128, 0x00000000 },
		{ 0xEC26DA4A, 0xDB21AC8C, 0x00000000 }, { 0xBB98E9A9, 0xDCB2C88F, 0x00000000 }, { 0x1F1A340C, 0xDB21AC8C, 0x00000000 },
		{ 0x6B992EEE, 0xDB21AC8C, 0x00000000 }, { 0xED6E6008, 0x28950C71, 0x00000000 }, { 0x72E7B75C, 0x00000000, 0x00000000 },
		{ 0x2EDAFB4B, 0x00000000, 0x00000000 }, { 0xDC972F17, 0x00000000, 0x00000000 }, { 0x25DCBACC, 0x252AA32C, 0x00000000 },
		{ 0xFB1F3128, 0x00000000, 0x00000000 }, { 0x027DF103, 0xE5A93A13, 0x00000000 }, { 0x44B3E022, 0x00000000, 0x00000000 },
		{ 0xA17B7528, 0xDB21AC8C, 0x00000000 }, { 0x3DEF9F33, 0x69F8257C, 0x00000000 }, { 0xC64CC482, 0x00000000, 0x00000000 },
		{ 0x8A545EC9, 0xDB21AC8C, 0x00000000 }, { 0x6531E559, 0x00000000, 0x00000000 }, { 0x665A20B5, 0x2CB4FDBE, 0x00000000 },
		{ 0x0208AC5F, 0x0B7318B4, 0x6D3194F3 }, { 0xB77A8708, 0x056AB8BD, 0x00000000 }, { 0x300AEA9F, 0x056AB8BD, 0x00000000 },
		{ 0x2B14D923, 0x0B7318B4, 0x6D3194F3 }, { 0x9BFBEA47, 0x056AB8BD, 0x00000000 }, { 0x74FBF8D2, 0x0B7318B4, 0x6D3194F3 },
		{ 0x1D1EABBB, 0x0B7318B4, 0x6D3194F3 }, { 0x7B806ACE, 0x359273AB, 0x03B11851 }, { 0xC35C9BF1, 0xD5AC2328, 0x00000000 },
		{ 0x6D3C24F6, 0x0B7318B4, 0x6D3194F3 }, { 0x48281305, 0x19B78236, 0x00000000 }, { 0x9B1C613C, 0x39E0C0CD, 0x00000000 },
		{ 0xA6023444, 0xD0F2F2E7, 0x00000000 }, { 0xCCCA787D, 0xF71EAF88, 0x00000000 }, { 0xEBA4BBDE, 0xE7085172, 0x00000000 },
		{ 0xA2FB1CAE, 0x018F98F8, 0x7E2CAA45 }, { 0xA120AF7B, 0x39E0C0CD, 0x00000000 }, { 0xD17E2826, 0x0A79C7CC, 0x00000000 }
	};
	Ref Player() { Call c(0xDA47D31E9BE29968ull); return c.Run() ? c.Get<Ref>() : Ref{}; }
	int LifeState(const Ref& p) { Call c(0x7B4746AD264EF619ull); c.Arg(p); return c.Run() ? c.Get<int>() : 6; }
	bool HasWeapon(const Ref& ped, uint32_t h) { Call c(0x770BD74372134FD0ull); c.Arg(ped).Arg((uint64_t)h).Arg(0).Arg(0); return c.Run() && (c.Get<int>() & 1); }
	uint32_t s_weapOut[4];
	uint32_t CurrentWeapon(const Ref& ped)
	{
		s_weapOut[0] = 0;
		Call c(0x465FE2ABC5781BB4ull); c.Arg(ped).Arg((uint64_t)&s_weapOut[0]).Arg(0).Arg(0); c.Run();
		return s_weapOut[0];
	}
	bool Shooting(const Ref& ped) { Call c(0x32F80E5ECB9E97D7ull); c.Arg(ped); return c.Run() && c.Get<int>() != 0; }
	Ref RefOfPtr(uint8_t* e) { Ref r{}; if (e) Gta6::FunRef(e, &r.lo, &r.hi); return r; }

	const uint32_t kRecoilKeys[10] = { 0x588D49F4, 0x9B40CFEC, 0xB1466F77, 0xE9008DDD, 0x25E81695, 0xD6187DF6, 0xEC4B1C5E,
		0x82065DDF, 0xE1233CF9, 0x9C63898A };
	const uint32_t kSwayKey = 0xD4C691CB;
	uint8_t* TuneObj(uint32_t key)
	{
		uint64_t reg = *(volatile uint64_t*)(s_base + 0x8586260);
		if (!Readable(reg, 0x10)) return nullptr;
		int n = *(int32_t*)(reg + 4); if (n < 0) n = 0; if (n > 256) n = 256;
		uint64_t* tabs = *(uint64_t**)(reg + 8);
		if (!n || !Readable((uint64_t)tabs, 8ull * n)) return nullptr;
		for (int i = 0; i < n; i++) {
			uint64_t t = tabs[i];
			if (!Readable(t, 0x28)) continue;
			uint64_t buckets = *(uint64_t*)(t + 0x18); uint32_t nb = *(uint32_t*)(t + 0x20);
			if (!nb || !Readable(buckets, 8ull * nb)) continue;
			uint64_t node = *(uint64_t*)(buckets + 8ull * (key % nb));
			for (int guard = 0; guard < 256 && Readable(node, 0x18) && !(node & 7); guard++) {
				if (*(uint32_t*)node == key) {
					uint64_t v = *(uint64_t*)(node + 8);
					return Readable(v, 0x38) && *(uint32_t*)(v + 8) == key ? (uint8_t*)v : nullptr;
				}
				node = *(uint64_t*)(node + 0x10);
			}
		}
		return nullptr;
	}
	struct TuneSave { uint32_t key; uint16_t orig; bool sway; } s_tune[24]; int s_tuneN = 0;
	void TuneRemember(uint32_t key, bool sway)
	{
		if (!key) return;
		for (int i = 0; i < s_tuneN; i++) if (s_tune[i].key == key) return;
		if (s_tuneN >= 24) return;
		uint8_t* o = TuneObj(key);
		if (!o) return;
		s_tune[s_tuneN++] = { key, *(uint16_t*)(o + 0x30), sway };
	}
	uint32_t s_tuneWeapon = 0;
	void RecoilStep(const Ref& ped)
	{
		bool rec = s_on[T_NoRecoil], sw = s_on[T_NoSway];
		if (rec || sw) {
			for (int i = 0; i < 10 && rec; i++) TuneRemember(kRecoilKeys[i], false);
			if (sw) TuneRemember(kSwayKey, true);
			uint32_t w = rec ? CurrentWeapon(ped) : 0;
			if (w && w != s_tuneWeapon) {
				s_tuneWeapon = w;
				for (int i = 0; i < 111; i++) {
					if (kWeap[i].weapon != w || !kWeap[i].item) continue;
					uint8_t* def = Fn<uint8_t* (*)(uint32_t)>(0x1AD7BE0)(kWeap[i].item);
					uint64_t d = def && Readable((uint64_t)def, 0x30) ? *(uint64_t*)(def + 0x28) : 0;
					uint64_t sx = Readable(d, 0x18) ? *(uint64_t*)(d + 0x10) : 0;
					if (Readable(sx, 0x234) && *(uint32_t*)(sx + 8) == kWeap[i].item) {
						TuneRemember(*(uint32_t*)(sx + 0x22C), false);
						TuneRemember(*(uint32_t*)(sx + 0x230), false);
						Log("[lab3] no recoil: weapon %08x keys %08x %08x", w, *(uint32_t*)(sx + 0x22C), *(uint32_t*)(sx + 0x230));
					}
					break;
				}
			}
		}
		for (int i = s_tuneN - 1; i >= 0; i--) {
			uint8_t* o = TuneObj(s_tune[i].key);
			bool off = s_tune[i].sway ? sw : rec;
			if (o && Writable((uint64_t)o + 0x30, 2)) *(volatile uint16_t*)(o + 0x30) = off ? 0 : s_tune[i].orig;
			if (!off) { s_tune[i] = s_tune[--s_tuneN]; }
		}
		if (!rec) s_tuneWeapon = 0;
		if (s_was[T_NoRecoil] != rec || s_was[T_NoSway] != sw) Result("recoil %s, sway %s (%d entries)", rec ? "off" : "game", sw ? "off" : "game", s_tuneN);
	}

	bool IsPolice(uint64_t model)
	{
		const char* n = Features::ModelName(model);
		if (!n) return false;
		return strstr(n, "cop") || strstr(n, "police") || strstr(n, "sheriff") || strstr(n, "swat") || strstr(n, "trooper");
	}
	uint64_t PedModel(uint8_t* p)
	{
		uint8_t* arch = p && Readable((uint64_t)p, 0x28) ? *(uint8_t**)(p + 0x20) : nullptr;
		return arch && Readable((uint64_t)arch, 0x68) ? *(uint64_t*)(arch + 0x60) : 0;
	}
	Ref s_aimTarget{};

	bool CamForward(float* f);
	Vec3 AimOrigin(const Ref& ped)
	{
		Vec3 mp = Coords(ped);
		Vec3 c; { Call k(0x13D4BE90ACAD1FDAull); k.Run(); c = k.Get<Vec3>(); }
		float dx = c.x - mp.x, dy = c.y - mp.y, dz = c.z - mp.z;
		if (dx * dx + dy * dy + dz * dz < 25.0f * 25.0f && (c.x != 0.0f || c.y != 0.0f)) return c;
		float f[3] = { 0, 1, 0 };
		CamForward(f);
		return Vec3{ mp.x - f[0] * 4.0f, mp.y - f[1] * 4.0f, mp.z + 1.5f, 0 };
	}

	bool CamForward(float* f)
	{
		const float* cf = (const float*)(s_base + 0xD826980);
		if (Readable((uint64_t)cf, 12)) {
			float l = cf[0] * cf[0] + cf[1] * cf[1] + cf[2] * cf[2];
			if (l > 0.8f && l < 1.2f) { f[0] = cf[0]; f[1] = cf[1]; f[2] = cf[2]; return true; }
		}
		uint8_t* me = Gta6::FunPed();
		if (!me || !Readable((uint64_t)me + 0x50, 8)) return false;
		f[0] = *(float*)(me + 0x50); f[1] = *(float*)(me + 0x54); f[2] = 0;
		return true;
	}
	uint8_t* s_aimPtr = nullptr;
	bool PickTarget(const Ref& ped, bool nearestToMe, Ref* out, Vec3* at, float* distOut)
	{
		uint8_t* me = Gta6::FunPed();
		if (!me) return false;
		Vec3 cam = AimOrigin(ped);
		float cf[3];
		if (!CamForward(cf)) return false;
		Vec3 mp = Coords(ped);
		uint8_t* list[32];
		int n = Gta6::FunNearby(3, mp.x, mp.y, mp.z, 150.0f, list, 32);
		float best = -1e9f; bool found = false;
		for (int i = 0; i < n; i++) {
			if (list[i] == me) continue;
			Ref r = RefOfPtr(list[i]);
			if (!r.Valid() || LifeState(r) >= 5) continue;
			uint64_t m = PedModel(list[i]);
			if (!s_on[T_TargetAnimals] && m && Features::IsAnimalModel(m)) continue;
			if (!s_on[T_TargetPolice] && m && IsPolice(m)) continue;
			if (!s_on[T_TargetInVehicles] && Veh(r).Valid()) continue;
			Vec3 p = Coords(r);
			float mx = p.x - mp.x, my = p.y - mp.y, mz = p.z - mp.z;
			if (mx * mx + my * my + mz * mz > 150.0f * 150.0f) continue;
			p.z += s_val[S_AimAt] ? 0.2f : 0.65f;
			float dx = p.x - cam.x, dy = p.y - cam.y, dz = p.z - cam.z, d = sqrtf(dx * dx + dy * dy + dz * dz);
			if (d < 0.5f || d > 160.0f) continue;
			float dot = (dx * cf[0] + dy * cf[1] + dz * cf[2]) / d;
			if (dot < 0.77f) continue;
			float score = nearestToMe ? -d : dot;
			if (score > best) { best = score; *out = r; *at = p; *distOut = d; found = true; s_aimPtr = list[i]; }
		}
		return found;
	}
	uint64_t s_silentFrame = 0;
	void AimStep(const Ref& ped)
	{
		if (!s_on[T_Aimbot] && !s_on[T_SilentAim]) return;
		if (Veh(ped).Valid()) return;
		uint32_t b = Pad();
		Ref t; Vec3 at; float d;
		if (s_on[T_Aimbot] && (b & kPadL2) && PickTarget(ped, false, &t, &at, &d)) {
			uint8_t* me = Gta6::FunPed();
			Vec3 mp = Coords(ped);
			Vec3 cam = AimOrigin(ped);
			if (me && Readable((uint64_t)me + 0x50, 8)) {
				const float* f = (const float*)(me + 0x50);
				float yawT = atan2f(-(at.x - mp.x), at.y - mp.y), yawMe = atan2f(-f[0], f[1]), rel = yawT - yawMe;
				if (rel > 3.14159265f) rel -= 6.2831853f; else if (rel < -3.14159265f) rel += 6.2831853f;
				float hx = at.x - cam.x, hy = at.y - cam.y, pitch = atan2f(at.z - cam.z, sqrtf(hx * hx + hy * hy));
				Call c(0x19A22EB794602C16ull); c.Arg(Vec3{ rel, 0, pitch, 0 }).Run();
			}
			if (!Same(t, s_aimTarget)) { s_aimTarget = t; Log("[lab3] aimbot: target handle %08x (%d m)", Gta6::FunHandle(s_aimPtr), (int)d); }
		}

		if (s_on[T_SilentAim] && s_frame - s_silentFrame >= 8 && Shooting(ped) && PickTarget(ped, s_val[S_SilentMode] == 1, &t, &at, &d)) {
			s_silentFrame = s_frame;
			Vec3 mp = Coords(ped);
			float dx = at.x - mp.x, dy = at.y - mp.y, dz = at.z - mp.z, l = sqrtf(dx * dx + dy * dy + dz * dz);
			if (l > 1.5f) {
				Vec3 from{ at.x - dx / l * 1.2f, at.y - dy / l * 1.2f, at.z - dz / l * 1.2f, 0 };
				Call c(0x389F90D37989AB34ull);
				c.Arg(from).Arg(at).Arg(100).Arg(1).Arg((uint64_t)CurrentWeapon(ped)).Arg(ped).Arg(1).Arg(-1.0f).Arg(1).Run();
				Log("[lab3] aimbot: silent shot at ped %08x (%d m)", Gta6::FunHandle(s_aimPtr), (int)d);
			}
		}
	}

	void RemoveAllWeapons(const Ref& ped)
	{
		int taken = 0, ammo = 0;
		for (int i = 0; i < 111; i++) {
			if (kWeap[i].weapon == 0x63701876u) continue;
			if (HasWeapon(ped, kWeap[i].weapon)) {
				Call c(0xEE189281A02E1E0Full); c.Arg(ped).Arg((uint64_t)kWeap[i].weapon).Arg(0).Arg((uint64_t)0x3B8F078A).Run();
				taken++;
			}
		}
		for (int i = 0; i < 111; i++) {
			uint32_t a = kWeap[i].ammo;
			if (!a || a == 0x743D4F54u) continue;
			bool dup = false;
			for (int k = 0; k < i && !dup; k++) dup = kWeap[k].ammo == a;
			if (dup) continue;
			Call c(0xEE189281A02E1E0Full); c.Arg(ped).Arg((uint64_t)a).Arg(0).Arg((uint64_t)0x3B8F078A).Run();
			ammo++;
		}
		{ Call c(0xAB6883F352096D4Dull); c.Arg(ped).Arg((uint64_t)0x63701876u).Arg(1).Arg(0).Arg(0).Arg(0).Arg(0).Run(); }
		Result("weapons removed: %d weapons, %d ammo kinds set to 0", taken, ammo);
	}

	void CleanPlayer(const Ref& ped)
	{
		{ Call c(0x5A5BA7E8701DD98Aull); c.Arg(ped).Run(); }
		{ Call c(0x1033B5D5ADC38651ull); c.Arg(ped).Arg(0).Arg(0).Run(); }
		{ Call c(0x597BAD5A9A7A26AAull); c.Arg(ped).Run(); }
		{ Call c(0x255BC181638DF889ull); c.Arg(ped).Run(); }
		{ Call c(0xEBD9415696ACCF5Cull); c.Arg(ped).Run(); }
		Result("clean player: blood / dirt / damage / wetness cleared");
	}
	Ref s_sweatPed{};
	void SweatStep(const Ref& ped)
	{
		if (s_on[T_LockSweat]) {
			Call c(0xA69C82E0D84FBFA0ull); c.Arg(ped).Arg((float)s_val[S_Sweat] * 0.01f).Run();
			s_sweatPed = ped;
		} else if (s_sweatPed.Valid()) {
			Call c(0xA69C82E0D84FBFA0ull); c.Arg(s_sweatPed).Arg(-1.0f).Run();
			s_sweatPed = Ref{};
		}
	}

	Ref s_origPed{};
	bool ChangePlayerPed(const Ref& p) { Call c(0x0AB768C90340657Cull); c.Arg(0).Arg(p).Arg(0).Arg(0).Arg(0); return c.Run() && (c.Get<int>() & 1); }
	void Possess(const Ref& ped)
	{
		uint8_t* me = Gta6::FunPed();
		Vec3 p = Coords(ped);
		uint8_t* list[32];
		int n = Gta6::FunNearby(3, p.x, p.y, p.z, (float)s_val[S_PossessRadius], list, 32);
		float best = 1e9f; uint8_t* pick = nullptr;
		for (int i = 0; i < n; i++) {
			if (list[i] == me) continue;
			Ref r = RefOfPtr(list[i]);
			if (!r.Valid() || LifeState(r) >= 5) continue;
			Vec3 q = Coords(r);
			float d = (q.x - p.x) * (q.x - p.x) + (q.y - p.y) * (q.y - p.y) + (q.z - p.z) * (q.z - p.z);
			if (d < best) { best = d; pick = list[i]; }
		}
		if (!pick) { Result("possess: nobody within %d m", s_val[S_PossessRadius]); return; }
		Ref t = RefOfPtr(pick);
		if (!s_origPed.Valid()) s_origPed = ped;
		bool ok = ChangePlayerPed(t);
		Result("possess %08x (%d m): %s", Gta6::FunHandle(pick), (int)sqrtf(best), ok ? "ok" : "refused");
	}
	void ReturnToMe(const Ref& ped)
	{
		if (!s_origPed.Valid()) { Result("return: you are your own character"); return; }
		if (LifeState(s_origPed) >= 5) { Result("return: your body is dead"); s_origPed = Ref{}; return; }
		Vec3 here = Coords(ped);
		bool ok = ChangePlayerPed(s_origPed);
		if (ok) { Call c(0xA3DF0FC3F6E71CA9ull); c.Arg(s_origPed).Arg(Vec3{ here.x + 1.0f, here.y, here.z, 0 }).Arg(0).Arg(0).Arg(0).Arg(0).Run(); }
		Result("return to my character: %s", ok ? "ok" : "refused");
		if (ok) s_origPed = Ref{};
	}

	void OtherProtagonist(const Ref& ped)
	{
		static const uint64_t kProt[6] = { 0x6B13B6B43F959856ull, 0xFBF1DAE41545B75Dull, 0x20AFAA880C6C5FC3ull, 0x34DA6EC97E11C6EFull,
			0x571087F65819E55Cull, 0xCEA22599C1B86BADull };
		uint8_t* me = Gta6::FunPed();
		uint64_t mine = PedModel(me);
		Vec3 p = Coords(ped);
		uint8_t* list[32];
		int n = Gta6::FunNearby(3, p.x, p.y, p.z, 30.0f, list, 32);
		for (int i = 0; i < n; i++) {
			if (list[i] == me) continue;
			uint64_t m = PedModel(list[i]);
			bool prot = false;
			for (int k = 0; k < 6 && !prot; k++) prot = m == kProt[k];
			if (!prot || m == mine) continue;
			Ref t = RefOfPtr(list[i]);
			if (!s_origPed.Valid()) s_origPed = ped;
			bool ok = ChangePlayerPed(t);
			Result("other protagonist %s: %s", Features::ModelName(m) ? Features::ModelName(m) : "?", ok ? "you are them now" : "refused");
			return;
		}
		Result("Lucia / Jason must be next to you (30 m)");
	}

	uint32_t s_clones[8]; int s_cloneN = 0;
	void CloneMe()
	{
		uint8_t* me = Gta6::FunPed();
		if (!me) return;
		uint32_t h = Gta6More::ClonePedHandle(me);
		if (h == 0xFFFFFFFFu) { Result("clone failed"); return; }
		if (s_cloneN < 8) s_clones[s_cloneN++] = h;
		Result("clone %08x made (%d alive)", h, s_cloneN);
	}
	alignas(16) Ref s_delRef;

	void DeleteClones()
	{
		uint8_t* me = Gta6::FunPed();
		if (!me) return;
		uint64_t mine = PedModel(me);
		float x, y, z; Gta6::FunPos(me, &x, &y, &z);
		uint8_t* list[32];
		int n = Gta6::FunNearby(3, x, y, z, 60.0f, list, 32), del = 0;
		for (int i = 0; i < n; i++) {
			if (list[i] == me || !mine || PedModel(list[i]) != mine) continue;
			s_delRef = RefOfPtr(list[i]);
			Call c(0x066C9A3A33F10EBFull); c.Arg((uint64_t)&s_delRef).Run();
			del++;
		}
		Result("clones deleted: %d (peds of my model within 60 m)", del);
		s_cloneN = 0;
	}

	void ForcefieldStep(const Ref& ped)
	{
		int m = s_val[S_Forcefield];
		if (m <= 0 || (s_frame % 3)) return;
		uint8_t* me = Gta6::FunPed(); uint8_t* myCar = Gta6::FunCar();
		Vec3 p = Coords(ped);
		uint8_t* list[16];
		for (int type = 2; type <= 3; type++) {
			int n = Gta6::FunNearby(type, p.x, p.y, p.z, 8.0f, list, 16);
			for (int i = 0; i < n; i++) {
				if (list[i] == me || list[i] == myCar) continue;
				Ref r = RefOfPtr(list[i]);
				if (!r.Valid()) continue;
				Vec3 q = Coords(r);
				float dx = q.x - p.x, dy = q.y - p.y, l = sqrtf(dx * dx + dy * dy);
				if (l < 0.2f) { dx = 1; dy = 0; l = 1; }
				if (m & 1) SetVel(r, Vec3{ dx / l * 18.0f, dy / l * 18.0f, 4.0f, 0 });
				if ((m & 2) && (s_frame % 30) == 0) {
					Call c(0x9B2B2FE927B56E85ull); c.Arg(ped).Arg(q).Arg(type == 2 ? 7 : 2).Arg(1.0f).Arg(true).Arg(false).Arg(0.4f).Run();
				}
			}
		}
	}

	uint32_t s_keepOwned[111]; int s_keepN = 0; uint64_t s_keepModel = 0;
	void KeepWeaponsStep(const Ref& ped)
	{
		if (!s_on[T_KeepWeapons]) { s_keepN = 0; s_keepModel = 0; return; }
		uint64_t model = PedModel(Gta6::FunPed());
		if (!model) return;
		if (s_keepModel && model != s_keepModel) {
			int given = 0;
			for (int i = 0; i < s_keepN; i++) if (!HasWeapon(ped, s_keepOwned[i])) { Gta6::RequestGiveHash(s_keepOwned[i]); given++; }
			Result("keep weapons: model changed, %d of %d given back", given, s_keepN);
			s_keepModel = model;
			return;
		}
		s_keepModel = model;
		if (s_frame % 60) return;
		int n = 0;
		for (int i = 0; i < 111; i++) if (kWeap[i].weapon != 0x63701876u && HasWeapon(ped, kWeap[i].weapon)) s_keepOwned[n++] = kWeap[i].weapon;
		s_keepN = n;
	}

	int s_randOutfitWait = 0;
	void RandomOutfitStep()
	{
		if (s_randOutfitWait <= 0) return;
		if (--s_randOutfitWait % 15) return;
		int n = Gta6More::OutfitCount();
		if (n <= 0) { if (s_randOutfitWait <= 0) Result("random outfit: no outfit list for this character"); return; }
		int i = (int)((NowMs() * 2654435761u) % (uint64_t)n);
		Gta6More::RequestOutfit(i);
		Result("random outfit: %s", Gta6More::OutfitName(i));
		s_randOutfitWait = 0;
	}

	bool MineOrMe(uint8_t* e) { return e == Gta6::FunPed() || e == Gta6::FunCar(); }

	void CrazyTrafficStep(const Ref& ped)
	{
		if (!s_on[T_CrazyTraffic] || (s_frame % 10)) return;
		Vec3 p = Coords(ped);
		uint8_t* list[24];
		int n = Gta6::FunNearby(2, p.x, p.y, p.z, 150.0f, list, 24);
		for (int i = 0; i < n; i++) {
			if (MineOrMe(list[i]) || !Readable((uint64_t)list[i] + 0x50, 0x10)) continue;
			Ref r = RefOfPtr(list[i]);
			const float* f = (const float*)(list[i] + 0x50);
			Vec3 v = GetVel(r);
			float fs = v.x * f[0] + v.y * f[1] + v.z * f[2];
			if (fs < 3.0f || fs >= 50.0f) continue;
			SetVel(r, Vec3{ v.x + f[0] * 3.0f, v.y + f[1] * 3.0f, v.z, 0 });
		}
	}

	void MagnetStep(const Ref& ped)
	{
		if (!s_on[T_Magnet] || (s_frame % 2)) return;
		Vec3 p = Coords(ped);
		uint8_t* list[16];
		int n = Gta6::FunNearby(2, p.x, p.y, p.z, 30.0f, list, 16);
		for (int i = 0; i < n; i++) {
			if (MineOrMe(list[i])) continue;
			Ref r = RefOfPtr(list[i]);
			Vec3 q = Coords(r);
			float dx = p.x - q.x, dy = p.y - q.y, dz = p.z - q.z, d = sqrtf(dx * dx + dy * dy + dz * dz);
			if (d < 5.0f) continue;
			float sp = Clamp((d - 5.0f) * 1.2f, 1.0f, 25.0f);
			SetVel(r, Vec3{ dx / d * sp, dy / d * sp, dz / d * sp + 1.0f, 0 });
		}
	}

	uint32_t s_pinHit[16]; uint64_t s_pinFrame[16];
	void PinballStep(const Ref& ped)
	{
		if (!s_on[T_Pinball] || (s_frame % 2)) return;
		Vec3 p = Coords(ped);
		uint8_t* list[16];
		int n = Gta6::FunNearby(2, p.x, p.y, p.z, 6.0f, list, 16);
		for (int i = 0; i < n; i++) {
			if (MineOrMe(list[i])) continue;
			uint32_t h = Gta6::FunHandle(list[i]);
			int slot = (int)(h % 16);
			if (s_pinHit[slot] == h && s_frame - s_pinFrame[slot] < 30) continue;
			s_pinHit[slot] = h; s_pinFrame[slot] = s_frame;
			Ref r = RefOfPtr(list[i]);
			Vec3 q = Coords(r);
			float dx = q.x - p.x, dy = q.y - p.y, l = sqrtf(dx * dx + dy * dy);
			if (l < 0.2f) { dx = 1; dy = 0; l = 1; }
			SetVel(r, Vec3{ dx / l * 30.0f, dy / l * 30.0f, 8.0f, 0 });
			Log("[lab3] pinball: boing %08x", h);
		}
	}

	void LaunchEverything(const Ref& ped)
	{
		Vec3 p = Coords(ped);
		uint8_t* list[32];
		int total = 0;
		for (int type = 2; type <= 3; type++) {
			int n = Gta6::FunNearby(type, p.x, p.y, p.z, 60.0f, list, 32);
			for (int i = 0; i < n; i++) {
				if (MineOrMe(list[i])) continue;
				Ref r = RefOfPtr(list[i]);
				Vec3 v = GetVel(r);
				SetVel(r, Vec3{ v.x, v.y, 25.0f + (float)((Gta6::FunHandle(list[i]) * 2654435761u) >> 28), 0 });
				total++;
			}
		}
		if (!s_on[T_LaunchLoop]) Result("launched %d things into the sky", total);
	}

	void BlackHoleAimStep(const Ref& ped)
	{
		if (!s_on[T_BlackHoleAim]) return;
		const float* cf = (const float*)(s_base + 0xD826980);
		if (!Readable((uint64_t)cf, 12)) return;
		Vec3 cam = AimOrigin(ped);
		Vec3 c{ cam.x + cf[0] * 30.0f, cam.y + cf[1] * 30.0f, cam.z + cf[2] * 30.0f, 0 };
		float k = (float)(s_val[S_BlackHole] < 1 ? 1 : s_val[S_BlackHole]);
		uint8_t* list[24];
		for (int type = 2; type <= 3; type++) {
			int n = Gta6::FunNearby(type, c.x, c.y, c.z, 40.0f, list, 24);
			for (int i = 0; i < n; i++) {
				if (MineOrMe(list[i])) continue;
				Ref r = RefOfPtr(list[i]);
				Vec3 q = Coords(r);
				float dx = c.x - q.x, dy = c.y - q.y, dz = c.z - q.z, d = sqrtf(dx * dx + dy * dy + dz * dz);
				if (d < 1.0f) { SetVel(r, Vec3{ 0, 0, 0, 0 }); continue; }
				float sp = fminf(d * 0.6f * k, 6.0f * k);
				SetVel(r, Vec3{ dx / d * sp, dy / d * sp, dz / d * sp, 0 });
			}
		}
	}

	Ref s_fpCar{};
	void FirstPersonVehStep(const Ref& veh)
	{
		bool want = s_on[T_FirstPersonVeh] && veh.Valid();
		if (want && !Same(veh, s_fpCar)) {
			{ Call c(0xB7CB1BED799F158Eull); c.Run(); }
			Call c(0xF800DCFF50A3EC2Bull); c.Arg(1);
			bool ok = c.Run();
			Result("vehicle first person %s", ok ? "on" : "refused");
			s_fpCar = veh;
		} else if (!want && s_fpCar.Valid()) {
			Call c(0xF800DCFF50A3EC2Bull); c.Arg(0).Run();
			Log("[lab3] cam: vehicle view modes back");
			s_fpCar = Ref{};
		}
	}

	int s_menuTimeApplied = 0;
	void MenuTimeStep()
	{
		int want = (s_val[S_MenuTime] == 1 && Menu::IsOpen()) ? 1 : 0;
		if (want == s_menuTimeApplied && (!want || (s_frame % 30))) return;
		Call c(0xAF7AB7A9697D509Full); c.Arg(want ? 0.25f : 1.0f).Run();
		s_menuTimeApplied = want;
	}

	struct ModelJob { int st; uint64_t model; int frames; Ref oldPed, newPed; uint32_t known[16]; int knownN; uint32_t weap[111]; int weapN; Vec3 pos; bool factory; alignas(16) uint8_t look[16]; } s_mj = {};
	void ModelReq(uint64_t m) { Call c(0x9DB903CF05D701C5ull); c.Arg(m).Arg(0).Run(); }
	bool ModelBool(uint64_t h, uint64_t m) { Call c(h); c.Arg(m).Arg(0); return c.Run() && (c.Get<int>() & 1); }
	void ModelStart(const Ref& ped, uint64_t m)
	{
		if (s_mj.st) { Result("model: a change is still running"); return; }
		if (!ModelBool(0xF848F103C6D37271ull, m)) { Result("model %016llx: not a model in this game", (unsigned long long)m); return; }

		if (!ModelBool(0x292E82253C0F6216ull, m)) Log("[lab3] model %016llx: IS_MODEL_A_PED says no (not loaded yet?), trying anyway", (unsigned long long)m);
		ModelReq(m);
		s_mj = {}; s_mj.st = 1; s_mj.model = m; s_mj.oldPed = ped;
		Result("model: loading %016llx", (unsigned long long)m);
	}
	void ModelStep(const Ref& ped)
	{
		if (!s_mj.st) return;
		s_mj.frames++;
		if (s_mj.st == 1) {
			if (ModelBool(0x622A2E49ED7C4747ull, s_mj.model)) {
				s_mj.weapN = 0;
				for (int i = 0; i < 111; i++) if (kWeap[i].weapon != 0x63701876u && HasWeapon(ped, kWeap[i].weapon)) s_mj.weap[s_mj.weapN++] = kWeap[i].weapon;
				s_mj.pos = Coords(ped);
				uint8_t* list[16];
				int n = Gta6::FunNearby(3, s_mj.pos.x, s_mj.pos.y, s_mj.pos.z, 12.0f, list, 16);
				for (int i = 0; i < n; i++) if (PedModel(list[i]) == s_mj.model && s_mj.knownN < 16) s_mj.known[s_mj.knownN++] = Gta6::FunHandle(list[i]);

				s_mj.factory = *Lab4::Switch(Lab4::T_FactoryModel) && Lab4::LookBegin(s_mj.model, s_mj.look);
				if (s_mj.factory) { s_mj.st = 4; s_mj.frames = 0; Log("[lab3] model: loaded, look streaming (%d weapons noted)", s_mj.weapN); return; }
				Gta6::SpawnPedNpc(s_mj.model);
				s_mj.st = 2; s_mj.frames = 0;
				Log("[lab3] model: loaded, spawning (%d weapons noted)", s_mj.weapN);
			} else if (s_mj.frames % 30 == 0) ModelReq(s_mj.model);
			if (s_mj.frames > 900) { Result("model: did not load in 30 s"); s_mj.st = 0; }
			return;
		}
		if (s_mj.st == 4) {
			if (!Lab4::LookPoll(s_mj.look)) {
				if (s_mj.frames > 300) { Lab4::LookRelease(s_mj.look); Gta6::SpawnPedNpc(s_mj.model); s_mj.st = 2; s_mj.frames = 0; Log("[lab3] model: look never loaded, old spawn instead"); }
				return;
			}
			uint8_t* me = Gta6::FunPed();
			float fx = 0, fy = 1;
			if (me && Readable((uint64_t)me + 0x50, 8)) { float x = *(float*)(me + 0x50), y = *(float*)(me + 0x54), l = sqrtf(x * x + y * y); if (l > 0.01f) { fx = x / l; fy = y / l; } }
			float pos[3] = { s_mj.pos.x + fx * 3.0f, s_mj.pos.y + fy * 3.0f, s_mj.pos.z };
			uint8_t* p = Lab4::FactoryPed(s_mj.model, pos, s_mj.look);
			Lab4::LookRelease(s_mj.look);
			if (!p) { Gta6::SpawnPedNpc(s_mj.model); s_mj.st = 2; s_mj.frames = 0; Log("[lab3] model: factory refused, old spawn instead"); return; }
			s_mj.newPed = RefOfPtr(p);
			s_mj.st = 2; s_mj.frames = 0;
			Log("[lab3] model: engine factory made %p", p);
		}
		if (s_mj.st == 2) {
			uint8_t* me = Gta6::FunPed();
			uint8_t* list[16];
			int n = Gta6::FunNearby(3, s_mj.pos.x, s_mj.pos.y, s_mj.pos.z, 12.0f, list, 16);
			for (int i = 0; i < n && !s_mj.newPed.Valid(); i++) {
				if (list[i] == me || PedModel(list[i]) != s_mj.model) continue;
				uint32_t h = Gta6::FunHandle(list[i]);
				bool old = false;
				for (int k = 0; k < s_mj.knownN && !old; k++) old = s_mj.known[k] == h;
				if (old) continue;
				s_mj.newPed = RefOfPtr(list[i]);
				break;
			}
			if (!s_mj.newPed.Valid()) { if (s_mj.frames > 150) { Result("model: the new body never appeared"); s_mj.st = 0; } return; }

			float hd = 0;
			if (me && Readable((uint64_t)me + 0x50, 8)) { const float* f = (const float*)(me + 0x50); hd = atan2f(-f[0], f[1]) * 57.29578f; }
			{ Call c(0xA3DF0FC3F6E71CA9ull); c.Arg(ped).Arg(Vec3{ s_mj.pos.x + 1.5f, s_mj.pos.y, s_mj.pos.z, 0 }).Arg(0).Arg(0).Arg(0).Arg(0).Run(); }
			{ Call c(0xA3DF0FC3F6E71CA9ull); c.Arg(s_mj.newPed).Arg(s_mj.pos).Arg(0).Arg(0).Arg(0).Arg(0).Run(); }
			{ Call c(0xBA3B9AE430D463F9ull); c.Arg(s_mj.newPed).Arg(hd).Run(); }
			bool ok = ChangePlayerPed(s_mj.newPed);
			if (!ok) { Result("model: CHANGE_PLAYER_PED refused"); s_mj.st = 0; return; }
			{ Call c(0x834CDF67555CB075ull); c.Arg(s_mj.newPed).Arg(0).Arg(0).Run(); }
			if (!s_origPed.Valid()) s_origPed = s_mj.oldPed;
			s_mj.st = 3; s_mj.frames = 0;
			Log("[lab3] model: switched into %llx", (unsigned long long)s_mj.newPed.lo);
			return;
		}
		if (s_mj.st == 3 && s_mj.frames >= 15) {
			int given = 0;
			for (int i = 0; i < s_mj.weapN; i++) if (!HasWeapon(ped, s_mj.weap[i])) { Gta6::RequestGiveHash(s_mj.weap[i]); given++; }
			{ Call c(0xD742B065B5269106ull); c.Arg(s_mj.model).Arg(0).Run(); }
			if (s_on[T_DeleteOldBody] && s_mj.oldPed.Valid() && !Same(s_mj.oldPed, ped)) {
				s_delRef = s_mj.oldPed;
				Call c(0x066C9A3A33F10EBFull); c.Arg((uint64_t)&s_delRef).Run();
				if (Same(s_origPed, s_mj.oldPed)) s_origPed = Ref{};
			}
			Result("model changed: %d weapons given back%s", given, s_on[T_DeleteOldBody] ? ", old body deleted" : ", old body kept (Back to my character)");
			s_mj.st = 0;
		}
	}

	int s_goldFrames = 0; Ref s_goldCar{}; int s_maxSt = 0, s_maxFrames = 0; bool s_maxGold = false;
	void GoldStep(const Ref& veh)
	{
		if (s_maxSt == 1) {
			s_maxFrames++;
			if (!Same(veh, s_goldCar)) { s_maxSt = 0; Result("max out: you left the car"); return; }
			if (Gta6::CarGroupCount() > 0) {
				Gta6::Queue(Gta6::Op::CarMaxUpgrade, 1);
				s_maxSt = 0;
				if (s_maxGold) s_goldFrames = 240;
				Log("[lab3] max out: option list ready (%d groups) after %d frames", Gta6::CarGroupCount(), s_maxFrames);
				Result("max out: fitting the best part of every slot");
			} else if (s_maxFrames == 60 || s_maxFrames == 150) Gta6::Queue(Gta6::Op::CarTokensLoad, 0);
			else if (s_maxFrames > 240) { s_maxSt = 0; Result("max out: the car's option list did not load"); }
			return;
		}
		if (s_goldFrames <= 0 || --s_goldFrames > 0) return;
		if (Same(veh, s_goldCar)) {
			Gta6::Queue(Gta6::Op::CarHashApply, (uint64_t)0x731C4477u | (1ull << 32));
			Result("max out: gold paint sent (mod shop path)");
		}
		s_goldCar = Ref{};
	}
	void MaxOutStart(const Ref& veh, bool gold)
	{
		s_goldCar = veh; s_maxGold = gold; s_maxFrames = 0; s_goldFrames = 0;
		s_maxSt = 1;
		Gta6::Queue(Gta6::Op::CarTokensLoad, 0);
		Result("max out: reading the car's parts...");
	}

	void DoAction(int op, int arg, const Ref& ped, const Ref& veh)
	{
		switch (op) {
		case A_StanceReset:
			for (int i = 0; i < 20; i++) s_val[S_Stance0 + i] = 0;
			Result("stance: back to the car's own parts");
			break;
		case A_MaxOut:
			if (!veh.Valid()) { Result("max out: sit in a car first"); break; }
			MaxOutStart(veh, false);
			break;
		case A_MaxOutGold:
			if (!veh.Valid()) { Result("max out: sit in a car first"); break; }
			MaxOutStart(veh, true);
			break;
		case A_RemoveAllWeapons: RemoveAllWeapons(ped); break;
		case A_CleanPlayer: CleanPlayer(ped); break;
		case A_LaunchEverything: LaunchEverything(ped); break;
		case A_Possess: Possess(ped); break;
		case A_ReturnToMe: ReturnToMe(ped); break;
		case A_OtherProtagonist: OtherProtagonist(ped); break;
		case A_ChangeModel: ModelStart(ped, s_modelReq); break;
		case A_CloneMe: CloneMe(); break;
		case A_DeleteClones: DeleteClones(); break;
		case A_RandomOutfit: Gta6More::RequestOutfitList(); s_randOutfitWait = 90; Result("random outfit: reading the list..."); break;
		default:
			Result("action %d: not in this build", op);
			break;
		}
	}

	bool AnyActive()
	{
		if (s_tail.load() != s_head.load() || s_fly.car.Valid() || s_capInfo || s_goldFrames > 0 || s_maxSt || s_tuneN || s_sweatPed.Valid() || s_randOutfitWait > 0 || s_mj.st) return true;
		if (s_val[S_Forcefield] > 0 || s_val[S_MenuTime] || s_menuTimeApplied || s_fpCar.Valid()) return true;
		for (int i = 0; i < T_Count; i++) if (s_on[i] || s_was[i]) return true;
		if (s_val[S_BoostKmh] > 0) return true;
		for (int i = 0; i < 20; i++) if (s_val[S_Stance0 + i] || s_st[i].applied) return true;
		return false;
	}

	void Tick()
	{
		if (!s_base || !Gta6::Ready()) return;
		uint64_t now = NowMs();
		if (s_lastMs && now > s_lastMs) { float dt = (now - s_lastMs) / 1000.0f; s_dt = dt < 0.008f ? 0.008f : dt > 0.1f ? 1.0f / 30.0f : dt; }
		s_lastMs = now;
		s_frame++;
		if (!AnyActive()) return;
		Ref ped = Ped();
		if (!ped.Valid()) { s_tail.store(s_head.load()); return; }
		Ref veh = Veh(ped);
		while (s_tail.load() != s_head.load()) {
			Req r = s_ring[s_tail.load() & 31];
			s_tail.fetch_add(1);
			Log("[lab3] action %d arg %d (veh %d)", r.op, r.arg, (int)veh.Valid());
			DoAction(r.op, r.arg, ped, veh);
		}
		bool driver = veh.Valid() && IsDriver(ped);
		FlyStep(ped, driver ? veh : Ref{});
		SpeedCapStep(driver ? veh : Ref{});
		BoostStep(driver ? veh : Ref{});
		StanceStep(driver ? veh : Ref{});
		GoldStep(veh);
		RecoilStep(ped);
		AimStep(ped);
		SweatStep(ped);
		ForcefieldStep(ped);
		KeepWeaponsStep(ped);
		RandomOutfitStep();
		CrazyTrafficStep(ped);
		MagnetStep(ped);
		PinballStep(ped);
		BlackHoleAimStep(ped);
		FirstPersonVehStep(veh);
		MenuTimeStep();
		ModelStep(ped);
		if (s_on[T_LaunchLoop] && (s_frame % 60) == 0) LaunchEverything(ped);
		for (int i = 0; i < T_Count; i++) s_was[i] = s_on[i];
	}
}

void Init(uint64_t base)
{
	s_base = base;
	s_val[S_FlyTop] = 200;
	s_val[S_PossessRadius] = 150;
	s_val[S_Sweat] = 50;
	s_val[S_BlackHole] = 5;
	ScriptHook::AddTick(Tick);
}
bool* Switch(int t) { return &s_on[t >= 0 && t < T_Count ? t : 0]; }
int* Value(int s) { return &s_val[s >= 0 && s < S_Count ? s : 0]; }
void Request(int op, int arg)
{
	uint32_t h = s_head.load();
	if (h - s_tail.load() >= 32) return;
	s_ring[h & 31] = { op, arg };
	s_head.store(h + 1);
}
const char* Status() { return s_status; }
void ChangeModel(uint64_t hash) { s_modelReq = hash; Request(A_ChangeModel); }
const char* StanceName(int i)
{
	static const char* const k[20] = { "Ride height", "Ride height front", "Ride height rear", "Camber", "Camber front", "Camber rear",
		"Track width", "Track width front", "Track width rear", "Rim size", "Rim size front", "Rim size rear", "Wheel size",
		"Wheel size front", "Wheel size rear", "Wheel width", "Wheel width front", "Wheel width rear", "Headlight tint", "Tail light tint" };
	return i >= 0 && i < 20 ? k[i] : "?";
}
int StanceMin(int i) { return i >= 18 ? 0 : kStanceMin[(i < 0 ? 0 : i) / 3]; }
int StanceMax(int i) { return i >= 18 ? 13 : kStanceMax[(i < 0 ? 0 : i) / 3]; }
const char* TintName(int v)
{
	static const char* const k[14] = { "Game", "None", "Red", "Smoked 30%", "Smoked 50%", "Smoked 70%", "Smoked 90%", "Blue", "Cyan",
		"Green", "Orange", "Pink", "Purple", "Yellow" };
	return v >= 0 && v < 14 ? k[v] : "?";
}
int PairCount() { return 0; }
int WeapRowCount() { return 111; }
uint32_t WeapRowHash(int i) { return i >= 0 && i < 111 ? kWeap[i].weapon : 0; }
uint32_t WeapRowAmmo(int i) { return i >= 0 && i < 111 ? kWeap[i].ammo : 0; }
const char* PairName(int) { return "?"; }
}
