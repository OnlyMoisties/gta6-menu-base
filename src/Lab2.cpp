#include "Lab2.h"
#include "Gta6.h"
#include "Gta6More.h"
#include "Input.h"
#include "Log.h"
#include "Menu.h"
#include "NativeInvoker.h"
#include "ScriptHook.h"
#include <kernel.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <atomic>

namespace Lab2 {
namespace {
	using NativeInvoker::Call;
	using NativeInvoker::Ref;
	using NativeInvoker::Vec3;

	uint64_t s_base = 0;
	char s_status[96] = "";
	bool s_on[T_Count] = {}, s_was[T_Count] = {};
	int s_val[S_Count] = { 1, 8, 30, 0, 0, 0, 0, 100, 100, 0, 0, 0, 0, 10, 0, 0, 0, 0 };
	struct Req { int op; int arg; };
	Req s_ring[32];
	std::atomic<uint32_t> s_head{0}, s_tail{0};
	uint64_t s_frame = 0, s_lastMs = 0;
	float s_dt = 1.0f / 30.0f;

	const uint32_t kPadL3 = 0x0002, kPadL2 = 0x0100, kPadR2 = 0x0200, kPadL1 = 0x0400, kPadR1 = 0x0800, kPadCross = 0x4000,
		kPadSquare = 0x8000;

	void Result(const char* fmt, ...)
	{
		va_list ap;
		va_start(ap, fmt);
		vsnprintf(s_status, sizeof(s_status), fmt, ap);
		va_end(ap);
		Log("[lab] %s", s_status);
	}
	uint64_t NowMs() { return sceKernelGetProcessTime() / 1000; }
	bool Readable(uint64_t p, uint64_t n)
	{
		SceKernelVirtualQueryInfo info;
		return p && sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) >= 0 && info.isCommitted &&
			(info.protection & SCE_KERNEL_PROT_CPU_READ) && (uint64_t)info.end >= p + n;
	}
	bool Same(const Ref& a, const Ref& b) { return a.lo == b.lo && a.hi == b.hi; }
	float Clamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

	Ref Ped() { Call c(0x6471F11FF69D8A77ull); return c.Run() ? c.Get<Ref>() : Ref{}; }
	Ref Veh(const Ref& ped) { Call c(0xE5D157829F6B52FEull); c.Arg(ped).Arg(0); return c.Run() ? c.Get<Ref>() : Ref{}; }
	Vec3 Coords(const Ref& e) { Call c(0x6C660BB25792A0F9ull); c.Arg(e).Arg(1); c.Run(); return c.Get<Vec3>(); }
	void PlaceAt(const Ref& e, const Vec3& p) { Call c(0x53E25C7ADC65CCAEull); c.Arg(e).Arg(p).Arg(1).Arg(1).Arg(1).Arg(1).Run(); }
	void SetVel(const Ref& e, float x, float y, float z) { Call c(0x91692E90E3664484ull); c.Arg(e).Arg(Vec3{ x, y, z, 0 }).Run(); }
	Vec3 GetVel(const Ref& e) { Call c(0x95BE623A0D24F67Eull); c.Arg(e).Arg(0); c.Run(); return c.Get<Vec3>(); }
	void SetHeading(const Ref& e, float h) { Call c(0xBA3B9AE430D463F9ull); c.Arg(e).Arg(h).Run(); }
	void Freeze(const Ref& e, bool on) { Call c(0x294E68AB82610485ull); c.Arg(e).Arg(on).Run(); }
	void CanRagdoll(const Ref& ped, bool on) { Call c(0xA95AB1D54ED7C88Full); c.Arg(ped).Arg(on).Run(); }
	Vec3 GameCam(int mode) { Call c(0xA7D6A859FDAD2D4Aull); c.Arg(mode); c.Run(); return c.Get<Vec3>(); }

	bool CamFwd(Vec3* f);
	Vec3 Coords(const Ref& e);
	Vec3 CamPos(const Ref& ped)
	{
		Vec3 me = Coords(ped);
		Vec3 c; { Call k(0x13D4BE90ACAD1FDAull); k.Run(); c = k.Get<Vec3>(); }
		float dx = c.x - me.x, dy = c.y - me.y, dz = c.z - me.z;
		if (dx * dx + dy * dy + dz * dz < 25.0f * 25.0f && (c.x != 0.0f || c.y != 0.0f)) return c;
		Vec3 f; if (!CamFwd(&f)) f = Vec3{ 0, 1, 0, 0 };
		return Vec3{ me.x - f.x * 4.0f, me.y - f.y * 4.0f, me.z + 1.5f, 0 };
	}

	Vec3 CamRot()
	{
		Vec3 f; if (!CamFwd(&f)) return GameCam(2);
		float h = sqrtf(f.x * f.x + f.y * f.y);
		return Vec3{ atan2f(f.z, h) * 57.29578f, 0, atan2f(-f.x, f.y) * 57.29578f, 0 };
	}
	int EntityType(const Ref& e) { Call c(0x5B994B1F68096953ull); c.Arg(e); return c.Run() ? c.Get<int>() : 0; }
	bool Alive(const Ref& ped) { Call c(0x7B4746AD264EF619ull); c.Arg(ped); return c.Run() && c.Get<int>() == 0; }
	bool HasWeapon(const Ref& ped, uint32_t h) { Call c(0x770BD74372134FD0ull); c.Arg(ped).Arg((uint64_t)h).Arg(0).Arg(0); return c.Run() && (c.Get<int>() & 1); }
	uint32_t s_weapOut[4];
	uint32_t CurrentWeapon(const Ref& ped)
	{
		s_weapOut[0] = 0;
		Call c(0x465FE2ABC5781BB4ull); c.Arg(ped).Arg((uint64_t)&s_weapOut[0]).Arg(0).Arg(0); c.Run();
		return s_weapOut[0];
	}
	Ref RefOfPtr(uint8_t* e) { Ref r{}; if (e) Gta6::FunRef(e, &r.lo, &r.hi); return r; }

	bool CamFwd(Vec3* f)
	{
		const float* p = (const float*)(s_base + 0xD826980);
		static int s_ok = -1;
		if (s_ok < 0) s_ok = Readable((uint64_t)p, 12) ? 1 : 0;
		if (!s_ok) return false;
		float l = sqrtf(p[0] * p[0] + p[1] * p[1] + p[2] * p[2]);
		if (l < 0.5f || l > 1.5f) return false;
		*f = { p[0] / l, p[1] / l, p[2] / l, 0 };
		return true;
	}
	float CamYawDeg(const Vec3& f) { return atan2f(-f.x, f.y) * 57.29578f; }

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
	bool WaypointPos(float* x, float* y)
	{
		uint64_t wp = *(volatile uint64_t*)(s_base + 0xAF92958);
		if (!Readable(wp, 0x150) || *(volatile uint8_t*)(wp + 0x14A) != 0) return false;
		*x = *(volatile float*)(wp + 0xD0);
		*y = *(volatile float*)(wp + 0xD4);
		return *x != 0.0f || *y != 0.0f;
	}
	uint32_t Pad() { return Menu::IsOpen() ? 0 : Input::LiveButtons(); }
	void Stick(float* lx, float* ly)
	{
		uint32_t s = Input::Sticks();
		float x = ((int)(s & 0xFF) - 128) / 127.0f, y = ((int)((s >> 8) & 0xFF) - 128) / 127.0f;
		*lx = fabsf(x) < 0.15f ? 0 : x; *ly = fabsf(y) < 0.15f ? 0 : y;
		if (Menu::IsOpen()) *lx = *ly = 0;
	}

	struct GarageSlot { uint64_t model; int n; uint32_t parts[96]; };
	GarageSlot s_garage[10];
	bool s_garageLoaded = false;
	char s_garageText[64] = "";
	void GarageLoad()
	{
		s_garageLoaded = true;
		memset(s_garage, 0, sizeof(s_garage));
		int fd = sceKernelOpen("/data/GTA6Menu/garage.txt", SCE_KERNEL_O_RDONLY, 0);
		if (fd < 0) return;
		static char buf[12288];
		int len = (int)sceKernelRead(fd, buf, sizeof(buf) - 1);
		sceKernelClose(fd);
		if (len <= 0) return;
		buf[len] = 0;
		char* p = buf;
		while (*p) {
			char* end = nullptr;
			long slot = strtol(p, &end, 10);
			if (end == p) break;
			p = end;
			unsigned long long model = strtoull(p, &end, 16); p = end;
			long n = strtol(p, &end, 10); p = end;
			if (slot >= 1 && slot <= 10) {
				GarageSlot& g = s_garage[slot - 1];
				g.model = model; g.n = 0;
				for (long i = 0; i < n; i++) {
					unsigned long v = strtoul(p, &end, 16);
					if (end == p) break;
					p = end;
					if (g.n < 96) g.parts[g.n++] = (uint32_t)v;
				}
			}
			while (*p && *p != '\n') p++;
			if (*p) p++;
		}
	}
	void GarageWrite()
	{
		sceKernelMkdir("/data/GTA6Menu", 0777);
		int fd = sceKernelOpen("/data/GTA6Menu/garage.txt", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
		if (fd < 0) { Result("garage: can't write the file (%x)", fd); return; }
		char line[1200];
		for (int s = 0; s < 10; s++) {
			const GarageSlot& g = s_garage[s];
			if (!g.model) continue;
			int k = snprintf(line, sizeof(line), "%d %016llx %d", s + 1, (unsigned long long)g.model, g.n);
			for (int i = 0; i < g.n && k < (int)sizeof(line) - 12; i++) k += snprintf(line + k, sizeof(line) - k, " %08x", g.parts[i]);
			k += snprintf(line + k, sizeof(line) - k, "\n");
			sceKernelWrite(fd, line, k);
		}
		sceKernelClose(fd);
	}
	enum GStage { G_Idle, G_SaveWait, G_SpawnWait, G_Settle, G_Parts, G_Verify, G_VerifyWait };
	struct GarageJob { GStage st; int slot; uint64_t untilMs; Ref prevVeh, car; int next, tries, added, removed; uint64_t model; uint32_t got[128]; int gotN; } s_gj = {};
	void GarageStart(int op, const Ref& ped, const Ref& veh)
	{
		if (!s_garageLoaded) GarageLoad();
		int slot = s_val[S_GarageSlot] < 1 ? 1 : s_val[S_GarageSlot] > 10 ? 10 : s_val[S_GarageSlot];
		if (s_gj.st != G_Idle) { Result("garage: busy, try again"); return; }
		if (op == A_GarageClear) { s_garage[slot - 1].model = 0; s_garage[slot - 1].n = 0; GarageWrite(); Result("garage: slot %d cleared", slot); return; }
		if (op == A_GarageSave) {
			if (!veh.Valid()) { Result("garage: sit in the car first"); return; }
			Gta6::RequestGarageRead();
			s_gj = { G_SaveWait, slot, NowMs() + 3000 };
			Result("garage: reading the car...");
			return;
		}
		const GarageSlot& g = s_garage[slot - 1];
		if (!g.model) { Result("garage: slot %d is empty", slot); return; }
		Gta6::RequestSpawnHash(g.model);
		s_gj = { G_SpawnWait, slot, NowMs() + 12000, veh };
		Result("garage: spawning slot %d...", slot);
	}
	void GarageStep(const Ref& ped, const Ref& veh)
	{
		if (s_gj.st == G_Idle) return;
		uint64_t now = NowMs();
		GarageSlot& g = s_garage[s_gj.slot - 1];
		switch (s_gj.st) {
		case G_SaveWait: {
			uint64_t model = 0; int n = 0;
			if (Gta6::GarageReadDone(&model, s_gj.got, 128, &n)) {
				if (!model) { Result("garage: car model not found, not saved"); s_gj.st = G_Idle; break; }
				g.model = model; g.n = n > 96 ? 96 : n;
				for (int i = 0; i < g.n; i++) g.parts[i] = s_gj.got[i];
				GarageWrite();
				Result("garage: slot %d saved (%d parts)", s_gj.slot, g.n);
				s_gj.st = G_Idle;
			} else if (now > s_gj.untilMs) { Result("garage: no answer, not saved"); s_gj.st = G_Idle; }
			break;
		}
		case G_SpawnWait:
			if (veh.Valid() && !Same(veh, s_gj.prevVeh)) { s_gj.car = veh; s_gj.st = G_Settle; s_gj.untilMs = now + 1200; }
			else if (now > s_gj.untilMs) { Result("garage: spawn of slot %d timed out", s_gj.slot); s_gj.st = G_Idle; }
			break;
		case G_Settle:
			if (now >= s_gj.untilMs) { s_gj.st = G_Parts; s_gj.next = 0; s_gj.added = 0; s_gj.removed = 0; s_gj.tries++; }
			break;
		case G_Parts: {
			if (!veh.Valid() || !Same(veh, s_gj.car)) { Result("garage: left the car, parts not fitted"); s_gj.st = G_Idle; break; }

			int total = g.n + s_gj.gotN;
			for (int k = 0; k < 2 && s_gj.next < total; k++, s_gj.next++) {
				if (s_gj.next < g.n) {
					uint32_t h = g.parts[s_gj.next];
					bool have = false;
					for (int i = 0; i < s_gj.gotN && !have; i++) have = s_gj.got[i] == h;
					if (have) continue;
					Call c(0xF8D9720AB9633C40ull); c.Arg(veh).Arg((uint64_t)h).Run();
					s_gj.added++;
				} else {
					uint32_t h = s_gj.got[s_gj.next - g.n];
					bool want = false;
					for (int i = 0; i < g.n && !want; i++) want = g.parts[i] == h;
					if (want || !h) continue;
					Call c(0xBAF45734DD937C4Eull); c.Arg(veh).Arg((uint64_t)h).Run();
					s_gj.removed++;
				}
			}
			if (s_gj.next >= total) {
				Call k(0x588ADBCC60B33179ull); k.Arg(veh).Arg(1).Run();
				Log("[lab] garage: slot %d try %d: %d added, %d removed", s_gj.slot, s_gj.tries, s_gj.added, s_gj.removed);
				s_gj.st = G_Verify; s_gj.untilMs = now + 1500;
			}
			break;
		}
		case G_Verify:
			if (now >= s_gj.untilMs) { Gta6::RequestGarageRead(); s_gj.st = G_VerifyWait; s_gj.untilMs = now + 3000; }
			break;
		case G_VerifyWait: {
			uint64_t model = 0; int n = 0;
			if (Gta6::GarageReadDone(&model, s_gj.got, 128, &n)) {
				s_gj.gotN = n;
				int missing = 0, extra = 0;
				for (int i = 0; i < g.n; i++) { bool have = false; for (int j = 0; j < n && !have; j++) have = s_gj.got[j] == g.parts[i]; missing += !have; }
				for (int j = 0; j < n; j++) { bool want = false; for (int i = 0; i < g.n && !want; i++) want = g.parts[i] == s_gj.got[j]; extra += !want && s_gj.got[j]; }
				if ((missing || extra) && s_gj.tries < 3) { s_gj.st = G_Parts; s_gj.next = 0; s_gj.added = 0; s_gj.removed = 0; s_gj.tries++; }
				else { Result("garage: slot %d spawned, %d of %d parts on", s_gj.slot, g.n - missing, g.n); s_gj.st = G_Idle; }
			} else if (now > s_gj.untilMs) { Result("garage: slot %d spawned (parts not checked)", s_gj.slot); s_gj.st = G_Idle; }
			break;
		}
		default: s_gj.st = G_Idle; break;
		}
	}

	const uint32_t kWeapons[] = {
		0x63701876u, 0x29EB8AE0u, 0xB46F4EFEu, 0x362C337Eu, 0x5875B5DCu, 0x58A6DAA2u, 0x9FCAD864u, 0xA0F6D6A7u,
		0x63900E61u, 0xB0942FB7u, 0x796A1F2Au, 0xA96D4140u, 0x40C2BFB8u, 0x78F78BADu, 0x5EA6E528u, 0x3B209582u,
		0x42A2194Au, 0x9B877501u, 0xEDDA1BF8u, 0x241C85A2u, 0x817F229Bu, 0x73C0E6BDu, 0xF238661Cu, 0x2E40179Cu,
		0xA4C51AAEu, 0x218CBD7Du, 0x8A47693Cu, 0x62315124u, 0x6EE185ACu, 0xDD26FA33u, 0x3A7F4DE1u, 0xF6A49C8Cu,
		0xD20C3144u, 0x298D4E30u, 0x1CDD313Eu, 0x01B42DD9u, 0x5DD5E66Du, 0xB371B958u, 0xE685E32Fu, 0xACBF3E81u,
		0xCF339C0Du, 0x77080F3Eu, 0x5694B416u, 0xF6F083A9u, 0x2F824957u, 0x13A8DC79u, 0x3DB03763u, 0xC4E9D4EDu,
		0xD1882243u, 0xF2FB85F4u, 0x9C7767FEu, 0x7115D13Au, 0x1FEF3CBDu, 0x5DDF8E20u, 0x9A605B86u, 0x82ACE2D4u,
		0xC24E18BFu, 0x517AB3F0u, 0x25EAE03Cu, 0xA13BCF8Eu, 0x7F0243FEu, 0xE33BF980u, 0xCECD88ABu, 0xF591E1D5u,
		0xA856495Au, 0x29E48687u, 0x304358EDu, 0xE9578D10u, 0x8D6185FCu, 0x98E79C22u, 0xF59F9D17u, 0xD5B28DE0u,
		0x92B24A47u, 0x4969611Cu, 0xD39BACD9u, 0xEC26DA4Au, 0xBB98E9A9u, 0x1F1A340Cu, 0x6B992EEEu, 0xED6E6008u,
		0x72E7B75Cu, 0x2EDAFB4Bu, 0xDC972F17u, 0x25DCBACCu, 0xFB1F3128u, 0x027DF103u, 0x44B3E022u, 0xA17B7528u,
		0x3DEF9F33u, 0xC64CC482u, 0x8A545EC9u, 0x6531E559u, 0x665A20B5u, 0x0208AC5Fu, 0xB77A8708u, 0x300AEA9Fu,
		0x2B14D923u, 0x9BFBEA47u, 0x74FBF8D2u, 0x1D1EABBBu, 0x7B806ACEu, 0xC35C9BF1u, 0x6D3C24F6u, 0x48281305u,
		0x9B1C613Cu, 0xA6023444u, 0xCCCA787Du, 0xEBA4BBDEu, 0xA2FB1CAEu, 0xA120AF7Bu, 0xD17E2826u,
	};
	const int kWeaponCount = (int)(sizeof(kWeapons) / sizeof(kWeapons[0]));
	const uint32_t kParachute = 0x028751E7u;
	enum WMode { W_Idle, W_GiveAll, W_Save, W_Restore };
	struct WeapJob { WMode mode; int next, given, owned; uint32_t key; } s_wj = {};
	uint32_t s_loadout[4] = {}; uint32_t s_loadoutKey = 0; bool s_loadoutSet = false;
	void WeaponStep(const Ref& ped)
	{
		if (s_wj.mode == W_Idle) return;
		for (int k = 0; k < 12 && s_wj.next < kWeaponCount; k++, s_wj.next++) {
			int i = s_wj.next;
			bool want = s_wj.mode != W_Restore || (s_loadout[i >> 5] >> (i & 31) & 1);
			if (!want) continue;
			bool have = HasWeapon(ped, kWeapons[i]);
			if (s_wj.mode == W_Save) { if (have) { s_loadout[i >> 5] |= 1u << (i & 31); s_wj.owned++; } continue; }
			if (have) { s_wj.owned++; continue; }
			Gta6::RequestGiveHash(kWeapons[i]);
			s_wj.given++;
		}
		if (s_wj.next < kWeaponCount) return;
		if (s_wj.mode == W_Save) {
			if (s_wj.owned) { s_loadoutSet = true; s_loadoutKey = s_wj.key; Result("loadout saved: %d weapons", s_wj.owned); }
			else { memset(s_loadout, 0, sizeof(s_loadout)); Result("save loadout: no weapons owned"); }
		} else if (s_wj.mode == W_GiveAll) Result("give all weapons: %d queued, %d already owned", s_wj.given, s_wj.owned);
		else Result("loadout restore: %d queued, %d already owned", s_wj.given, s_wj.owned);
		s_wj.mode = W_Idle;
	}
	void WeaponStart(int op)
	{
		if (op == A_GiveParachute) { Gta6::RequestGiveHash(kParachute); Result("parachute given"); return; }
		if (s_wj.mode != W_Idle) { Result("weapons: still running"); return; }
		uint32_t key = Gta6More::CharacterKey();
		if (op == A_RestoreLoadout) {
			if (!s_loadoutSet) { Result("restore loadout: save one first"); return; }
			if (key && s_loadoutKey && key != s_loadoutKey) { Result("restore loadout: it belongs to the other character"); return; }
		}
		if (op == A_SaveLoadout) memset(s_loadout, 0, sizeof(s_loadout));
		s_wj = { op == A_GiveAllWeapons ? W_GiveAll : op == A_SaveLoadout ? W_Save : W_Restore, 0, 0, 0, key };
	}

	int s_cam = 0, s_camMode = 0;
	Vec3 s_camPos;
	float s_orbitAngle = 0;
	Ref s_camFrozen{};
	void CamCreate(int mode, const Ref& ped, const Ref& veh)
	{
		Call cc(0x15B993B9A8320786ull); cc.Arg((uint64_t)0x019286A9u).Arg(0);
		if (!cc.Run()) { Result("camera: native missing"); return; }
		s_cam = cc.Get<int>();
		Call ex(0x89B028FBEAC52BA8ull); ex.Arg(s_cam);
		if (!ex.Run() || !(ex.Get<int>() & 1)) { Result("camera: not created (%d)", s_cam); s_cam = 0; return; }
		{ Call c(0x9EC7FF3778D6A435ull); c.Arg(s_cam).Arg(1).Run(); }
		{ Call c(0x1B6BD1B0CCD7EE98ull); c.Arg(1).Arg(0).Arg(0).Arg(1).Arg(0).Arg(0).Run(); }
		s_camMode = mode;
		s_camPos = CamPos(ped);
		Vec3 p = Coords(ped);
		s_orbitAngle = atan2f(s_camPos.x - p.x, s_camPos.y - p.y);
		if (mode == 1) { s_camFrozen = veh.Valid() ? veh : ped; Freeze(s_camFrozen, true); }
		Result("camera %d on (cam %d)", mode, s_cam);
	}
	void CamDestroy()
	{
		if (!s_camMode) return;
		{ Call c(0x1B6BD1B0CCD7EE98ull); c.Arg(0).Arg(0).Arg(0).Arg(1).Arg(0).Arg(0).Run(); }
		{ Call c(0x2802AEBAB1981F49ull); c.Arg(s_cam).Arg(1).Run(); }
		if (s_camFrozen.Valid()) Freeze(s_camFrozen, false);
		s_camFrozen = Ref{};
		s_cam = 0; s_camMode = 0;
		Result("camera off");
	}
	void CamSet(const Vec3& p, const Vec3& rot)
	{
		{ Call c(0x611B6219061182BEull); c.Arg(s_cam).Arg(p).Arg(0).Run(); }
		{ Call c(0xF52878E69C20597Eull); c.Arg(s_cam).Arg(rot).Arg(2).Arg(0).Run(); }
	}

	std::atomic<bool> s_tpcReq{false};
	float s_tpcX = 0, s_tpcY = 0, s_tpcZ = 0, s_tpcT = 0, s_tpcDur = 1, s_tpcYaw = 0, s_tpcDist = 0, s_tpcH = 50;
	int s_tpcSt = 0, s_tpcCam = 0;
	bool s_tpcMoved = false;
	Vec3 s_tpcA, s_tpcB, s_tpcRa, s_tpcRb;
	float Smooth(float t) { t = Clamp(t, 0, 1); return t * t * (3 - 2 * t); }
	float LerpAng(float a, float b, float s) { float d = fmodf(b - a + 540.0f, 360.0f) - 180.0f; return a + d * s; }
	void TpcSeg(const Vec3& a, const Vec3& ra, const Vec3& b, const Vec3& rb, float dur)
	{
		s_tpcA = a; s_tpcRa = ra; s_tpcB = b; s_tpcRb = rb; s_tpcT = 0; s_tpcDur = dur;
	}
	void TpcCamSet(const Vec3& p, const Vec3& rot)
	{
		{ Call c(0x611B6219061182BEull); c.Arg(s_tpcCam).Arg(p).Arg(0).Run(); }

		const float k = 0.0174533f;
		{ Call c(0xF52878E69C20597Eull); c.Arg(s_tpcCam).Arg(Vec3{ rot.x * k, rot.y * k, rot.z * k, 0 }).Arg(2).Arg(0).Run(); }
	}
	void TpcEnd(const char* why)
	{
		if (s_tpcCam) {
			{ Call c(0x1B6BD1B0CCD7EE98ull); c.Arg(0).Arg(0).Arg(0).Arg(1).Arg(0).Arg(0).Run(); }
			{ Call c(0x2802AEBAB1981F49ull); c.Arg(s_tpcCam).Arg(1).Run(); }
		}
		if (!s_tpcMoved) Gta6::TeleportDirect(s_tpcX, s_tpcY, s_tpcZ);
		s_tpcCam = 0; s_tpcSt = 0; s_tpcMoved = true;
		Log("[lab] teleport cam: %s", why);
	}
	void TpcStep(const Ref& ped)
	{
		if (s_tpcReq.exchange(false)) {
			if (s_tpcSt || s_camMode) { Gta6::TeleportDirect(s_tpcX, s_tpcY, s_tpcZ); return; }
			s_tpcMoved = false;
			Call cc(0x15B993B9A8320786ull); cc.Arg((uint64_t)0x019286A9u).Arg(0);
			if (!cc.Run()) { TpcEnd("camera native missing, plain teleport"); return; }
			s_tpcCam = cc.Get<int>();
			Call ex(0x89B028FBEAC52BA8ull); ex.Arg(s_tpcCam);
			if (!ex.Run() || !(ex.Get<int>() & 1)) { s_tpcCam = 0; TpcEnd("camera not created, plain teleport"); return; }
			{ Call c(0x9EC7FF3778D6A435ull); c.Arg(s_tpcCam).Arg(1).Run(); }
			{ Call c(0x1B6BD1B0CCD7EE98ull); c.Arg(1).Arg(0).Arg(0).Arg(1).Arg(0).Arg(0).Run(); }
			Vec3 c0 = CamPos(ped), r0 = CamRot();
			float dx = s_tpcX - c0.x, dy = s_tpcY - c0.y;
			s_tpcDist = sqrtf(dx * dx + dy * dy);
			s_tpcYaw = atan2f(-dx, dy) * 57.29578f;
			TpcCamSet(c0, r0);
			r0.y = 0;

			s_tpcH = Clamp(s_tpcDist * 0.06f, 50.0f, 400.0f);
			TpcSeg(c0, r0, Vec3{ c0.x, c0.y, c0.z + s_tpcH, 0 }, Vec3{ -40.0f, 0, s_tpcYaw, 0 }, Clamp(s_tpcH / 120.0f, 1.2f, 2.5f));
			{ Vec3 me = Coords(ped); Log("[lab] teleport cam: cam %.0f %.0f %.0f (me %.0f %.0f %.0f) rot %.0f %.0f %.0f, heading %.0f", c0.x, c0.y, c0.z, me.x, me.y, me.z, r0.x, r0.y, r0.z, s_tpcYaw); }
			s_tpcSt = 1;
			Log("[lab] teleport cam: start, %.0f m to %.0f %.0f %.0f", s_tpcDist, s_tpcX, s_tpcY, s_tpcZ);
		}
		if (!s_tpcSt) return;
		if (!ped.Valid()) { TpcEnd("player gone"); return; }
		s_tpcT += s_dt;
		float s = Smooth(s_tpcT / s_tpcDur);
		Vec3 p{ s_tpcA.x + (s_tpcB.x - s_tpcA.x) * s, s_tpcA.y + (s_tpcB.y - s_tpcA.y) * s, s_tpcA.z + (s_tpcB.z - s_tpcA.z) * s, 0 };
		Vec3 r{ LerpAng(s_tpcRa.x, s_tpcRb.x, s), LerpAng(s_tpcRa.y, s_tpcRb.y, s), LerpAng(s_tpcRa.z, s_tpcRb.z, s), 0 };
		TpcCamSet(p, r);
		if (s_tpcSt == 2 && (s_frame & 7) == 0) { Call c(0x99BABF1DDA091077ull); c.Arg(Vec3{ s_tpcX, s_tpcY, s_tpcZ, 0 }).Arg(0).Arg(0).Run(); }
		if (s_tpcT < s_tpcDur) return;
		if (s_tpcSt == 1) {
			Gta6::TeleportDirect(s_tpcX, s_tpcY, s_tpcZ);
			s_tpcMoved = true;
			float yr = s_tpcYaw * 0.0174533f, fx = -sinf(yr), fy = cosf(yr);
			float hz = s_tpcB.z > s_tpcZ + s_tpcH ? s_tpcB.z : s_tpcZ + s_tpcH;
			float back = s_tpcH * 0.6f;
			TpcSeg(s_tpcB, s_tpcRb, Vec3{ s_tpcX - fx * back, s_tpcY - fy * back, hz, 0 }, Vec3{ -50.0f, 0, s_tpcYaw, 0 },
				Clamp(s_tpcDist / 900.0f, 2.0f, 7.0f));
			s_tpcSt = 2;
		} else if (s_tpcSt == 2) {

			Ref veh = Veh(ped);
			const Ref& e = veh.Valid() ? veh : ped;
			Vec3 me = Coords(e);
			Call hd(0x91D0AAF83DCF226Aull); hd.Arg(e);
			float h = hd.Run() ? hd.Get<float>() : s_tpcYaw;
			if (h != h) h = s_tpcYaw;
			float hr = h * 0.0174533f, back = veh.Valid() ? 7.0f : 4.5f;
			Vec3 end{ me.x + sinf(hr) * back, me.y - cosf(hr) * back, me.z + (veh.Valid() ? 2.2f : 1.4f), 0 };
			TpcSeg(s_tpcB, s_tpcRb, end, Vec3{ -10.0f, 0, h, 0 }, Clamp(s_tpcH / 100.0f, 1.5f, 3.0f));
			s_tpcSt = 3;
		} else TpcEnd("done");
	}

	void CamStep(const Ref& ped, const Ref& veh)
	{
		int want = s_on[T_FreeCam] ? 1 : s_on[T_OrbitCam] ? 2 : 0;
		if (s_on[T_FreeCam] && s_on[T_OrbitCam]) {
			if (s_camMode == 1) { s_on[T_FreeCam] = false; want = 2; } else { s_on[T_OrbitCam] = false; want = 1; }
		}
		if (want != s_camMode) { CamDestroy(); if (want) CamCreate(want, ped, veh); if (!s_cam) { s_on[T_FreeCam] = s_on[T_OrbitCam] = false; return; } }
		if (!s_camMode) return;
		if (s_camMode == 1) {
			uint32_t b = Pad();
			Vec3 f;
			if (!CamFwd(&f)) f = { 0, 1, 0, 0 };
			float lx, ly;
			Stick(&lx, &ly);
			float speed = (b & kPadL3) ? 40.0f : 10.0f;
			float rx = f.y, ry = -f.x;
			float rl = sqrtf(rx * rx + ry * ry); if (rl > 0.01f) { rx /= rl; ry /= rl; }
			float up = ((b & kPadR1) ? 1.0f : 0.0f) - ((b & kPadL1) ? 1.0f : 0.0f);
			s_camPos.x += (f.x * -ly + rx * lx) * speed * s_dt;
			s_camPos.y += (f.y * -ly + ry * lx) * speed * s_dt;
			s_camPos.z += (f.z * -ly + up) * speed * s_dt;
			s_camPos.x = Clamp(s_camPos.x, -10000, 10000); s_camPos.y = Clamp(s_camPos.y, -10000, 10000); s_camPos.z = Clamp(s_camPos.z, -200, 3000);
			CamSet(s_camPos, GameCam(2));
			if ((s_frame & 7) == 0) { Call c(0x99BABF1DDA091077ull); c.Arg(s_camPos).Arg(0).Arg(0).Run(); }
			if (b & kPadSquare) {
				Vec3 t = s_camPos; float gz;
				if (GroundZ(t.x, t.y, t.z + 2.0f, &gz)) t.z = gz + 1.0f;
				Ref mover = s_camFrozen.Valid() ? s_camFrozen : ped;
				s_on[T_FreeCam] = false;
				CamDestroy();
				PlaceAt(mover, t);
				Result("free cam: landed at %.0f %.0f %.0f", t.x, t.y, t.z);
			}
		} else {
			Vec3 p = Coords(veh.Valid() ? veh : ped);
			float dist = (float)(s_val[S_OrbitDist] < 2 ? 2 : s_val[S_OrbitDist]);
			s_orbitAngle += s_val[S_OrbitSpeed] * 0.0174533f * s_dt;
			if (s_orbitAngle > 6.2831853f) s_orbitAngle -= 6.2831853f;
			if (s_orbitAngle < -6.2831853f) s_orbitAngle += 6.2831853f;
			Vec3 c = { p.x + sinf(s_orbitAngle) * dist, p.y + cosf(s_orbitAngle) * dist, p.z + 1.5f, 0 };
			float dx = p.x - c.x, dy = p.y - c.y, dz = (p.z + 0.5f) - c.z;
			float yaw = atan2f(-dx, dy), pitch = atan2f(dz, sqrtf(dx * dx + dy * dy));
			CamSet(c, Vec3{ pitch, 0, yaw, 0 });
		}
	}

	bool s_flying = false;
	void FlyStep(const Ref& ped, const Ref& veh)
	{
		bool want = (s_on[T_Superman] || s_on[T_Jetpack]) && !veh.Valid() && !s_camMode;
		if (!want) {
			if (s_flying) { CanRagdoll(ped, true); SetVel(ped, 0, 0, 0); Gta6::FunNoFall(false); s_flying = false; Result("flight off"); }
			return;
		}
		if (!s_flying) { CanRagdoll(ped, false); Gta6::FunNoFall(true); s_flying = true; Result("flight on: stick moves, R1 up, L1 down, L3 fast"); }
		uint32_t b = Pad();
		Vec3 f;
		if (!CamFwd(&f)) return;
		float lx, ly;
		Stick(&lx, &ly);
		bool superman = s_on[T_Superman];
		float speed = superman ? ((b & kPadL3) ? 70.0f : 25.0f) : ((b & kPadL3) ? 30.0f : 10.0f);
		float hx = f.x, hy = f.y, hl = sqrtf(hx * hx + hy * hy);
		if (hl > 0.01f) { hx /= hl; hy /= hl; }
		float rx = hy, ry = -hx;
		float up = ((b & kPadR1) ? 1.0f : 0.0f) - ((b & kPadL1) ? 1.0f : 0.0f);
		Vec3 p = Coords(ped);
		float fz = superman ? f.z : 0.0f;
		float mx = superman ? f.x : hx, my = superman ? f.y : hy;
		p.x += (mx * -ly + rx * lx) * speed * s_dt;
		p.y += (my * -ly + ry * lx) * speed * s_dt;
		p.z += (fz * -ly + up * 0.6f) * speed * s_dt;
		PlaceAt(ped, p);
		SetVel(ped, 0, 0, 0);
		SetHeading(ped, CamYawDeg(f));
	}

	uint32_t s_psyCars[8]; int s_psyN = 0; uint64_t s_psyScanFrame = 0, s_psyHoldUntil = 0;
	float CarDist2(uint8_t* e, const Vec3& p) { float x, y, z; Gta6::FunPos(e, &x, &y, &z); return (x - p.x) * (x - p.x) + (y - p.y) * (y - p.y) + (z - p.z) * (z - p.z); }
	void PsychoStep(const Ref& ped, const Ref& veh)
	{
		if (!s_on[T_Psycho] || s_frame < s_psyHoldUntil) return;
		Vec3 p = Coords(ped);
		if (s_frame >= s_psyScanFrame) {
			s_psyScanFrame = s_frame + 30;
			uint8_t* cars[8];
			int n = Gta6::FunNearby(2, p.x, p.y, p.z, 25.0f, cars, 8);
			s_psyN = 0;
			for (int i = 0; i < n; i++) s_psyCars[s_psyN++] = Gta6::FunHandle(cars[i]);
		}
		float t = (float)(s_frame % 3600) * 0.03f;
		for (int i = 0; i < s_psyN; i++) {
			uint8_t* e = Gta6::FunResolveCar(s_psyCars[i]);
			if (!e) continue;
			float a = t + i * (6.2831853f / (s_psyN ? s_psyN : 1));
			float tx = p.x + cosf(a) * 8.0f, ty = p.y + sinf(a) * 8.0f, tz = p.z + 4.0f + sinf(t * 2 + i) * 1.0f;
			float x, y, z;
			Gta6::FunPos(e, &x, &y, &z);
			float vx = Clamp((tx - x) * 3.0f, -25, 25), vy = Clamp((ty - y) * 3.0f, -25, 25), vz = Clamp((tz - z) * 3.0f, -15, 15);
			Gta6::FunSetVel(e, vx, vy, vz);
		}
	}
	void ThrowCars()
	{
		Vec3 f;
		if (!CamFwd(&f)) f = { 0, 1, 0, 0 };
		int n = 0;
		for (int i = 0; i < s_psyN; i++) { uint8_t* e = Gta6::FunResolveCar(s_psyCars[i]); if (e) { Gta6::FunSetVel(e, f.x * 45.0f, f.y * 45.0f, f.z * 45.0f + 3.0f); n++; } }
		s_psyHoldUntil = s_frame + 61;
		s_psyScanFrame = s_frame + 61;
		Result("thrown %d cars", n);
	}
	uint32_t s_pushCars[24]; int s_pushN = 0, s_pushFrames = 0;
	void PushStart(const Ref& ped)
	{
		Vec3 p = Coords(ped);
		uint8_t* cars[24];
		int n = Gta6::FunNearby(2, p.x, p.y, p.z, 30.0f, cars, 24);
		s_pushN = 0;
		for (int i = 0; i < n; i++) s_pushCars[s_pushN++] = Gta6::FunHandle(cars[i]);
		s_pushFrames = 10;
		Result("pushing %d cars away", s_pushN);
	}
	void PushStep(const Ref& ped)
	{
		if (s_pushFrames <= 0) return;
		s_pushFrames--;
		Vec3 p = Coords(ped);
		for (int i = 0; i < s_pushN; i++) {
			uint8_t* e = Gta6::FunResolveCar(s_pushCars[i]);
			if (!e) continue;
			float x, y, z;
			Gta6::FunPos(e, &x, &y, &z);
			float dx = x - p.x, dy = y - p.y, d = sqrtf(dx * dx + dy * dy) + 0.1f;
			Gta6::FunSetVel(e, dx / d * 20.0f, dy / d * 20.0f, 4.0f);
		}
	}
	Ref s_carried{}; int s_carryMode = 0;
	void CarryDetach()
	{
		if (s_carried.Valid()) { Call c(0x4071352C9B321629ull); c.Arg(s_carried).Arg(1).Arg(1).Run(); }
		s_carried = Ref{}; s_carryMode = 0;
	}
	void CarryStep(const Ref& ped, const Ref& veh)
	{
		int mode = s_val[S_Carry] & 3;
		if (mode == s_carryMode && (!mode || veh.Valid())) return;
		CarryDetach();
		if (!mode) { Result("carry: let go"); return; }
		if (!veh.Valid()) { s_val[S_Carry] = 0; Result("carry: get in a vehicle first"); return; }
		uint8_t* mine = Gta6::FunCar();
		Vec3 p = Coords(veh);
		uint8_t* cars[16];
		int n = Gta6::FunNearby(2, p.x, p.y, p.z, 20.0f, cars, 16);
		uint8_t* best = nullptr; float bd = 1e9f;
		for (int i = 0; i < n; i++) { float d = CarDist2(cars[i], p); if (d < bd) { bd = d; best = cars[i]; } }
		if (!best) { s_val[S_Carry] = 0; Result("carry: no car within 20 m"); return; }
		float len = 2.5f, height = 1.5f;
		uint8_t* arch = mine && Readable((uint64_t)mine + 0x20, 8) ? *(uint8_t**)(mine + 0x20) : nullptr;
		if (arch && Readable((uint64_t)arch + 0x44, 8)) {
			float l = *(float*)(arch + 0x44), h = *(float*)(arch + 0x48);
			if (l > 0.5f && l < 15.0f) len = l;
			if (h > 0.3f && h < 8.0f) height = h;
		}
		float oy = mode == 1 ? -(len + 3.0f) : mode == 3 ? len + 3.0f : 0.0f;
		float oz = mode == 2 ? height + 0.8f : 0.6f;
		Ref car = RefOfPtr(best);
		Call c(0x54F86920946442C7ull);
		c.Arg(car).Arg(veh).Arg(-1).Arg(Vec3{ 0, oy, oz, 0 }).Arg(Vec3{ 0, 0, 0, 0 }).Arg(0).Arg(0).Arg(0).Arg(0).Arg(2);
		c.Run();
		s_carried = car; s_carryMode = mode;
		Result("carry: %s (%.0f m away)", CarryName(mode), sqrtf(bd));
	}

	struct FxPair { uint32_t fx, asset; };
	const uint32_t kLoopAsset = 0xB7B5A8D2u;
	const uint32_t kLoopFx[15] = { 0x64C8155Au, 0xA6D6F37Du, 0x0D2B8D34u, 0x7FEF5E0Du, 0x50D6A685u, 0x00B7C342u, 0x5E2416BAu,
		0x343DE174u, 0x227CFEE9u, 0xFE210761u, 0x209703CAu, 0xC4AE8ADDu, 0x02873FC5u, 0xCD96C2DFu, 0x4AAFED8Fu };
	const FxPair kOneShot[9] = { { 0x9BA6BAC9u, 0x4F527C3Cu }, { 0x09830D19u, 0x4F527C3Cu }, { 0xA52E7514u, 0x4F527C3Cu },
		{ 0xA2657AA3u, 0xA2D6E714u }, { 0xA0DBA305u, 0x48F634ADu }, { 0x52C2791Fu, 0x4F527C3Cu }, { 0xFB7A55D2u, 0x48F634ADu },
		{ 0x4F45B437u, 0x4F527C3Cu }, { 0xDD288FCAu, 0x48F634ADu } };
	const FxPair kImpact[11] = { { 0x52C2791Fu, 0x4F527C3Cu }, { 0x11326BBCu, 0x4F527C3Cu }, { 0xD5929C8Du, 0x4F527C3Cu },
		{ 0xA0DBA305u, 0x48F634ADu }, { 0xCE43D22Eu, 0x48F634ADu }, { 0xACC42462u, 0xB6383A18u }, { 0x638405BFu, 0xC27BFEA1u },
		{ 0x2A14DA01u, 0xC0FE6B9Au }, { 0x186898DCu, 0xC27BFEA1u }, { 0x4B3FE1C7u, 0xC27BFEA1u }, { 0x03D2C5F7u, 0xC0FE6B9Au } };
	const uint32_t kBones[5] = { 0x34C53E77u, 0xB35ABA83u, 0xA49BBD43u, 0xAFCE3373u, 0 };
	const uint8_t kColours[6][3] = { { 0, 0, 0 }, { 255, 25, 25 }, { 25, 255, 50 }, { 25, 80, 255 }, { 180, 25, 255 }, { 255, 190, 25 } };

	bool AssetReady(uint32_t asset)
	{
		Call l(0x6EC70A299A448D0Dull); l.Arg((uint64_t)asset);
		bool ok = l.Run() && (l.Get<int>() & 1);
		Call u(ok ? 0x3DCB22ED5EF24F80ull : 0x43F2B1700D4DCAC4ull); u.Arg((uint64_t)asset).Run();
		return ok;
	}
	int FxOnEntity(bool looped, uint32_t fx, const Ref& e, uint32_t boneTag, float scale)
	{
		int64_t bone = -1;
		if (boneTag) { Call b(0x3893EDB145357016ull); b.Arg(e).Arg((uint64_t)boneTag); if (b.Run()) bone = b.Get<int>(); }
		Call c(looped ? 0x4F8D9BFB6F7973B3ull : 0x57CE79C1E5D77DA6ull);
		c.Arg((uint64_t)fx).Arg(e).Arg((uint64_t)bone).Arg(0).Arg(0).Arg(0).Arg(0).Arg(scale).Arg(0).Arg(0).Arg(0).Arg(0).Arg(0);
		return c.Run() ? c.Get<int>() : 0;
	}
	void FxAtCoord(uint32_t fx, const Vec3& p, float scale)
	{
		Call c(0xAEF262DAD70A4BA1ull);
		c.Arg((uint64_t)fx).Arg(p).Arg(0).Arg(0).Arg(scale).Arg(0).Arg(0).Arg(0).Arg(0).Arg(0);
		c.Run();
	}
	void FxStop(int& h) { if (h > 0) { Call c(0x863676D6BA6A670Aull); c.Arg(h).Arg(0).Run(); } h = 0; }
	bool FxAlive(int h) { if (h <= 0) return false; Call c(0x9E1770D5622A500Aull); c.Arg(h); return c.Run() && (c.Get<int>() & 1); }
	void FxColour(int h, float r, float g, float b) { if (h > 0) { Call c(0x9E39EF33DC678603ull); c.Arg(h).Arg(r).Arg(g).Arg(b).Arg(0).Run(); } }
	void Rainbow(float t, float* r, float* g, float* b)
	{
		*r = 0.5f + 0.5f * sinf(t); *g = 0.5f + 0.5f * sinf(t + 2.094f); *b = 0.5f + 0.5f * sinf(t + 4.189f);
	}
	struct LoopFx { int h; int kind; Ref on; };
	LoopFx s_loopMe = {}, s_loopCar = {};
	int s_oneShotPending = 0;
	void LoopKeep(LoopFx& L, int kind, const Ref& e, float scale)
	{
		bool want = kind > 0 && kind <= 15 && e.Valid();
		if (!want) { FxStop(L.h); L.kind = 0; return; }
		bool changed = kind != L.kind || !Same(e, L.on);
		if (!changed && (s_frame % 30) != 7) return;
		if (!changed && FxAlive(L.h)) return;
		FxStop(L.h);
		if (!AssetReady(kLoopAsset)) return;
		L.h = FxOnEntity(true, kLoopFx[kind - 1], e, 0, scale);
		L.kind = kind; L.on = e;
		int col = s_val[S_LoopColour];
		if (col > 0 && col < 6) FxColour(L.h, kColours[col][0] / 255.0f, kColours[col][1] / 255.0f, kColours[col][2] / 255.0f);
		Log("[lab] looped fx %d on %llx -> %d", kind, (unsigned long long)e.lo, L.h);
	}
	int s_lastColour = 0;
	void FxStep(const Ref& ped, const Ref& veh)
	{
		float scale = Clamp(s_val[S_FxScale] * 0.1f, 0.2f, 3.0f);
		if (s_val[S_LoopColour] != s_lastColour) { s_lastColour = s_val[S_LoopColour]; FxStop(s_loopMe.h); FxStop(s_loopCar.h); s_loopMe.kind = s_loopCar.kind = 0; }
		LoopKeep(s_loopMe, s_val[S_LoopMe], ped, scale);
		LoopKeep(s_loopCar, s_val[S_LoopCar], veh, scale);
		if (s_val[S_LoopColour] == 6 && (s_frame % 4) == 0) {
			float r, g, b;
			Rainbow(s_frame * 0.05f, &r, &g, &b);
			FxColour(s_loopMe.h, r, g, b); FxColour(s_loopCar.h, r, g, b);
		}
		if (s_oneShotPending > 0) {
			int i = s_val[S_OneShotFx]; if (i < 0 || i > 8) i = 0;
			const Ref& tgt = s_val[S_OneShotTarget] == 1 ? veh : ped;
			if (!tgt.Valid()) { s_oneShotPending = 0; Result("one-shot FX: get in a vehicle first"); return; }
			if (AssetReady(kOneShot[i].asset)) {
				uint32_t bone = s_val[S_OneShotTarget] == 1 ? 0 : kBones[s_val[S_OneShotBone] % 5];
				FxOnEntity(false, kOneShot[i].fx, tgt, bone, scale);
				Result("FX: %s", OneShotName(i));
				s_oneShotPending = 0;
			} else if (--s_oneShotPending == 0) Result("FX: effect asset did not load");
		}
	}

	int s_shotProbe = 0, s_shotFrames = 0, s_probeKind = 0;
	uint64_t s_lastShotFrame = 0, s_lastTrigFrame = 0;
	uint32_t s_rng = 0x1234567u;
	float Rand01() { s_rng = s_rng * 1664525u + 1013904223u; return (s_rng >> 8) / 16777216.0f; }
	void Bullet(const Ref& ped, const Vec3& from, const Vec3& to, int damage, uint32_t weapon)
	{
		Call c(0x389F90D37989AB34ull);
		c.Arg(from).Arg(to).Arg(damage).Arg(1).Arg((uint64_t)weapon).Arg(ped).Arg(1).Arg(-1.0f).Arg(1);
		c.Run();
	}
	bool AimRay(const Ref& ped, int kind)
	{
		Vec3 f;
		if (!CamFwd(&f)) return false;
		Vec3 c = CamPos(ped);
		s_shotProbe = StartProbe(Vec3{ c.x + f.x, c.y + f.y, c.z + f.z, 0 }, Vec3{ c.x + f.x * 200.0f, c.y + f.y * 200.0f, c.z + f.z * 200.0f, 0 }, 31, ped);
		s_shotFrames = 0; s_probeKind = kind;
		return s_shotProbe != 0;
	}
	void ShotHit(const Ref& ped, const Vec3& at, const Ref& ent)
	{
		bool other = ent.Valid() && !(ent.lo == ped.lo && ent.hi == ped.hi);
		if (s_probeKind == 2) {
			if (!other || EntityType(ent) != 1 || !Alive(ent)) return;
			Vec3 me = Coords(ped);
			Bullet(ped, Vec3{ me.x, me.y, me.z + 0.6f, 0 }, at, 100, CurrentWeapon(ped));
			s_lastTrigFrame = s_frame;
			return;
		}
		if (s_on[T_FireAmmo] && other) { Call c(0x5BB297DD3B238BE7ull); c.Arg(ent).Arg(1.0f).Arg(0).Arg(0).Run(); }
		int imp = s_val[S_ImpactFx];
		if (imp > 0 && imp <= 11 && AssetReady(kImpact[imp - 1].asset)) FxAtCoord(kImpact[imp - 1].fx, at, 1.0f);
		if (s_on[T_Tenfold]) {
			uint32_t w = CurrentWeapon(ped);
			Vec3 me = Coords(ped);
			Vec3 from = { me.x, me.y, me.z + 0.6f, 0 };
			for (int i = 0; i < 9; i++)
				Bullet(ped, from, Vec3{ at.x + (Rand01() - 0.5f) * 3.0f, at.y + (Rand01() - 0.5f) * 3.0f, at.z + (Rand01() - 0.5f) * 2.0f, 0 }, 25, w);
		}
	}
	void GunStep(const Ref& ped)
	{
		bool shots = s_on[T_FireAmmo] || s_on[T_Tenfold] || s_val[S_ImpactFx] > 0;
		bool trig = s_on[T_Triggerbot];
		if (!shots && !trig) { s_shotProbe = 0; return; }
		if (s_shotProbe) {
			int r = ProbeResult(s_shotProbe);
			if (r != 2 && ++s_shotFrames < 8) return;
			s_shotProbe = 0;
			if (r == 2 && s_probe.hit) ShotHit(ped, s_probe.pos, s_probe.ent);
			return;
		}
		if (shots) {
			Call sh(0x32F80E5ECB9E97D7ull); sh.Arg(ped);
			if (sh.Run() && (sh.Get<int>() & 1) && s_frame - s_lastShotFrame >= 6) { s_lastShotFrame = s_frame; AimRay(ped, 1); return; }
		}
		if (trig && (Pad() & kPadL2) && s_frame - s_lastTrigFrame >= 8 && (s_frame & 3) == 0) AimRay(ped, 2);
	}

	struct EmpCar { uint32_t h; float health; };
	EmpCar s_emp[16]; int s_empN = 0;
	void EmpStep(const Ref& ped)
	{
		if (!s_on[T_Emp]) {
			if (s_was[T_Emp]) {
				for (int i = 0; i < s_empN; i++) {
					uint8_t* e = Gta6::FunResolveCar(s_emp[i].h);
					if (e) { Call c(0x74B9AB107423A466ull); c.Arg(RefOfPtr(e)).Arg(s_emp[i].health > 0 ? s_emp[i].health : 1.0f).Run(); }
				}
				Result("EMP off: %d engines given back", s_empN);
				s_empN = 0;
			}
			return;
		}
		if (s_frame % 15) return;
		Vec3 p = Coords(ped);
		uint8_t* cars[6];
		int n = Gta6::FunNearby(2, p.x, p.y, p.z, 30.0f, cars, 6);
		for (int i = 0; i < n && s_empN < 16; i++) {
			uint32_t h = Gta6::FunHandle(cars[i]);
			bool known = false;
			for (int k = 0; k < s_empN && !known; k++) known = s_emp[k].h == h;
			if (known) continue;
			Ref car = RefOfPtr(cars[i]);
			Call g(0xBC4DDF7E6F240053ull); g.Arg(car);
			s_emp[s_empN++] = { h, g.Run() ? g.Get<float>() : 1.0f };
			{ Call c(0x74B9AB107423A466ull); c.Arg(car).Arg(0.0f).Run(); }
			{ Call c(0x3465D18749B305EBull); c.Arg(car).Arg(0).Arg(1).Arg(1).Run(); }
		}
	}

	int s_nvState = 0;
	void NightVisionStep()
	{
		bool aim = s_on[T_NightVisionAim] && (Pad() & kPadL2);
		int want = s_on[T_NightVision] ? 1 : aim ? 2 : 0;
		if (want == s_nvState) return;
		if (want) {
			{ Call c(0xDF6B189FEBC2F881ull); c.Arg((uint64_t)(want == 1 ? 0x86A9A8C1u : 0x865587C1u)).Run(); }
			{ Call c(0x3AB3C0C80248B363ull); c.Arg(1.0f).Run(); }
		} else { Call c(0x3AB3C0C80248B363ull); c.Arg(0.0f).Run(); }
		s_nvState = want;
	}

	const float kLimitKmh[6] = { 0, 30, 50, 80, 120, 160 };
	const float kDriveKmh[3] = { 70, 125, 180 };
	bool s_l2x = false; Ref s_frozenVeh{}, s_keepVeh{};

	const uint32_t kPadCircle = 0x2000;
	bool s_flyTurning = false, s_flyGround = true, s_flyLogged = false;
	uint64_t s_flyProbeFrame = 0;
	Vec3 AngVel(const Ref& e) { Call g(0x9749C5EA51F1FB46ull); g.Arg(e); return g.Run() ? g.Get<Vec3>() : Vec3{ 0, 0, 0, 0 }; }
	void SetAngVel(const Ref& e, const Vec3& a) { Call c(0x6C024422F1CAC1EAull); c.Arg(e).Arg(a).Run(); }

	Vec3 AxisRate(const Vec3& a, const float* ax, float rate)
	{
		float d = rate - (a.x * ax[0] + a.y * ax[1] + a.z * ax[2]);
		return Vec3{ a.x + ax[0] * d, a.y + ax[1] * d, a.z + ax[2] * d, 0 };
	}
	void VehFlyStep(const Ref& veh, uint32_t b)
	{
		uint8_t* car = Gta6::FunCar();
		if (!car || !Readable((uint64_t)car + 0x40, 0x30)) return;
		const float* rgt = (const float*)(car + 0x40);
		const float* fwd = (const float*)(car + 0x50);
		Vec3 v = GetVel(veh);
		float sp = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
		if (s_frame - s_flyProbeFrame >= 2) {
			s_flyProbeFrame = s_frame;
			Vec3 p = Coords(veh);
			float gz;
			s_flyGround = GroundZ(p.x, p.y, p.z + 1.0f, &gz) && p.z - gz < 1.8f;
		}
		bool air = !s_flyGround;
		if (b & kPadL2) SetVel(veh, 0, 0, 0);
		else if (b & kPadR2) {
			float ns = sp + 15.0f * s_dt; if (ns > 150.0f) ns = 150.0f;
			if (air) SetVel(veh, fwd[0] * ns, fwd[1] * ns, fwd[2] * ns);
			else { Call c(0x60ED09180606D50Bull); c.Arg(veh).Arg(ns).Arg(0).Run(); }
		}
		bool l = (b & kPadSquare) != 0, r = (b & kPadCircle) != 0;
		float lx, ly; Stick(&lx, &ly);
		if (air && (l != r || ly != 0)) {
			Vec3 a = AngVel(veh);
			const float up[3] = { 0, 0, 1 };
			if (l != r) a = AxisRate(a, up, l ? 0.7f : -0.7f);
			if (ly != 0) a = AxisRate(a, rgt, ly * 1.5f);
			SetAngVel(veh, a);
			s_flyTurning = true;
		} else if (s_flyTurning) {
			Vec3 a = AngVel(veh);
			const float up[3] = { 0, 0, 1 };
			a = AxisRate(AxisRate(a, up, 0), rgt, 0);
			SetAngVel(veh, a);
			s_flyTurning = false;
		}

		if (!air && sp >= 40.0f) {
			SetAngVel(veh, AxisRate(AngVel(veh), rgt, 1.2f));
			if (v.z < 3.0f) SetVel(veh, v.x, v.y, 3.0f);
			if (!s_flyLogged) { Log("[lab] vehicle fly: take-off at %.0f km/h", sp * 3.6f); s_flyLogged = true; }
		} else if (air) s_flyLogged = false;
	}

	void VehicleStep(const Ref& ped, const Ref& veh)
	{

		if (s_on[T_FreezeVeh] && veh.Valid()) {
			if (!Same(veh, s_frozenVeh) || (s_frame % 15) == 0) { if (!Same(veh, s_frozenVeh)) { if (s_frozenVeh.Valid()) Freeze(s_frozenVeh, false); SetVel(veh, 0, 0, 0); } Freeze(veh, true); s_frozenVeh = veh; }
		} else if (s_frozenVeh.Valid()) { Freeze(s_frozenVeh, false); s_frozenVeh = Ref{}; }

		if (s_on[T_KeepEngine] && veh.Valid() && (!Same(veh, s_keepVeh) || (s_frame % 30) == 0)) {
			{ Call c(0x17C5DC7CEAB64580ull); c.Arg(veh).Arg(1).Run(); }
			if (!Same(veh, s_keepVeh)) { Call c(0x6AD351829D60F5F1ull); c.Arg(veh).Arg(2).Run(); }
			{ Call c(0x3465D18749B305EBull); c.Arg(veh).Arg(1).Arg(1).Arg(0).Run(); }
			s_keepVeh = veh;
		} else if (!s_on[T_KeepEngine] && s_keepVeh.Valid()) {
			{ Call c(0x17C5DC7CEAB64580ull); c.Arg(s_keepVeh).Arg(0).Run(); }
			{ Call c(0x6AD351829D60F5F1ull); c.Arg(s_keepVeh).Arg(0).Run(); }
			s_keepVeh = Ref{};
		}
		if (!veh.Valid()) return;
		uint32_t b = Pad();

		bool l2x = (b & (kPadL2 | kPadCross)) == (kPadL2 | kPadCross);
		if (s_on[T_InstantStop] && l2x && !s_l2x) { Call c(0x60ED09180606D50Bull); c.Arg(veh).Arg(0.0f).Arg(0).Run(); }
		s_l2x = l2x;
		if (s_on[T_VehFly]) VehFlyStep(veh, b);
		else if (s_flyTurning) { Vec3 a = AngVel(veh); a.x = a.y = a.z = 0; SetAngVel(veh, a); s_flyTurning = false; }

		int lim = s_val[S_SpeedLimit];
		if (lim > 0 && lim < 6) {
			Vec3 v = GetVel(veh);
			float sp = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z), max = kLimitKmh[lim] / 3.6f;
			if (sp > max && sp > 0.1f) { float k = max / sp; SetVel(veh, v.x * k, v.y * k, v.z * k); }
		}

		if (s_on[T_TwoWheels] && (b & kPadR1)) {
			uint8_t* car = Gta6::FunCar();
			if (car && Readable((uint64_t)car + 0x40, 0x20)) {
				const float* rgt = (const float*)(car + 0x40);
				const float* fwd = (const float*)(car + 0x50);
				float target = s_val[S_TwoWheelSide] ? -0.45f : 0.45f;
				float w = Clamp((target - rgt[2]) * 6.0f, -4.0f, 4.0f);

				Call g(0x9749C5EA51F1FB46ull); g.Arg(veh);
				Vec3 a = g.Run() ? g.Get<Vec3>() : Vec3{ 0, 0, 0, 0 };
				float d = w - (a.x * fwd[0] + a.y * fwd[1] + a.z * fwd[2]);
				Call c(0x6C024422F1CAC1EAull); c.Arg(veh).Arg(Vec3{ a.x + fwd[0] * d, a.y + fwd[1] * d, a.z + fwd[2] * d, 0 }).Run();
			}
		}
	}
	int s_hb = 100, s_hs = 100, s_hr = 0; bool s_hd = false;
	void HandlingSync()
	{
		int b = s_val[S_Brake], s = s_val[S_Steer], r = s_val[S_Ride]; bool d = s_on[T_Drift];
		if (b == s_hb && s == s_hs && r == s_hr && d == s_hd) return;
		s_hb = b; s_hs = s; s_hr = r; s_hd = d;
		Gta6::SetHandling(b, s, r, d);
	}
	void AutoDrive(const Ref& ped, const Ref& veh)
	{
		if (!veh.Valid()) { Result("auto-drive: get in a vehicle first"); return; }
		{ Call c(0xDDD5FF1AB18934A8ull); c.Arg(ped); if (c.Run() && c.Get<int>() != -1) { Result("auto-drive: only from the driver seat"); return; } }
		float x, y;
		if (!WaypointPos(&x, &y)) { Result("auto-drive: set a waypoint first"); return; }
		float z;
		if (!GroundZ(x, y, 500.0f, &z)) z = Coords(veh).z;
		int si = s_val[S_AutoDriveSpeed]; if (si < 0 || si > 2) si = 0;
		Call c(0xC3101D11E6A5114Eull);
		c.Arg(ped).Arg(veh).Arg(Vec3{ x, y, z, 0 }).Arg(kDriveKmh[si] / 3.6f).Arg((uint64_t)0x104083).Arg(10.0f);
		Result("auto-drive to waypoint %s: hands off the controls", c.Run() ? "on" : "native missing");
	}

	int s_fogNext = -1;
	void FogStep()
	{
		if (s_fogNext < 0) return;
		for (int k = 0; k < 48 && s_fogNext < 66 * 66; k++, s_fogNext++) {
			float x = -6500.0f + 200.0f * (s_fogNext % 66), y = -6500.0f + 200.0f * (s_fogNext / 66);
			Call c(0xA99134918CCB7BFDull); c.Arg(Vec3{ x, y, 0, 0 }).Arg(0).Run();
		}
		if (s_fogNext >= 66 * 66) { s_fogNext = -1; Result("map fog revealed"); }
	}
	uint32_t s_frozenTraffic[24]; int s_frozenN = 0;
	void TrafficStep(const Ref& ped)
	{
		if (!s_on[T_FreezeTraffic]) {
			if (s_frozenN) {
				for (int i = 0; i < s_frozenN; i++) { uint8_t* e = Gta6::FunResolveCar(s_frozenTraffic[i]); if (e) Freeze(RefOfPtr(e), false); }
				Result("traffic unfrozen (%d)", s_frozenN);
				s_frozenN = 0;
			}
			return;
		}
		if (s_frame % 30) return;
		Vec3 p = Coords(ped);
		uint8_t* cars[24];
		int n = Gta6::FunNearby(2, p.x, p.y, p.z, 30.0f, cars, 24);
		for (int i = 0; i < n && s_frozenN < 24; i++) {
			uint32_t h = Gta6::FunHandle(cars[i]);
			bool known = false;
			for (int k = 0; k < s_frozenN && !known; k++) known = s_frozenTraffic[k] == h;
			if (known) continue;
			Freeze(RefOfPtr(cars[i]), true);
			s_frozenTraffic[s_frozenN++] = h;
		}
	}

	void RemoveIcons(const Ref& ped)
	{
		uint64_t holder = *(volatile uint64_t*)(s_base + 0xE769488);
		if (!Readable(holder, 0x10)) { Result("icons: blip list not found"); return; }
		uint8_t* ents = *(uint8_t**)holder;
		uint32_t stride = *(uint32_t*)(holder + 8), count = *(uint32_t*)(holder + 0xC);
		if (!ents || stride < 0x150 || count > 0x2000 || !Readable((uint64_t)ents, (uint64_t)stride * count)) { Result("icons: blip list not readable"); return; }
		Vec3 p = Coords(ped);
		static uint32_t s_handle[4];
		int removed = 0;
		for (uint32_t i = 0; i < count; i++) {
			uint8_t* b = ents + (uint64_t)stride * i;
			uint32_t h = *(uint32_t*)(b + 0x140);
			if (b[0x14A] != 0 || *(uint32_t*)(b + 0x100) == 0 || *(uint32_t*)(b + 0x88) != 0x3EA0A440u || (h >> 8) != i) continue;
			float dx = *(float*)(b + 0xD0) - p.x, dy = *(float*)(b + 0xD4) - p.y;
			if (dx * dx + dy * dy > 2500.0f) continue;
			s_handle[0] = h;
			{ Call c(0xB8555AB50D3C3625ull); c.Arg((uint64_t)&s_handle[0]).Run(); }
			{ Call c(0x84D05DA82C78BBE9ull); c.Arg((uint64_t)h).Arg(0).Run(); }
			removed++;
		}
		Result("%d leftover icons removed", removed);
	}

	void DoAction(int op, const Ref& ped, const Ref& veh)
	{
		switch (op) {
		case A_GarageSave: case A_GarageSpawn: case A_GarageClear: GarageStart(op, ped, veh); break;
		case A_GiveAllWeapons: case A_GiveParachute: case A_SaveLoadout: case A_RestoreLoadout: WeaponStart(op); break;
		case A_ThrowCars: if (!s_on[T_Psycho]) Result("turn on psychokinesis first"); else ThrowCars(); break;
		case A_PushCars: PushStart(ped); break;
		case A_LaunchUp: {
			if (!veh.Valid()) { Result("sit in a vehicle first"); break; }
			Vec3 v = GetVel(veh);
			SetVel(veh, v.x, v.y, v.z + 30.0f);
			Result("vehicle launched");
			break;
		}
		case A_AutoDrive: AutoDrive(ped, veh); break;
		case A_StopAutoDrive: { Call c(0xE9500D321E10C3EDull); c.Arg(ped).Arg(0).Arg(0).Run(); Result("auto-drive stopped"); break; }
		case A_OneShotFx: s_oneShotPending = 60; break;
		case A_RemoveFx: FxStop(s_loopMe.h); FxStop(s_loopCar.h); s_loopMe.kind = s_loopCar.kind = 0; s_val[S_LoopMe] = s_val[S_LoopCar] = 0; Result("FX removed"); break;
		case A_RevealMap: if (s_fogNext < 0) { s_fogNext = 0; Result("revealing map fog..."); } break;
		case A_RemoveIcons: RemoveIcons(ped); break;
		}
	}

	bool AnyActive()
	{
		if (s_tail.load() != s_head.load() || s_gj.st != G_Idle || s_wj.mode != W_Idle || s_camMode || s_flying || s_pushFrames > 0 ||
			s_fogNext >= 0 || s_carryMode || s_frozenN || s_empN || s_nvState || s_oneShotPending || s_loopMe.kind || s_loopCar.kind ||
			s_frozenVeh.Valid() || s_keepVeh.Valid() || s_shotProbe || s_tpcSt || s_tpcReq.load())
			return true;
		for (int i = 0; i < T_Count; i++) if (s_on[i] || s_was[i]) return true;
		return s_val[S_Carry] || s_val[S_SpeedLimit] || s_val[S_LoopMe] || s_val[S_LoopCar] || s_val[S_ImpactFx] ||
			s_val[S_Brake] != s_hb || s_val[S_Steer] != s_hs || s_val[S_Ride] != s_hr;
	}

	void Tick()
	{
		if (!s_base || !Gta6::Ready()) return;
		uint64_t now = NowMs();
		if (s_lastMs && now > s_lastMs) { float dt = (now - s_lastMs) / 1000.0f; s_dt = dt < 0.008f ? 0.008f : dt > 0.05f ? 0.05f : dt; }
		s_lastMs = now;
		s_frame++;
		if (!AnyActive()) return;
		Ref ped = Ped();
		if (!ped.Valid()) { s_tail.store(s_head.load()); return; }
		Ref veh = Veh(ped);
		while (s_tail.load() != s_head.load()) {
			Req r = s_ring[s_tail.load() & 31];
			s_tail.fetch_add(1);
			Log("[lab] lab2 action %d arg %d (veh %d)", r.op, r.arg, (int)veh.Valid());
			DoAction(r.op, ped, veh);
		}
		GarageStep(ped, veh);
		WeaponStep(ped);
		CamStep(ped, veh);
		TpcStep(ped);
		FlyStep(ped, veh);
		PsychoStep(ped, veh);
		PushStep(ped);
		CarryStep(ped, veh);
		FxStep(ped, veh);
		GunStep(ped);
		EmpStep(ped);
		NightVisionStep();
		VehicleStep(ped, veh);
		HandlingSync();
		FogStep();
		TrafficStep(ped);
		for (int i = 0; i < T_Count; i++) s_was[i] = s_on[i];
	}
}

void Init(uint64_t base) { s_base = base; ScriptHook::AddTick(Tick); }
bool TeleportCamStart(float x, float y, float z)
{
	if (!s_on[T_TeleportCam] || !ScriptHook::Installed() || s_tpcSt || s_tpcReq.load()) return false;
	s_tpcX = x; s_tpcY = y; s_tpcZ = z;
	s_tpcReq.store(true);
	return true;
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
const char* GarageSlotText()
{
	if (!s_garageLoaded) GarageLoad();
	int slot = s_val[S_GarageSlot] < 1 ? 1 : s_val[S_GarageSlot] > 10 ? 10 : s_val[S_GarageSlot];
	const GarageSlot& g = s_garage[slot - 1];
	if (!g.model) snprintf(s_garageText, sizeof(s_garageText), "Slot %d: empty", slot);
	else snprintf(s_garageText, sizeof(s_garageText), "Slot %d: model %08llx, %d parts", slot, (unsigned long long)(g.model & 0xFFFFFFFFull), g.n);
	return s_garageText;
}
const char* OneShotName(int i)
{
	static const char* const k[] = { "Cash burst", "Flashbang", "Barrel blast", "Blood mist", "Sparks", "Firework", "Feathers", "Water blast", "Cash debris" };
	return i >= 0 && i < 9 ? k[i] : "?";
}
const char* LoopName(int i)
{
	static const char* const k[] = { "Off", "Fire", "Lightning", "Smoke", "Sparks", "Flare", "Sparkler", "Bonfire", "Steam", "Snow",
		"Fireflies", "Butterflies", "Bees", "Embers", "Fountain", "Leaves" };
	return i >= 0 && i < 16 ? k[i] : "?";
}
const char* ColourName(int i)
{
	static const char* const k[] = { "Natural", "Red", "Green", "Blue", "Purple", "Gold", "Rainbow" };
	return i >= 0 && i < 7 ? k[i] : "?";
}
const char* ImpactName(int i)
{
	static const char* const k[] = { "Off", "Firework", "Flashbang", "RPG blast", "Sparks", "Electric", "Embers", "Blood burst", "Glass",
		"Dust", "Sand", "Water blast" };
	return i >= 0 && i < 12 ? k[i] : "?";
}
const char* CarryName(int i)
{
	static const char* const k[] = { "Off", "Tow behind", "On my roof", "On the forks" };
	return i >= 0 && i < 4 ? k[i] : "?";
}
const char* SpeedLimitName(int i)
{
	static const char* const k[] = { "Off", "30 km/h", "50 km/h", "80 km/h", "120 km/h", "160 km/h" };
	return i >= 0 && i < 6 ? k[i] : "?";
}
const char* AutoDriveName(int i)
{
	static const char* const k[] = { "70 km/h", "125 km/h", "180 km/h" };
	return i >= 0 && i < 3 ? k[i] : "?";
}
const char* BoneName(int i)
{
	static const char* const k[] = { "Head", "Right hand", "Left hand", "Right foot", "Body" };
	return i >= 0 && i < 5 ? k[i] : "?";
}
}
