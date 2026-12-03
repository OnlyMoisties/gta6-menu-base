#include "Lab.h"
#include "NativeInvoker.h"
#include "Log.h"
#include "ScriptHook.h"
#include "Gta6.h"
#include <math.h>
#include <kernel.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <atomic>

namespace Lab {
namespace {
	using NativeInvoker::Call;
	using NativeInvoker::Ref;
	using NativeInvoker::Vec3;

	uint64_t s_base = 0;
	char s_result[96] = "";

	bool s_on[T_Count] = {};
	bool s_was[T_Count] = {};

	struct Req { int op; int arg; };
	Req s_ring[32];
	std::atomic<uint32_t> s_head{0}, s_tail{0};
	uint64_t s_frame = 0;

	void Result(const char* fmt, ...)
	{
		va_list ap;
		va_start(ap, fmt);
		vsnprintf(s_result, sizeof(s_result), fmt, ap);
		va_end(ap);
		Log("[lab] %s", s_result);
	}

	Ref Ped() { Call c(0x6471F11FF69D8A77ull); return c.Run() ? c.Get<Ref>() : Ref{}; }
	Ref Player() { Call c(0xDA47D31E9BE29968ull); return c.Run() ? c.Get<Ref>() : Ref{}; }
	Ref Veh(const Ref& ped) { Call c(0xE5D157829F6B52FEull); c.Arg(ped).Arg(0); return c.Run() ? c.Get<Ref>() : Ref{}; }

	bool Run1(uint64_t hash, const Ref& e, bool b) { Call c(hash); c.Arg(e).Arg(b); return c.Run(); }
	bool Run1f(uint64_t hash, const Ref& e, float f) { Call c(hash); c.Arg(e).Arg(f); return c.Run(); }
	bool Run1i(uint64_t hash, const Ref& e, int i) { Call c(hash); c.Arg(e).Arg(i); return c.Run(); }

	void SetHealth(const Ref& e, uint64_t value, const Ref& by = Ref{})
	{
		Call c(0x742054EA53D89812ull);
		c.Arg(e).Arg(value).Arg(by).Arg(0).Arg(0).Run();
	}
	Vec3 Coords(const Ref& e) { Call c(0x6C660BB25792A0F9ull); c.Arg(e).Arg(1); c.Run(); return c.Get<Vec3>(); }
	void PlaceAt(const Ref& e, const Vec3& p)
	{
		Call c(0x53E25C7ADC65CCAEull); c.Arg(e).Arg(p).Arg(1).Arg(1).Arg(1).Arg(1).Run();
	}
	bool Readable(uint64_t p, uint64_t n)
	{
		SceKernelVirtualQueryInfo info;
		return p && sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) >= 0 && info.isCommitted &&
			(info.protection & SCE_KERNEL_PROT_CPU_READ) && (uint64_t)info.end >= p + n;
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

	alignas(16) float s_groundZ[4];
	bool GroundZ(float x, float y, float fromZ, float* z)
	{
		const float sentinel = -12345.0f;
		s_groundZ[0] = sentinel;
		Call c(0xE1CEBD1DD4CBAE05ull); c.Arg(Vec3{ x, y, fromZ, 0 }).Arg(1).Arg((uint64_t)&s_groundZ[0]);
		if (!c.Run()) return false;
		float g = s_groundZ[0];

		if (g == sentinel || g != g || g == 0.0f || g >= fromZ || g < -200.0f) return false;
		*z = g;
		return true;
	}
	float s_dt = 1.0f / 30.0f;
	uint64_t s_lastStepMs = 0;
	int s_runMult = 2, s_explType = 1;

	void FullHeal(const Ref& ped, bool log)
	{
		Call st(0x7B4746AD264EF619ull); st.Arg(ped); st.Run();
		Call mx(0x17CDB10CB8FF5BE9ull); mx.Arg(ped); mx.Run();
		Call cur(0x158C3F087DC97878ull); cur.Arg(ped); cur.Run();
		int state = st.Get<int>(), max = mx.Get<int>(), now = cur.Get<int>();
		if (log) Result("heal: state %d, health %d of %d", state, now, max);
		if (state <= 4 && max > 0 && now < max) SetHealth(ped, (uint64_t)(uint32_t)(max & 0x7FFFFFFF));
	}

	const uint32_t kWeather[] = { 0x614A1F91, 0x36A83D84, 0x30FDAF5C, 0xBB898D2D, 0x19D4F1D9, 0x5974E8E5, 0xD61BDE01,
		0x995C7F44, 0xE72679D5, 0x54A69840, 0xB677829F, 0x7C1C4A13, 0x320D0951, 0xB17F6111 };
	const char* const kWeatherName[] = { "Sunny", "Clear", "Clouds", "Overcast", "Dark overcast", "Misty", "Fog", "Drizzle",
		"Shower", "Rain", "Thunder", "Thunderstorm", "Hurricane", "Sandstorm" };

	bool HudReady() { return s_base && *(volatile uint8_t*)(s_base + 0xAFA9500) != 0 && *(volatile uint64_t*)(s_base + 0xAFB1B18) != 0; }
	void HudText(uint64_t fn, const char* text)
	{
		if (!HudReady()) { Result("HUD not ready"); return; }
		uint64_t hud = *(volatile uint64_t*)(s_base + 0xAFB1B18);
		((void (*)(uint64_t, const char*))(s_base + fn))(hud, text);
		Result("HUD text sent (%llx)", (unsigned long long)fn);
	}

	int s_suicideStage = 0;
	uint64_t s_suicideFrame = 0, s_suicideRestoreMs = 0;
	bool s_suicideGod = false, s_suicideInf = false;
	uint64_t NowMs() { return sceKernelGetProcessTime() / 1000; }
	void StartSuicide(const Ref& ped)
	{
		s_suicideGod = Gta6::GodMode();
		s_suicideInf = s_on[T_InfHealth];
		if (!s_suicideGod && !s_suicideInf) { SetHealth(ped, 0); Result("suicide sent"); return; }
		Gta6::SetGodMode(false);
		s_on[T_InfHealth] = false;
		s_suicideStage = 1;
		s_suicideFrame = s_frame + 4;
		Result("suicide: god mode / infinite health off first");
	}
	void StepSuicide(const Ref& ped)
	{
		if (s_suicideStage == 1 && s_frame >= s_suicideFrame) {
			Run1(0x3BD903475A3C78C9ull, ped, false);
			{ Call c(0x9076F4470511F663ull); c.Arg(ped).Arg(0).Arg(0).Run(); }
			Run1(0x46F179E0F2F92ADDull, ped, true);
			SetHealth(ped, 0);
			s_suicideStage = 2;
			s_suicideRestoreMs = NowMs() + 6000;
			Result("suicide sent");
		} else if (s_suicideStage == 2 && NowMs() >= s_suicideRestoreMs) {
			Gta6::SetGodMode(s_suicideGod);
			s_on[T_InfHealth] = s_suicideInf;
			s_suicideStage = 0;
			Result("god mode / infinite health restored");
		}
	}

	struct Tp { bool active; float x, y; int frames; int probe; float hz; } s_tp = {};
	float s_tpHoldZ = 500.0f;
	std::atomic<bool> s_tpSafeReq{false};
	float s_tpSafeX = 0, s_tpSafeY = 0, s_tpSafeZ = 0;
	struct TpSettle { int frames; float gz; Ref e; int lifts; } s_tpSettle = {};
	uint64_t s_noFallUntilMs = 0;
	bool WaypointPos(float* x, float* y)
	{
		if (!s_base) return false;
		uint64_t wp = *(volatile uint64_t*)(s_base + 0xAF92958);
		if (!Readable(wp, 0x150) || *(volatile uint8_t*)(wp + 0x14A) != 0) return false;
		*x = *(volatile float*)(wp + 0xD0);
		*y = *(volatile float*)(wp + 0xD4);
		return *x != 0.0f || *y != 0.0f;
	}
	void StartWaypointTeleport(bool quiet)
	{
		float x, y;
		if (!WaypointPos(&x, &y)) { if (!quiet) Result("no waypoint set"); return; }
		Call c(0x99BABF1DDA091077ull); c.Arg(Vec3{ x, y, 500.0f, 0 }).Arg(0).Arg(0).Run();
		s_tp = { true, x, y, 0, 0, 0.0f };
		s_tpHoldZ = 500.0f;
		Result("teleport to waypoint %.0f %.0f", x, y);
	}

	void TpFreeze(const Ref& e, bool on) { Run1(0x294E68AB82610485ull, e, on); }
	void TpUnstick(const Ref& ped, bool onFoot)
	{
		if (!onFoot) return;
		{ Call c(0xE9500D321E10C3EDull); c.Arg(ped).Arg(0).Arg(1).Run(); }
		{ Call c(0x9268240B607556B2ull); c.Arg(ped).Arg(0).Run(); }
		{ Call c(0xF043FD1068E2C789ull); c.Arg(ped).Arg(0).Run(); }
	}
	void StepWaypointTeleport(const Ref& ped, const Ref& veh)
	{
		if (s_noFallUntilMs && NowMs() > s_noFallUntilMs) {
			s_noFallUntilMs = 0;
			Call nf(0x40BE3B9CE6EC01B3ull); nf.Arg(ped).Arg(1049).Arg(false).Run();
			Gta6::TpNoFall(false);
		}
		if (s_tpSettle.frames > 0) {

			s_tpSettle.frames--;
			Vec3 p = Coords(s_tpSettle.e);
			if (p.z < s_tpSettle.gz + 0.6f && s_tpSettle.lifts < 3) {
				s_tpSettle.lifts++;
				PlaceAt(s_tpSettle.e, Vec3{ p.x, p.y, s_tpSettle.gz + 3.0f, 0 });
				TpFreeze(s_tpSettle.e, false);
				Result("waypoint: sank to %.1f (ground %.1f) - lifted", p.z, s_tpSettle.gz);
			}
		}
		if (s_tpSafeReq.exchange(false)) {
			float hz = s_tpSafeZ < -150.0f ? -150.0f : s_tpSafeZ;
			Call c(0x99BABF1DDA091077ull); c.Arg(Vec3{ s_tpSafeX, s_tpSafeY, hz, 0 }).Arg(0).Arg(0).Run();
			s_tp = { true, s_tpSafeX, s_tpSafeY, 0, 0, hz == 0.0f ? 0.01f : hz };
			s_tpHoldZ = hz + 1.0f;
			s_tpSettle.frames = 0;
			Log("[lab] teleport to %.0f %.0f %.0f (load, find ground, land)", s_tpSafeX, s_tpSafeY, hz);
		}
		if (!s_tp.active) return;
		const Ref& e = veh.Valid() ? veh : ped;
		s_tp.frames++;
		float gz = 0;
		bool ground = false;

		if (s_tp.hz != 0.0f && s_tp.frames > 2) {
			float hz2 = 0;
			if (GroundZ(s_tp.x, s_tp.y, s_tp.hz + 3.0f, &hz2) && hz2 > s_tp.hz - 15.0f && hz2 < s_tp.hz + 4.0f) { gz = hz2; ground = true; }
			else if (s_tp.frames > 90) s_tp.hz = 0.0f;
		}

		if (s_tp.probe) {
			int r = ProbeResult(s_tp.probe);
			if (r == 2) { if (s_probe.hit) { gz = s_probe.pos.z; ground = true; } s_tp.probe = 0; }
		}
		if (!ground && !s_tp.probe && s_tp.frames > 2 && s_tp.frames % 10 == 3)
			s_tp.probe = StartProbe(Vec3{ s_tp.x, s_tp.y, 1000.0f, 0 }, Vec3{ s_tp.x, s_tp.y, -200.0f, 0 }, 19, e);

		static const float kProbe[] = { 1000.0f, 800.0f, 500.0f, 300.0f, 150.0f, 50.0f };
		for (int i = 0; s_tp.frames > 2 && !ground && i < 6; i++) ground = GroundZ(s_tp.x, s_tp.y, kProbe[i], &gz);
		if (!ground && s_tp.frames < 600) {
			float holdZ = s_tpHoldZ;
			if (s_tp.frames == 1 || s_tp.frames % 30 == 0) { PlaceAt(e, Vec3{ s_tp.x, s_tp.y, holdZ, 0 }); TpFreeze(e, true); }
			return;
		}
		TpFreeze(e, false);
		if (!ground) {

			Call nf(0x40BE3B9CE6EC01B3ull); nf.Arg(ped).Arg(1049).Arg(true).Run();
			s_noFallUntilMs = NowMs() + 15000;
			Gta6::TpNoFall(true);
			PlaceAt(e, Vec3{ s_tp.x, s_tp.y, 400.0f, 0 });
			TpUnstick(ped, !veh.Valid());
			Result("waypoint: ground not found after %d frames - dropping from 400 m, no landing damage", s_tp.frames);
			s_tp.active = false;
			return;
		}

		PlaceAt(e, Vec3{ s_tp.x, s_tp.y, gz + (veh.Valid() ? 2.0f : 2.5f), 0 });
		s_tpSettle = { 120, gz, e, 0 };
		TpUnstick(ped, !veh.Valid());
		if (veh.Valid()) { Call c(0xFE1F80AD8D9CCCDAull); c.Arg(veh).Arg(1).Arg(0).Arg(0).Run(); }
		Result("landed at waypoint (ground %s, %d frames)", ground ? "found" : "not found", s_tp.frames);
		s_tp.active = false;
	}
	float s_autoX = 1e9f, s_autoY = 1e9f;
	void StepAutoWaypoint()
	{
		float x, y;
		if (s_tp.active || !WaypointPos(&x, &y)) return;
		if (fabsf(x - s_autoX) < 2.0f && fabsf(y - s_autoY) < 2.0f) return;
		s_autoX = x; s_autoY = y;
		StartWaypointTeleport(true);
	}

	struct Fwd { bool active; int probe; int frames; Ref e, ped; bool car; float dist, startOff; Vec3 p, to, dir; } s_fwd = {};
	void StartForwardTeleport(const Ref& e, const Ref& ped, bool car, float dist)
	{
		Vec3 p = Coords(e);
		Call hd(0x91D0AAF83DCF226Aull); hd.Arg(e); hd.Run();
		float h = hd.Get<float>() * 0.0174533f;
		Vec3 dir = { -sinf(h), cosf(h), 0, 0 };
		float startOff = car ? 2.8f : 0.6f;
		float z = p.z + (car ? 0.4f : 0.3f);
		s_fwd = { true, 0, 0, e, ped, car, dist, startOff, p, Vec3{ p.x + dir.x * dist, p.y + dir.y * dist, z, 0 }, dir };
		s_fwd.probe = StartProbe(Vec3{ p.x + dir.x * startOff, p.y + dir.y * startOff, z, 0 },
			Vec3{ p.x + dir.x * (dist + (car ? 2.5f : 0.5f)), p.y + dir.y * (dist + (car ? 2.5f : 0.5f)), z, 0 }, 19, e);
	}
	void StepForwardTeleport()
	{
		if (!s_fwd.active) return;
		Vec3 t = s_fwd.to;
		int r = s_fwd.probe ? ProbeResult(s_fwd.probe) : 0;
		if (r != 2 && ++s_fwd.frames < 10 && s_fwd.probe) return;
		bool self = s_probe.ent.Valid() && ((s_probe.ent.lo == s_fwd.e.lo && s_probe.ent.hi == s_fwd.e.hi) ||
			(s_probe.ent.lo == s_fwd.ped.lo && s_probe.ent.hi == s_fwd.ped.hi));
		bool wall = r == 2 && s_probe.hit && !self;
		if (wall) {

			float back = s_fwd.car ? 2.8f : 0.6f;
			float dx = s_probe.pos.x - s_fwd.p.x, dy = s_probe.pos.y - s_fwd.p.y;
			float along = dx * s_fwd.dir.x + dy * s_fwd.dir.y - back;
			if (along < 0.5f) { Result("teleport forward: a wall is right in front of you"); s_fwd.active = false; return; }
			t.x = s_fwd.p.x + s_fwd.dir.x * along; t.y = s_fwd.p.y + s_fwd.dir.y * along;
		}
		float gz;
		if (GroundZ(t.x, t.y, t.z + 3.0f, &gz)) t.z = gz + 1.0f;
		PlaceAt(s_fwd.e, t);
		Result("teleport forward%s", wall ? " (stopped at a wall)" : "");
		s_fwd.active = false;
	}

	int s_runProbe = 0; bool s_runBlocked = false;
	void StepSuperRun(const Ref& ped, const Ref& veh)
	{
		if (!s_on[T_SuperRun] || veh.Valid()) return;
		{ Call c(0xD3F03E97A81BA832ull); c.Arg(ped); if (!c.Run() || !(c.Get<int>() & 1)) return; }
		{ Call c(0xA7E3A4AAB81B1688ull); c.Arg(ped); if (c.Run() && (c.Get<int>() & 1)) return; }
		{ Call c(0xED6A4B3D621CD89Cull); c.Arg(ped); if (c.Run() && (c.Get<int>() & 1)) return; }
		{ Call c(0x5F709C16F2C4A451ull); c.Arg(ped).Arg(0); if (c.Run() && c.Get<float>() > 1.3f) return; }
		Call sv(0x95BE623A0D24F67Eull); sv.Arg(ped).Arg(0); sv.Run();
		Vec3 v = sv.Get<Vec3>();
		float hs = sqrtf(v.x * v.x + v.y * v.y);
		if (hs < 3.0f) return;
		Vec3 p = Coords(ped);

		if (s_runProbe) { int r = ProbeResult(s_runProbe); if (r == 2) { s_runBlocked = s_probe.hit != 0; s_runProbe = 0; } }
		if (!s_runProbe) {
			float k = 1.5f / hs;
			s_runProbe = StartProbe(Vec3{ p.x, p.y, p.z + 0.3f, 0 }, Vec3{ p.x + v.x * k, p.y + v.y * k, p.z + 0.3f, 0 }, 19, ped);
		}
		if (s_runBlocked) return;
		float m = (float)s_runMult * s_dt;
		PlaceAt(ped, Vec3{ p.x + v.x * m, p.y + v.y * m, p.z, 0 });
	}

	int s_shotProbe = 0, s_shotFrames = 0; uint64_t s_lastShotFrame = 0; bool s_aimLogged = false;
	void StepShots(const Ref& ped)
	{
		bool any = s_on[T_ExplosiveAmmo] || s_on[T_OneShotKill] || s_on[T_TeleportGun];
		if (!any) { s_shotProbe = 0; return; }
		if (s_shotProbe) {
			int r = ProbeResult(s_shotProbe);
			if (r != 2 && ++s_shotFrames < 8) return;
			s_shotProbe = 0;
			if (r != 2 || !s_probe.hit) return;
			Vec3 at = s_probe.pos;
			if (s_on[T_ExplosiveAmmo]) {
				Call c(0x9B2B2FE927B56E85ull); c.Arg(ped).Arg(at).Arg(s_explType).Arg(1.0f).Arg(true).Arg(false).Arg(0.4f).Run();
			}
			if (s_on[T_OneShotKill] && s_probe.ent.Valid() && (s_probe.ent.lo != ped.lo || s_probe.ent.hi != ped.hi)) SetHealth(s_probe.ent, 0, ped);
			if (s_on[T_TeleportGun]) PlaceAt(ped, Vec3{ at.x, at.y, at.z + 1.0f, 0 });
			return;
		}
		Call sh(0x32F80E5ECB9E97D7ull); sh.Arg(ped);
		if (!sh.Run() || !(sh.Get<int>() & 1) || s_frame - s_lastShotFrame < 6) return;
		s_lastShotFrame = s_frame;
		Call cv(0x13D4BE90ACAD1FDAull); cv.Run();
		Vec3 v = cv.Get<Vec3>();
		Vec3 p = Coords(ped);
		Vec3 from = { p.x, p.y, p.z + 0.6f, 0 }, dir;
		float len = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
		if (len > 0.5f && len < 1.5f) dir = { v.x / len, v.y / len, v.z / len, 0 };
		else {
			Vec3 d = { from.x - v.x, from.y - v.y, from.z - v.z, 0 };
			float dl = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
			if (dl < 0.01f) return;
			dir = { d.x / dl, d.y / dl, d.z / dl, 0 };
		}
		if (!s_aimLogged) { s_aimLogged = true; Result("aim vector %.2f %.2f %.2f (len %.2f)", v.x, v.y, v.z, len); }
		s_shotProbe = StartProbe(Vec3{ from.x + dir.x, from.y + dir.y, from.z + dir.z, 0 },
			Vec3{ from.x + dir.x * 150.0f, from.y + dir.y * 150.0f, from.z + dir.z * 150.0f, 0 }, 31, ped);
		s_shotFrames = 0;
	}

	uint32_t s_fps0, s_fps1; float s_fps2, s_fps3; uint8_t s_fps4; bool s_fpsSaved = false;
	void Step60Fps(bool edge)
	{
		if (!s_base) return;
		uint32_t* a = (uint32_t*)(s_base + 0xDC86F00); uint32_t* b = (uint32_t*)(s_base + 0xE3BE220);
		float* c = (float*)(s_base + 0xABAB49C); float* d = (float*)(s_base + 0xABAB4A0); uint8_t* e = (uint8_t*)(s_base + 0xE7BBB08);
		if (edge && s_on[T_60Fps]) {
			if (!Readable((uint64_t)a, 4) || !Readable((uint64_t)b, 4) || !Readable((uint64_t)c, 8) || !Readable((uint64_t)e, 1)) { s_on[T_60Fps] = false; Result("60 FPS: values not mapped"); return; }
			s_fps0 = *a; s_fps1 = *b; s_fps2 = *c; s_fps3 = *d; s_fps4 = *e; s_fpsSaved = true;
			*e = 0xFF;
			Result("60 FPS on (was %u / %u)", s_fps0, s_fps1);
		}
		if (s_on[T_60Fps]) { *a = 60; *b = 16666; *c = 0.00033333f; *d = 0.00033333f; }
		else if (edge && s_fpsSaved) { *a = s_fps0; *b = s_fps1; *c = s_fps2; *d = s_fps3; *e = s_fps4; s_fpsSaved = false; Result("60 FPS off"); }
	}

	void DoAction(int op, int arg, const Ref& ped, const Ref& player, const Ref& veh)
	{
		bool inVeh = veh.Valid();
		switch (op) {
		case A_FullHeal: FullHeal(ped, true); break;
		case A_Suicide: StartSuicide(ped); break;
		case A_TeleportWaypoint: StartWaypointTeleport(false); break;
		case A_TeleportForward: StartForwardTeleport(inVeh ? veh : ped, ped, inVeh, arg > 0 ? (float)arg : 5.0f); break;
		case A_RefillArmour: {
			int n = 0;
			for (int slot = 0; slot < 6; slot++) {
				Call g(0x9B2B5774602469A3ull); g.Arg(ped).Arg(slot); g.Run();
				float v = g.Get<float>();
				if (v > 0.0f) { Call s(0xC3357AF4A6E5DEC9ull); s.Arg(ped).Arg(slot).Arg(v).Run(); n++; }
			}
			Result("armour: %d slots refilled", n);
			break;
		}
		case A_SlowMotion: {
			float scale = arg / 100.0f;
			Call c(0xAF7AB7A9697D509Full); c.Arg(scale);
			Result("time scale %d%%: %s", arg, c.Run() ? "sent" : "native missing");
			break;
		}
		case A_Weather: {
			if (arg < 0 || arg >= (int)(sizeof(kWeather) / sizeof(kWeather[0]))) break;
			Call c(0x01F6A4A5A6E8B0E5ull);
			c.Arg((uint64_t)kWeather[arg]).Arg(1).Arg(0).Arg(0).Arg(0).Arg(0).Arg(0);
			Result("weather %s: %s", kWeatherName[arg], c.Run() ? "sent" : "native missing");
			break;
		}
		case A_SetHour: {
			Call c(0x04D21127C5AD3A60ull); c.Arg(arg).Arg(0).Arg(0).Arg(0);
			Result("time %02d:00: %s", arg, c.Run() ? "sent" : "native missing");
			break;
		}
		case A_ClearTasks: {

			{ Call c(0xE9500D321E10C3EDull); c.Arg(ped).Arg(0).Arg(1).Run(); }
			{ Call c(0x9268240B607556B2ull); c.Arg(ped).Arg(0).Run(); }
			{ Call c(0xF043FD1068E2C789ull); c.Arg(ped).Arg(0).Run(); }
			Result("tasks cleared");
			break;
		}
		case A_TeleportUp: {
			Call g(0x6C660BB25792A0F9ull); g.Arg(ped).Arg(1); g.Run();
			Vec3 p = g.Get<Vec3>();
			p.z += (float)arg;
			const Ref& e = inVeh ? veh : ped;
			Call s(0x53E25C7ADC65CCAEull); s.Arg(e).Arg(p).Arg(1).Arg(1).Arg(1).Arg(1);
			Result("teleport up %d m (%d %d %d): %s", arg, (int)p.x, (int)p.y, (int)p.z, s.Run() ? "sent" : "native missing");
			break;
		}
		default:
			if (!inVeh) { Result("sit in a vehicle first"); break; }
			switch (op) {
			case A_VehWash: Run1f(0x116EA2F58A73CB9Full, veh, 0.0f); Result("vehicle washed"); break;
			case A_VehDirt: Run1f(0x116EA2F58A73CB9Full, veh, 1.0f); Result("vehicle dirt max"); break;
			case A_VehRefuel: Run1f(0x27AF2B2CB362AC7Bull, veh, 1.0f); Result("fuel full"); break;
			case A_VehEmptyFuel: Run1f(0x27AF2B2CB362AC7Bull, veh, 0.0f); Result("fuel empty"); break;
			case A_VehFixEngine: Run1f(0x74B9AB107423A466ull, veh, 1.0f); Run1i(0x8EC5D56B9177B454ull, veh, 1); Result("engine fixed"); break;
			case A_VehKillEngine: Run1f(0x74B9AB107423A466ull, veh, 0.0f); Result("engine killed"); break;
			case A_VehRepair: {
				Run1f(0x74B9AB107423A466ull, veh, 1.0f);
				Run1f(0x0D73985FAA33551Bull, veh, 1.0f);
				Run1f(0x1C4136B3954D6E71ull, veh, 1.0f);
				for (int i = 0; i < 8; i++) Run1i(0xE96DF8FD94B93678ull, veh, i);
				Run1i(0x8EC5D56B9177B454ull, veh, 0);
				Call f(0x562E51A9867EED7Dull); f.Arg(veh).Run();
				Result("vehicle repaired");
				break;
			}
			case A_VehFlip: { Call c(0xFE1F80AD8D9CCCDAull); c.Arg(veh).Arg(1).Arg(0).Arg(0).Run(); Result("vehicle set upright"); break; }
			case A_VehOpenDoors: {
				for (int d = 0; d < 6; d++) { Call c(0x5B98DBEDAAF31C6Dull); c.Arg(veh).Arg(d).Arg(0).Arg(0).Run(); }
				Result("doors opened");
				break;
			}
			case A_VehShutDoors: Run1i(0xA4EE0DA55B00329Bull, veh, 1); Result("doors shut"); break;
			case A_VehAlarmOn: { Call c(0x8CE5AE8F25EDCFF7ull); c.Arg(veh).Run(); Result("alarm on"); break; }
			case A_VehAlarmOff: Run1i(0x10F7701F2CDFDC59ull, veh, 0); Result("alarm off"); break;
			case A_VehLights: Run1i(0x6AD351829D60F5F1ull, veh, arg); Result("lights mode %d", arg); break;
			case A_VehJump: {
				Call g(0x95BE623A0D24F67Eull); g.Arg(veh).Arg(0); g.Run();
				Vec3 v = g.Get<Vec3>();
				v.z += 8.0f;
				Call s(0x91692E90E3664484ull); s.Arg(veh).Arg(v).Run();
				Result("vehicle jump");
				break;
			}
			}
		}
	}

	void StepToggles(const Ref& ped, const Ref& player, const Ref& veh)
	{
		auto changed = [](int t) { bool c = s_on[t] != s_was[t]; s_was[t] = s_on[t]; return c; };
		bool every30 = (s_frame % 30) == 0;

		if (s_on[T_InfStamina]) Run1f(0x76405DE098A97F2Full, ped, 1.0f);
		if (changed(T_NoRagdoll)) { Run1(0xA95AB1D54ED7C88Full, ped, !s_on[T_NoRagdoll]); Result("no ragdoll %d", (int)s_on[T_NoRagdoll]); }
		if (changed(T_InfBreath) || (s_on[T_InfBreath] && every30)) Run1f(0xD7261ADD945BD73Aull, ped, s_on[T_InfBreath] ? 100000.0f : -1.0f);
		if (s_on[T_InfHealth]) {

			Call st(0x7B4746AD264EF619ull); st.Arg(ped);
			if (st.Run() && st.Get<int>() == 5) { Call r(0x74639FCA8E43717Cull); r.Arg(ped).Run(); }
			FullHeal(ped, false);
		}
		static float s_focusSaved = 1.0f;
		if (changed(T_InfFocus)) {
			if (s_on[T_InfFocus]) { Call g(0xCB46515410D66217ull); g.Arg(ped).Arg(0); if (g.Run()) s_focusSaved = g.Get<float>(); }
			else { Call c(0x74C5D2DAF356C98Eull); c.Arg(ped).Arg(0).Arg(s_focusSaved).Run(); }
			Result("infinite focus %d", (int)s_on[T_InfFocus]);
		}
		if (s_on[T_InfFocus]) { Call c(0x74C5D2DAF356C98Eull); c.Arg(ped).Arg(0).Arg(1.0f).Run(); }
		if (changed(T_Invisible)) {
			if (s_on[T_Invisible]) { Call c(0xE2618458F20896D4ull); c.Arg(ped).Arg(0).Arg(0).Run(); }
			else { Call c(0xB88626548BB4610Bull); c.Arg(ped).Run(); }
			Result("invisible %d", (int)s_on[T_Invisible]);
		}

		static bool s_flag57WasOff = false;
		if (changed(T_IgnoreMe)) {
			if (s_on[T_IgnoreMe]) {
				Call g(0x376D4AEC811ACEE7ull); g.Arg(ped).Arg(0x39);
				s_flag57WasOff = !(g.Run() && (g.Get<int>() & 1));
				{ Call c(0xD546F23B2B85E973ull); c.Arg(0).Run(); }
				Run1i(0x76DA47ADCB9CF589ull, ped, 1);
			} else {
				if (s_flag57WasOff) { Call f(0x40BE3B9CE6EC01B3ull); f.Arg(ped).Arg(0x39).Arg(false).Run(); }
				Run1i(0x76DA47ADCB9CF589ull, ped, 0);
			}
			Result("everyone ignores you %d", (int)s_on[T_IgnoreMe]);
		}
		if (s_on[T_IgnoreMe]) {
			if (every30) {
				if (s_flag57WasOff) { Call f(0x40BE3B9CE6EC01B3ull); f.Arg(ped).Arg(0x39).Arg(true).Run(); }
				Run1i(0x76DA47ADCB9CF589ull, ped, 1);
			}
			{ Call c(0xBB7A09AC66EE0B5Dull); c.Arg(1).Run(); }
		}
		if (changed(T_FirstPerson)) {
			if (s_on[T_FirstPerson] && veh.Valid()) Result("first person: on foot only");
			else {
				int was = -1;
				if (s_on[T_FirstPerson]) {
					Call v(0x6BA55EF6A2A154F5ull); if (v.Run()) was = v.Get<int>();
					Call p(0xB7CB1BED799F158Eull); p.Run();
				}
				Call c(0xF800DCFF50A3EC2Bull); c.Arg(s_on[T_FirstPerson] ? 1 : 0);
				Result("first person %d (was %d): %s", (int)s_on[T_FirstPerson], was, c.Run() ? "sent" : "native missing");
			}
		}
		if (changed(T_Drunk)) {
			{ Call c(0x6F049A061F21BC2Dull); c.Arg(s_on[T_Drunk] ? 1 : 0).Run(); }
			if (s_on[T_Drunk]) {
				{ Call c(0x5F5B241015B3A0B5ull); c.Run(); }
				Call b(0xAFADFAD6264CE4B9ull); b.Arg((uint64_t)0x38208C89).Arg(1.0f).Run();
			}
			Call a(0xA4FB052CBF9330AAull); a.Arg(ped).Arg(s_on[T_Drunk]).Arg(1.0f).Run();
			Result("drunk %d", (int)s_on[T_Drunk]);
		}
		if (changed(T_InfAmmo)) { Run1(0xB97496400434A90Cull, ped, s_on[T_InfAmmo]); Result("infinite ammo %d", (int)s_on[T_InfAmmo]); }
		if (changed(T_NoReload)) { Run1(0x494358BE0455E1F9ull, ped, s_on[T_NoReload]); Result("no reload %d", (int)s_on[T_NoReload]); }
		if (changed(T_FreezeMe)) { Run1(0x294E68AB82610485ull, ped, s_on[T_FreezeMe]); Result("freeze me %d", (int)s_on[T_FreezeMe]); }
		if (changed(T_NoCollision)) { Call c(0xB7EC78A51FA7F137ull); c.Arg(ped).Arg(!s_on[T_NoCollision]).Arg(0).Run(); Result("collision off %d", (int)s_on[T_NoCollision]); }
		if (changed(T_Blackout)) { Call c(0x953D811632D7B1D0ull); c.Arg(s_on[T_Blackout]); Result("blackout %d: %s", (int)s_on[T_Blackout], c.Run() ? "sent" : "native missing"); }

		static Ref s_godVeh{};
		bool vehChanged = veh.lo != s_godVeh.lo || veh.hi != s_godVeh.hi;
		if (veh.Valid()) {
			if (changed(T_VehGod) || (s_on[T_VehGod] && vehChanged)) { Run1(0x3BD903475A3C78C9ull, veh, s_on[T_VehGod]); Result("vehicle god mode %d", (int)s_on[T_VehGod]); }
			if (changed(T_VehTyres) || (s_on[T_VehTyres] && vehChanged)) { Run1(0xCAEF901A142F5B16ull, veh, !s_on[T_VehTyres]); Result("bulletproof tyres %d", (int)s_on[T_VehTyres]); }
			if (changed(T_VehLock)) { Run1i(0xF8A2AA2669087595ull, veh, s_on[T_VehLock] ? 2 : 1); Result("doors locked %d", (int)s_on[T_VehLock]); }
			if (s_on[T_VehInfFuel] && every30) Run1f(0x27AF2B2CB362AC7Bull, veh, 1.0f);
			if (s_on[T_VehAutoFlip] && every30) {
				Call u(0xBE5526B5EF621C25ull); u.Arg(veh); u.Run();
				if (u.Get<int>() & 1) { Call c(0xFE1F80AD8D9CCCDAull); c.Arg(veh).Arg(1).Arg(0).Arg(0).Run(); }
			}
		}

		static Ref s_nitroVeh{};
		if (veh.Valid() && (changed(T_Nitro) || (s_on[T_Nitro] && (veh.lo != s_nitroVeh.lo || veh.hi != s_nitroVeh.hi)))) {
			Call c(s_on[T_Nitro] ? 0xF8D9720AB9633C40ull : 0xBAF45734DD937C4Eull); c.Arg(veh).Arg((uint64_t)0x587B20F4u).Run();
			Call k(0x588ADBCC60B33179ull); k.Arg(veh).Arg(1).Run();
			s_nitroVeh = s_on[T_Nitro] ? veh : Ref{};
			Result("nitro %d", (int)s_on[T_Nitro]);
		}
		s_godVeh = veh;
		changed(T_VehInfFuel); changed(T_VehAutoFlip);

		StepSuperRun(ped, veh);
		StepShots(ped);
		Step60Fps(changed(T_60Fps));
		if (s_on[T_AutoWaypoint]) StepAutoWaypoint();
		changed(T_AutoWaypoint); changed(T_SuperRun); changed(T_ExplosiveAmmo); changed(T_OneShotKill); changed(T_TeleportGun);
	}
}

std::atomic<bool> s_onHook{false};
void StepFromHook() { if (s_onHook.load()) Step(); }
void Init(uint64_t base) { s_base = base; ScriptHook::AddTick(StepFromHook); }
void UseScriptHook(bool on) { s_onHook.store(on && ScriptHook::Installed()); }
bool UsingScriptHook() { return s_onHook.load(); }

void Step()
{
	s_frame++;
	uint64_t nowMs = sceKernelGetProcessTime() / 1000;
	if (s_lastStepMs && nowMs > s_lastStepMs) { float dt = (nowMs - s_lastStepMs) / 1000.0f; s_dt = dt < 0.008f ? 0.008f : dt > 0.05f ? 0.05f : dt; }
	s_lastStepMs = nowMs;
	bool any = s_tail.load() != s_head.load() || s_tp.active || s_tpSafeReq.load() || s_fwd.active || s_suicideStage || s_fpsSaved;
	for (int i = 0; i < T_Count && !any; i++) any = s_on[i] || s_was[i];
	if (!any) return;
	Ref ped = Ped();
	if (!ped.Valid()) { s_tail.store(s_head.load()); return; }
	Ref player = Player();
	Ref veh = Veh(ped);
	while (s_tail.load() != s_head.load()) {
		Req r = s_ring[s_tail.load() & 31];
		s_tail.fetch_add(1);
		Log("[lab] action %d arg %d (veh %d)", r.op, r.arg, (int)veh.Valid());
		DoAction(r.op, r.arg, ped, player, veh);
	}
	StepToggles(ped, player, veh);
	StepWaypointTeleport(ped, veh);
	StepForwardTeleport();
	StepSuicide(ped);
}

void Request(int op, int arg)
{
	uint32_t h = s_head.load();
	if (h - s_tail.load() >= 32) return;
	s_ring[h & 31] = { op, arg };
	s_head.store(h + 1);
}
void TeleportSafe(float x, float y, float z) { s_tpSafeX = x; s_tpSafeY = y; s_tpSafeZ = z; s_tpSafeReq.store(true); }
bool* Switch(int t) { return &s_on[t >= 0 && t < T_Count ? t : 0]; }
const char* LastResult() { return s_result; }
int WeatherCount() { return (int)(sizeof(kWeather) / sizeof(kWeather[0])); }
const char* WeatherName(int i) { return i >= 0 && i < WeatherCount() ? kWeatherName[i] : ""; }
void SetRunSpeed(int m) { s_runMult = m < 1 ? 1 : m > 4 ? 4 : m; }
void SetExplosionType(int t) { s_explType = t < 0 ? 0 : t > 0x44 ? 0x44 : t; }
}
