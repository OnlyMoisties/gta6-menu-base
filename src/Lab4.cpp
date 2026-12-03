#include "Lab4.h"
#include "Lab.h"
#include "Features.h"
#include "Gta6.h"
#include "Log.h"
#include "Menu.h"
#include "NativeInvoker.h"
#include "ScriptHook.h"
#include "ObjectNames.h"
#include <stdlib.h>
#include <kernel.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <atomic>

namespace Lab4 {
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
	char s_typed[64] = "";
	uint64_t s_frame = 0;

	void Result(const char* fmt, ...)
	{
		va_list ap;
		va_start(ap, fmt);
		vsnprintf(s_status, sizeof(s_status), fmt, ap);
		va_end(ap);
		Log("[lab4] %s", s_status);
	}
	bool Readable(uint64_t p, uint64_t n)
	{
		SceKernelVirtualQueryInfo info;
		return p && sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) >= 0 && info.isCommitted &&
			(info.protection & SCE_KERNEL_PROT_CPU_READ) && (uint64_t)info.end >= p + n;
	}
	template <typename T> T Fn(uint64_t staticAddr) { return (T)(s_base + staticAddr); }
	uint8_t* Global(uint64_t staticAddr) { uint64_t p = *(volatile uint64_t*)(s_base + staticAddr); return Readable(p, 0x30) ? (uint8_t*)p : nullptr; }
	bool Same(const Ref& a, const Ref& b) { return a.lo == b.lo && a.hi == b.hi; }

	Ref Ped() { Call c(0x6471F11FF69D8A77ull); return c.Run() ? c.Get<Ref>() : Ref{}; }
	Ref Veh(const Ref& ped) { Call c(0xE5D157829F6B52FEull); c.Arg(ped).Arg(0); return c.Run() ? c.Get<Ref>() : Ref{}; }
	Vec3 Coords(const Ref& e) { Call c(0x6C660BB25792A0F9ull); c.Arg(e).Arg(1); c.Run(); return c.Get<Vec3>(); }
	void SetCoords(const Ref& e, const Vec3& p) { Call c(0xA3DF0FC3F6E71CA9ull); c.Arg(e).Arg(Vec3{ p.x, p.y, p.z, 0 }).Arg(0).Arg(0).Arg(0).Arg(0).Run(); }
	Vec3 Rot(const Ref& e) { Call c(0x3CD34B701F635079ull); c.Arg(e).Arg(2); c.Run(); return c.Get<Vec3>(); }
	void SetRot(const Ref& e, const Vec3& r) { Call c(0x0121BBE16337CEB2ull); c.Arg(e).Arg(Vec3{ r.x, r.y, r.z, 0 }).Arg(2).Arg(true).Run(); }
	void SetVel(const Ref& e, const Vec3& v) { Call c(0x91692E90E3664484ull); c.Arg(e).Arg(Vec3{ v.x, v.y, v.z, 0 }).Run(); }
	void Ground(const Ref& e) { Call c(0x11DF055CA757AF15ull); c.Arg(e).Arg(0).Arg(0).Run(); }
	void Freeze(const Ref& e, bool b) { Call c(0x294E68AB82610485ull); c.Arg(e).Arg(b).Run(); }
	void Collide(const Ref& e, bool b) { Call c(0xF6BAC47309907DF6ull); c.Arg(e).Arg(b).Arg(true).Arg(false).Run(); }
	void Visible(const Ref& e, bool b) { Call c(0x37B27ED0E86B4B03ull); c.Arg(e).Arg(b).Run(); }
	void Invincible(const Ref& e, bool b) { Call c(0x3BD903475A3C78C9ull); c.Arg(e).Arg(b).Run(); }
	void Alpha(const Ref& e, int a) { Call c(0xE2618458F20896D4ull); c.Arg(e).Arg(a).Arg(0).Run(); }
	void ModelRequest(uint64_t m) { Call c(0x9DB903CF05D701C5ull); c.Arg(m).Arg(0).Run(); }
	bool ModelBool(uint64_t h, uint64_t m) { Call c(h); c.Arg(m).Arg(0); return c.Run() && (c.Get<int>() & 1); }
	bool ModelValid(uint64_t m) { return ModelBool(0xF848F103C6D37271ull, m); }
	bool ModelLoaded(uint64_t m) { return ModelBool(0x622A2E49ED7C4747ull, m); }
	void ModelRelease(uint64_t m) { Call c(0xD742B065B5269106ull); c.Arg(m).Arg(0).Run(); }
	alignas(16) Ref s_delRef;
	void DeleteEnt(const Ref& r, bool ped)
	{
		s_delRef = r;
		Call c(ped ? 0x066C9A3A33F10EBFull : 0x78DD3D9C6CE6EBD9ull); c.Arg((uint64_t)&s_delRef).Run();
	}
	Ref RefOfPtr(uint8_t* e) { Ref r{}; if (e) Gta6::FunRef(e, &r.lo, &r.hi); return r; }
	uint64_t ModelOf(uint8_t* e)
	{
		uint8_t* arch = e && Readable((uint64_t)e, 0x28) ? *(uint8_t**)(e + 0x20) : nullptr;
		return arch && Readable((uint64_t)arch, 0x68) ? *(uint64_t*)(arch + 0x60) : 0;
	}

	uint8_t* ResolveAny(uint32_t h)
	{
		if (!h || h == 0xFFFFFFFFu) return nullptr;
		uint8_t* pool = Global(0xE799500 + 8ull * ((h >> 17) & 0x1F));
		if (!pool) return nullptr;
		uint32_t slot = h & 0x1FFFF;
		if (slot >= *(uint32_t*)(pool + 0xC)) return nullptr;
		uint32_t* fl = *(uint32_t**)(pool + 0x20);
		uint32_t mask = *(uint32_t*)(pool + 0x28);
		if (!Readable((uint64_t)(fl + slot), 4)) return nullptr;
		uint32_t f = fl[slot];
		if ((f & mask) != mask || ((f >> 17) & 0x3FF) != (h >> 22)) return nullptr;
		return *(uint8_t**)pool + (uint64_t)slot * *(uint32_t*)(pool + 8);
	}

	void MyFwd(float* fx, float* fy)
	{
		*fx = 0; *fy = 1;
		uint8_t* me = Gta6::FunPed();
		if (!me || !Readable((uint64_t)me + 0x50, 8)) return;
		float x = *(float*)(me + 0x50), y = *(float*)(me + 0x54), l = sqrtf(x * x + y * y);
		if (l > 0.01f) { *fx = x / l; *fy = y / l; }
	}

	typedef int32_t (*ObjMake_t)(void*, void*, int, void*, void*, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t,
		uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
	typedef void (*ScriptId_t)(uint32_t*);
	alignas(32) uint8_t s_objDesc[0xC0];
	alignas(16) uint8_t s_objOut[16];
	struct ObjJob { int st, kind, frames, id; uint64_t model; float pos[3], rot[3]; uint8_t* prev[4]; alignas(16) uint8_t rec[16]; };
	ObjJob s_oj[4] = {};

	bool FastPtr(uint64_t p) { return p >= 0x100000 && p < (1ull << 40) && !(p & 7); }
	uint64_t FastModel(uint8_t* e)
	{
		uint64_t arch = *(uint64_t*)(e + 0x20);
		return FastPtr(arch) ? *(uint64_t*)(arch + 0x60) : 0;
	}
	int ScanObjects(uint64_t model, const float* pos, float r, uint8_t* const* skip, int nSkip, uint8_t** found, int want)
	{
		uint8_t* pool = Global(0xDCEBCB0);
		if (!pool) return 0;
		uint8_t* base = *(uint8_t**)pool;
		uint32_t stride = *(uint32_t*)(pool + 8), n = *(uint32_t*)(pool + 0xC), mask = *(uint32_t*)(pool + 0x28);
		uint32_t* fl = *(uint32_t**)(pool + 0x20);
		if (!FastPtr((uint64_t)base) || !stride || n > 0x40000 || !Readable((uint64_t)fl, 4ull * n) || !Readable((uint64_t)base, stride) || !Readable((uint64_t)base + (uint64_t)stride * (n - 1), stride)) return 0;
		int got = 0;
		float best = r * r;
		for (uint32_t i = 0; i < n; i++) {
			if ((fl[i] & mask) != mask) continue;
			uint8_t* e = base + (uint64_t)i * stride;
			if (FastModel(e) != model) continue;
			bool old = false;
			for (int k = 0; k < nSkip && !old; k++) old = skip[k] == e;
			if (old) continue;
			float x, y, z; Gta6::FunPos(e, &x, &y, &z);
			float d = (x - pos[0]) * (x - pos[0]) + (y - pos[1]) * (y - pos[1]);
			if (d > r * r) continue;
			if (want == 1) { if (d < best) { best = d; found[0] = e; got = 1; } }
			else if (got < want) found[got++] = e;
		}
		return got;
	}
	uint8_t* FindObject(uint64_t model, const float* pos, float r, uint8_t* const* skip, int nSkip)
	{
		uint8_t* e = nullptr;
		return ScanObjects(model, pos, r, skip, nSkip, &e, 1) ? e : nullptr;
	}
	bool ObjQueue(uint64_t model, const float* pos, const float* rot, int kind)
	{
		for (int i = 0; i < 4; i++) {
			if (s_oj[i].st) continue;
			ObjJob& j = s_oj[i];
			memset(&j, 0, sizeof(j));
			j.st = 1; j.kind = kind; j.model = model;
			memcpy(j.pos, pos, 12);
			if (rot) memcpy(j.rot, rot, 12);
			return true;
		}
		Result("object queue full (4 waiting)");
		return false;
	}
	int32_t ObjSend(ObjJob& j)
	{
		uint8_t* pool = Global(0xD7000C0);
		if (!pool || *(uint32_t*)(pool + 0x18) == *(uint32_t*)(pool + 0x1C)) return -2;
		float fx, fy; MyFwd(&fx, &fy);
		uint8_t* D = s_objDesc;
		memset(D, 0, sizeof(s_objDesc));
		memset(s_objOut, 0, sizeof(s_objOut));
		*(float*)(D + 0x10) = fy; *(float*)(D + 0x14) = -fx;
		*(float*)(D + 0x20) = fx; *(float*)(D + 0x24) = fy;
		*(float*)(D + 0x38) = 1.0f;
		*(float*)(D + 0x40) = j.pos[0]; *(float*)(D + 0x44) = j.pos[1]; *(float*)(D + 0x48) = j.pos[2]; *(float*)(D + 0x4C) = j.pos[0];
		D[0x50] = 2;
		*(uint32_t*)(D + 0x54) = 0x3FFFFF; *(uint32_t*)(D + 0x58) = 0xFFFFFFFFu; *(uint32_t*)(D + 0x5C) = 0x3FFFFF;
		*(uint64_t*)(D + 0x60) = j.model;
		*(uint64_t*)(D + 0x68) = 0x1FFFF;
		*(uint32_t*)(D + 0x70) = 5;
		*(float*)(D + 0x78) = 1.0f;
		uint32_t sid = 0;
		Fn<ScriptId_t>(0x161A70)(&sid);
		*(uint32_t*)(D + 0x7C) = sid;
		memset(D + 0x88, 0xFF, 16);
		*(uint32_t*)(D + 0x98) = 0xFFFFFFFFu; *(uint32_t*)(D + 0x9C) = 0xD;
		D[0xA1] = 0x21; D[0xA2] = 0x08;
		*(uint16_t*)(D + 0xB8) = 1;
		memset(j.rec, 0, 16);
		*(int32_t*)(j.rec + 4) = -1;
		return Fn<ObjMake_t>(0x1BD8210)(pool, D, 0, s_objOut, j.rec, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
	}

	struct Sp { Ref r; uint32_t h; uint64_t model; bool ped; bool fl[4]; };
	Sp s_sp[64]; int s_spN = 0, s_sel = -1;
	void SpAdd(uint8_t* e, uint64_t model, bool ped)
	{
		if (s_spN >= 64) { DeleteEnt(s_sp[0].r, s_sp[0].ped); memmove(s_sp, s_sp + 1, sizeof(Sp) * 63); s_spN--; if (s_sel > 0) s_sel--; }
		Sp& s = s_sp[s_spN++];
		s.r = RefOfPtr(e); s.h = Gta6::FunHandle(e); s.model = model; s.ped = ped;
		s.fl[0] = !ped && s_on[T_FreezeSpawned]; s.fl[1] = true; s.fl[2] = true; s.fl[3] = false;
	}
	void SpDrop(int i)
	{
		if (i < 0 || i >= s_spN) return;
		memmove(s_sp + i, s_sp + i + 1, sizeof(Sp) * (s_spN - i - 1));
		s_spN--;
		if (s_sel == i) s_sel = -1; else if (s_sel > i) s_sel--;
	}
	bool SpAlive(int i) { return i >= 0 && i < s_spN && ResolveAny(s_sp[i].h); }

	const uint64_t kUfoModel = 0x0FE0916FD0A26A71ull, kBuzzard = 0x964E35F77D2E6F77ull;
	struct Ufo { int st, frames; Ref heli, ufo; } s_ufo = {};
	void UfoOff(const char* why)
	{
		if (s_ufo.ufo.Valid()) DeleteEnt(s_ufo.ufo, false);
		if (s_ufo.heli.Valid()) { Visible(s_ufo.heli, true); Alpha(s_ufo.heli, 255); }
		if (s_ufo.st) Result("ufo off (%s, state %d)", why, s_ufo.st);
		s_ufo = {};
	}
	void UfoGot(uint8_t* e)
	{
		s_ufo.ufo = RefOfPtr(e);
		Freeze(s_ufo.ufo, false);
		Call c(0x54F86920946442C7ull);
		c.Arg(s_ufo.ufo).Arg(s_ufo.heli).Arg(-1).Arg(Vec3{ 0, -2.7f, -1.3f, 0 }).Arg(Vec3{ 0, 0, 0, 0 }).Arg(0).Arg(0).Arg(0).Arg(0).Arg(2);
		bool ok = c.Run();
		Collide(s_ufo.ufo, false);
		s_ufo.st = 4;
		Result("ufo attached %08x to heli %08x (%d)", Gta6::FunHandle(e), Gta6::FunHandle(Gta6::FunCar()), (int)ok);
	}
	void UfoStep(const Ref& ped, const Ref& veh)
	{
		if (!s_on[T_FlyUfo]) { if (s_ufo.st) UfoOff("switch"); return; }
		s_ufo.frames++;
		if (s_ufo.st == 0) {
			if (!ModelValid(kUfoModel)) { Result("ufo: model not in this game"); s_on[T_FlyUfo] = false; return; }
			Gta6::RequestSpawnHash(kBuzzard);
			s_ufo.st = 1; s_ufo.frames = 0;
			Result("ufo on: spawning the heli");
			return;
		}
		if (s_ufo.st == 1) {
			uint8_t* car = Gta6::FunCar();
			if (car && ModelOf(car) == kBuzzard) {
				s_ufo.heli = veh;
				Visible(veh, false);
				Alpha(veh, 0);
				Vec3 p = Coords(veh);
				float pos[3] = { p.x, p.y, p.z };
				if (!ObjQueue(kUfoModel, pos, nullptr, 1)) { s_on[T_FlyUfo] = false; UfoOff("queue"); return; }
				s_ufo.st = 3; s_ufo.frames = 0;
				Log("[lab4] ufo: in the heli, heli hidden, ufo requested");
			} else if (s_ufo.frames > 900) { s_on[T_FlyUfo] = false; UfoOff("no heli in 30 s"); }
			return;
		}
		if (s_ufo.st == 3 && s_ufo.frames > 900) { s_on[T_FlyUfo] = false; UfoOff("ufo object never came"); return; }
		if (s_ufo.st == 4) {
			if (!veh.Valid() || !Same(veh, s_ufo.heli)) { s_on[T_FlyUfo] = false; UfoOff("left the heli"); return; }

			if (s_on[T_UfoBeam] && !(s_frame % 2)) {
				Vec3 u = Coords(veh);
				uint8_t* me = Gta6::FunPed();
				uint8_t* list[16];
				int n = Gta6::FunNearby(3, u.x, u.y, u.z - 20.0f, 30.0f, list, 16);
				for (int i = 0; i < n; i++) {
					if (list[i] == me) continue;
					Ref r = RefOfPtr(list[i]);
					Vec3 q = Coords(r);
					float dx = u.x - q.x, dy = u.y - q.y, dz = u.z - 2.5f - q.z;
					if (dx * dx + dy * dy > 196.0f || dz < -1.0f) continue;
					if (dz < 1.5f) { DeleteEnt(r, true); Log("[lab4] ufo beam: abducted %llx", (unsigned long long)r.lo); continue; }
					SetVel(r, Vec3{ dx * 0.6f, dy * 0.6f, fminf(8.0f, 2.0f + dz * 0.4f), 0 });
				}
			}
		}
	}

	uint32_t ModelIndex(uint64_t model)
	{
		uint32_t nb = *(volatile uint32_t*)(s_base + 0xE561804);
		if (!nb) return 0;
		uint8_t* b = (uint8_t*)(s_base + 0xE561808 + 88ull * (model % nb));
		uint64_t* keys = *(uint64_t**)(b + 8);
		uint32_t* vals = *(uint32_t**)(b + 0x18);
		uint32_t nk = *(uint32_t*)(b + 4), nx = *(uint32_t*)(b + 0x24);
		uint32_t* ex = *(uint32_t**)(b + 0x28);
		if (!keys || !vals || nk > 0x100000 || !Readable((uint64_t)keys, 8ull * nk)) return 0;
		for (uint32_t i = 0; i < nk; i++) {
			if (keys[i] != model) continue;
			uint32_t v = vals[i];
			if (ex && nx < 0x10000 && Readable((uint64_t)ex, 4ull * nx))
				for (uint32_t k = 0; k < nx; k++) if (((v ^ ex[k]) & 0x3FFFFF) == 0) return 0;
			v &= 0x3FFFFF;
			return v == 0x3FFFFF ? 0 : v;
		}
		return 0;
	}
	struct R16 { uint64_t a, b; };
	typedef R16 (*LookMake_t)(uint64_t, int);
	typedef void (*LookStream_t)(void*, int, void*, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t,
		uint64_t, uint64_t, uint64_t, uint64_t);
	typedef void (*LookFree_t)(void*);
	alignas(16) uint8_t s_lookOut[4][64];
	uint32_t s_lookNext = 0;
	alignas(32) uint8_t s_pedDesc[0x400];
	typedef uint8_t* (*PedMake_t)(void*);
	typedef void (*PedAdd_t)(uint8_t*, int, int);
	typedef void (*PedFree_t)(void*, void*);

	struct PedJob { int st, frames, kind; uint64_t model; float pos[3]; alignas(16) uint8_t look[16]; } s_pj = {};
	std::atomic<uint64_t> s_spawnModel{0};
	std::atomic<uint64_t> s_spawnObjModel{0};

	void PedFail(const char* why) { Result("%s", why); if (s_pj.kind == 2) { Log("[lab4] spawn ped: factory failed, old clone spawn"); Gta6::SpawnPedNpc(s_pj.model); } }
	uint8_t* s_rain[24]; uint32_t s_rainH[24]; int s_rainN = 0;
	void PedQueue(uint64_t model, const float* pos, int kind)
	{
		if (s_pj.st) { Result("ped spawner busy"); return; }
		if (!ModelValid(model)) { Result("ped %016llx: not a model in this game", (unsigned long long)model); return; }
		s_pj = {}; s_pj.st = 1; s_pj.model = model; s_pj.kind = kind; memcpy(s_pj.pos, pos, 12);
		ModelRequest(model);
	}
	void PedStep()
	{
		if (!s_pj.st) return;
		s_pj.frames++;
		if (s_pj.st == 1) {
			if (ModelLoaded(s_pj.model)) {
				if (!LookBegin(s_pj.model, s_pj.look)) { PedFail("ped: look request refused"); ModelRelease(s_pj.model); s_pj.st = 0; return; }
				s_pj.st = 2; s_pj.frames = 0;
			} else if (s_pj.frames % 30 == 0) ModelRequest(s_pj.model);
			if (s_pj.frames > 300) { PedFail("ped: model never loaded"); s_pj.st = 0; }
			return;
		}
		if (s_pj.st == 2) {
			if (!LookPoll(s_pj.look)) { if (s_pj.frames > 300) { PedFail("ped: look never loaded"); LookRelease(s_pj.look); ModelRelease(s_pj.model); s_pj.st = 0; } return; }
			uint8_t* p = FactoryPed(s_pj.model, s_pj.pos, s_pj.look);
			LookRelease(s_pj.look);
			ModelRelease(s_pj.model);
			s_pj.st = 0;
			if (!p) { PedFail("ped: factory refused"); return; }
			if (s_pj.kind == 1) {
				if (s_rainN >= 24) { DeleteEnt(RefOfPtr(ResolveAny(s_rainH[0])), true); memmove(s_rainH, s_rainH + 1, 4 * 23); s_rainN--; }
				s_rainH[s_rainN++] = Gta6::FunHandle(p);
				Log("[lab4] rain: animal %016llx made", (unsigned long long)s_pj.model);
			} else {
				SpAdd(p, s_pj.model, true);
				const char* nm = Features::ModelName(s_pj.model);
				Result("ped made: %s", nm ? nm : "?");
			}
		}
	}

	uint64_t s_animals[256]; int s_animalN = -1;
	void RainStep(const Ref& ped)
	{
		if (!s_on[T_RainAnimals]) {
			if (s_was[T_RainAnimals]) { for (int i = 0; i < s_rainN; i++) { uint8_t* e = ResolveAny(s_rainH[i]); if (e) DeleteEnt(RefOfPtr(e), true); } s_rainN = 0; }
			return;
		}
		if (s_animalN < 0) {
			int n = Gta6::PedModelCount();
			if (n < 0) { if (!(s_frame % 300)) Gta6::RequestPedModelList(); return; }
			s_animalN = 0;
			for (int i = 0; i < n && s_animalN < 256; i++) { uint64_t h = Gta6::PedModelHash(i); if (Features::IsAnimalModel(h)) s_animals[s_animalN++] = h; }
			Log("[lab4] rain: %d animal models", s_animalN);
		}
		if (!s_animalN || (s_frame % 45) || s_pj.st) return;
		int alive = 0;
		for (int i = 0; i < s_rainN; i++) if (ResolveAny(s_rainH[i])) s_rainH[alive++] = s_rainH[i];
		s_rainN = alive;
		if (s_rainN >= s_val[S_RainMax]) return;
		uint32_t r = (uint32_t)(s_frame * 2654435761u);
		Vec3 p = Coords(ped);
		float pos[3] = { p.x + (float)((int)(r & 31) - 15), p.y + (float)((int)((r >> 5) & 31) - 15), p.z + 25.0f };
		PedQueue(s_animals[(r >> 12) % (uint32_t)s_animalN], pos, 1);
	}

	void ObjStep()
	{
		for (int i = 0; i < 4; i++) {
			ObjJob& j = s_oj[i];
			if (!j.st) continue;
			j.frames++;
			if (j.st == 1) {
				if (!ModelValid(j.model)) { Result("object %016llx: not a model in this game", (unsigned long long)j.model); j.st = 0; continue; }
				ModelRequest(j.model);
				j.st = 3; j.frames = 0;
				continue;
			}
			if (j.st == 3) {
				if (!ModelLoaded(j.model)) {
					if (j.frames % 30 == 0) ModelRequest(j.model);
					if (j.frames > 181) { Result("object model %016llx never loaded", (unsigned long long)j.model); j.st = 0; }
					continue;
				}
				int n = ScanObjects(j.model, j.pos, 3.0f, nullptr, 0, j.prev, 4);
				int32_t id = ObjSend(j);
				if (id < 0) {
					if (id == -1 || j.frames > 300) { Result("object request failed %d", id); ModelRelease(j.model); j.st = 0; }
					continue;
				}
				j.id = id; j.st = 2; j.frames = 0;
				Log("[lab4] object sent %016llx id %d (%d of that model already there)", (unsigned long long)j.model, id, n);
				continue;
			}
			if (j.st == 2) {
				uint8_t* e = j.rec[8] || *(uint32_t*)j.rec ? ResolveAny(*(uint32_t*)j.rec) : nullptr;
				if (!e && j.frames % 10 == 0) e = FindObject(j.model, j.pos, 3.0f, j.prev, 4);
				if (!e) {
					if (j.frames == 30 || j.frames % 150 == 0) Log("[lab4] object %016llx: %s (rec %08x built %d)", (unsigned long long)j.model,
						j.frames < 601 ? "waiting" : "never appeared", *(uint32_t*)j.rec, j.rec[8]);
					if (j.frames >= 601) { ModelRelease(j.model); j.st = 0; Result("object never appeared"); }
					continue;
				}
				ModelRelease(j.model);
				j.st = 0;
				Log("[lab4] object got %016llx ent %p after %d frames", (unsigned long long)j.model, e, j.frames);
				if (j.kind == 1) { UfoGot(e); continue; }
				Ref r = RefOfPtr(e);
				if (j.rot[0] != 0 || j.rot[1] != 0 || j.rot[2] != 0) SetRot(r, Vec3{ j.rot[0], j.rot[1], j.rot[2], 0 });
				else Ground(r);
				if (s_on[T_FreezeSpawned]) Freeze(r, true);
				SpAdd(e, j.model, false);
				Result("object made (%d in the list)", s_spN);
			}
		}
	}

	const float kStepM[6] = { 0.01f, 0.1f, 0.5f, 1.0f, 10.0f, 100.0f }, kStepD[6] = { 1, 5, 15, 45, 90, 90 };
	void InFrontOfMe(float d, float* pos)
	{
		Vec3 p = Coords(Ped());
		float fx, fy; MyFwd(&fx, &fy);
		pos[0] = p.x + fx * d; pos[1] = p.y + fy * d; pos[2] = p.z;
	}
	void SelectAlpha(int i, int a) { if (SpAlive(i)) Alpha(s_sp[i].r, a); }
	void DoOp(int op, int arg, const Ref& ped)
	{
		int st = s_val[S_Step] < 0 ? 0 : s_val[S_Step] > 5 ? 5 : s_val[S_Step];
		switch (op) {
		case O_SpawnObj: {
			if (arg < 0 || arg >= kObjCount) return;
			char nm[64]; ObjName(arg, nm, sizeof(nm));
			float pos[3]; InFrontOfMe(4.0f, pos);
			if (ObjQueue(Gta6::ModelHash(nm), pos, nullptr, 0)) Result("object %s requested", nm);
			return;
		}
		case O_SpawnObjHash: {
			if (!s_typed[0]) return;
			float pos[3]; InFrontOfMe(4.0f, pos);
			if (ObjQueue(Gta6::ModelHash(s_typed), pos, nullptr, 0)) Result("object %s requested", s_typed);
			return;
		}
		case O_SpawnObjModel: {
			uint64_t m = s_spawnObjModel.exchange(0);
			if (!m) return;
			float pos[3]; InFrontOfMe(1.5f, pos);
			if (ObjQueue(m, pos, nullptr, 0)) Result("object %016llx requested", (unsigned long long)m);
			return;
		}
		case O_SpawnPedModel: {
			uint64_t m = s_spawnModel.exchange(0);
			if (!m) return;
			if (s_pj.st) { Gta6::SpawnPedNpc(m); Result("ped spawner busy: old spawn"); return; }
			float pos[3]; InFrontOfMe(3.0f, pos);
			PedQueue(m, pos, 2);
			if (!s_pj.st) Gta6::SpawnPedNpc(m);
			return;
		}
		case O_SpawnPed: case O_SpawnPedHash: {
			uint64_t m = op == O_SpawnPed ? Gta6::PedModelHash(arg) : Gta6::ModelHash(s_typed);
			float pos[3]; InFrontOfMe(3.0f, pos);
			PedQueue(m, pos, 0);
			return;
		}
		case O_DeleteAll: {
			int n = 0;
			for (int i = 0; i < s_spN; i++) if (SpAlive(i)) { DeleteEnt(s_sp[i].r, s_sp[i].ped); n++; }
			s_spN = 0; s_sel = -1;
			Result("spooner: %d deleted", n);
			return;
		}
		case O_DeleteLastObj: {
			for (int i = s_spN - 1; i >= 0; i--) if (!s_sp[i].ped) { if (SpAlive(i)) DeleteEnt(s_sp[i].r, false); SpDrop(i); Result("last object deleted"); return; }
			Result("no objects in the list");
			return;
		}
		case O_Select:
			if (s_sel != arg) SelectAlpha(s_sel, 255);
			s_sel = arg;
			if (!SpAlive(s_sel)) { Result("that entity is gone"); SpDrop(s_sel); return; }
			SelectAlpha(s_sel, 90);
			return;
		default: break;
		}
		if (!SpAlive(s_sel)) { Result("select an entity first"); s_sel = -1; return; }
		Sp& s = s_sp[s_sel];
		Vec3 p = Coords(s.r);
		switch (op) {
		case O_Move: {
			float d = (arg & 1) ? -kStepM[st] : kStepM[st];
			if (arg / 2 == 0) p.x += d; else if (arg / 2 == 1) p.y += d; else p.z += d;
			SetCoords(s.r, p);
			break;
		}
		case O_Rotate: {
			Vec3 r = Rot(s.r);
			float d = (arg & 1) ? -kStepD[st] : kStepD[st];
			if (arg / 2 == 0) r.x += d; else if (arg / 2 == 1) r.y += d; else r.z += d;
			SetRot(s.r, r);
			Result("rotation %d %d %d", (int)r.x, (int)r.y, (int)r.z);
			break;
		}
		case O_ToMe: { Vec3 m = Coords(ped); SetCoords(s.r, m); break; }
		case O_InFront: { float q[3]; InFrontOfMe(3.0f, q); SetCoords(s.r, Vec3{ q[0], q[1], q[2], 0 }); if (!s.ped) Ground(s.r); break; }
		case O_Ground: Ground(s.r); break;
		case O_TeleportTo: Lab::TeleportSafe(p.x, p.y, p.z + 1.0f); break;
		case O_Duplicate: {
			float q[3] = { p.x + 1.0f, p.y, p.z };
			if (s.ped) PedQueue(s.model, q, 0);
			else { Vec3 r = Rot(s.r); float rr[3] = { r.x, r.y, r.z }; ObjQueue(s.model, q, rr, 0); }
			break;
		}
		case O_Delete: DeleteEnt(s.r, s.ped); SpDrop(s_sel); Result("deleted"); return;
		case O_Freeze: s.fl[0] = !s.fl[0]; Freeze(s.r, s.fl[0]); break;
		case O_Collision: s.fl[1] = !s.fl[1]; Collide(s.r, s.fl[1]); break;
		case O_Visible: s.fl[2] = !s.fl[2]; Visible(s.r, s.fl[2]); break;
		case O_Invincible: s.fl[3] = !s.fl[3]; Invincible(s.r, s.fl[3]); break;
		default: break;
		}
		Log("[lab4] spooner op %d arg %d on %llx at %d %d %d", op, arg, (unsigned long long)s.r.lo, (int)p.x, (int)p.y, (int)p.z);
	}

	bool AnyActive()
	{
		if (s_tail.load() != s_head.load() || s_pj.st || s_ufo.st) return true;
		for (int i = 0; i < 4; i++) if (s_oj[i].st) return true;
		for (int i = 0; i < T_Count; i++) if (s_on[i] || s_was[i]) return true;
		return false;
	}
	void Tick()
	{
		if (!s_base || !Gta6::Ready()) return;
		s_frame++;
		if (!AnyActive()) return;
		Ref ped = Ped();
		if (!ped.Valid()) { s_tail.store(s_head.load()); return; }
		Ref veh = Veh(ped);
		while (s_tail.load() != s_head.load()) {
			Req r = s_ring[s_tail.load() & 31];
			s_tail.fetch_add(1);
			DoOp(r.op, r.arg, ped);
		}
		ObjStep();
		PedStep();
		UfoStep(ped, veh);
		RainStep(ped);
		for (int i = 0; i < T_Count; i++) s_was[i] = s_on[i];
	}
}

bool LookBegin(uint64_t model, uint8_t* req)
{
	memset(req, 0, 16);
	R16 r = Fn<LookMake_t>(0x2AC0430)(model, 0);
	if ((uint32_t)r.a == 0) return false;
	*(uint64_t*)req = r.a;
	*(uint32_t*)(req + 8) = (uint32_t)r.b;
	uint32_t slot = s_lookNext++ & 3;
	memset(s_lookOut[slot], 0, 64);
	req[12] = (uint8_t)(slot + 1);
	Fn<LookStream_t>(0x1907E80)(req, 0, s_lookOut[slot], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
	Log("[lab4] look request %016llx/%08x for %016llx", (unsigned long long)r.a, (uint32_t)r.b, (unsigned long long)model);
	return true;
}
int LookPoll(const uint8_t* req)
{
	if (!*(const uint64_t*)req) return 0;
	Call c(0xFCB8DFE9665755DBull); c.Arg(*(const uint64_t*)req).Arg((uint64_t)*(const uint32_t*)(req + 8));
	return c.Run() && (c.Get<int>() & 1) ? 1 : 0;
}
void LookRelease(uint8_t* req)
{
	if (!*(uint64_t*)req) return;
	Fn<LookFree_t>(0x2AEE7D0)(req);
	memset(req, 0, 16);
}

uint8_t* FactoryPed(uint64_t model, const float* pos, const uint8_t* req)
{
	uint32_t idx = ModelIndex(model);
	uint8_t* me = *(uint8_t* volatile*)(s_base + 0xDCDBCB0);
	if (!idx || !me || !Readable((uint64_t)me + 0x40, 0x30)) { Log("[lab4] ped factory: model index %u, me %p", idx, me); return nullptr; }
	uint8_t* D = s_pedDesc;
	memset(D, 0, sizeof(s_pedDesc));
	*(uint16_t*)(D + 0x00) = 1; *(uint32_t*)(D + 0x04) = 7; *(uint16_t*)(D + 0x08) = 6;
	*(uint32_t*)(D + 0x0C) = idx;
	memcpy(D + 0x10, me + 0x40, 0x30);
	memcpy(D + 0x40, pos, 12);
	memcpy(D + 0x54, req, 8);
	memcpy(D + 0x5C, req + 8, 4);
	D[0x64] = 1; D[0x69] = 1;
	*(uint32_t*)(D + 0x78) = 0xFFFFFFFFu; *(uint32_t*)(D + 0x7C) = 0xD;
	*(uint32_t*)(D + 0xA4) = 0x10;
	*(uint32_t*)(D + 0x10C) = 0x1FFFF;
	*(uint32_t*)(D + 0x128) = 0x1FFFF; *(uint32_t*)(D + 0x12C) = 0xFFFFFFFFu;
	*(uint32_t*)(D + 0x15C) = 0x1FFFF; *(uint32_t*)(D + 0x164) = 0x1FFFF; *(uint32_t*)(D + 0x168) = 0xFFFFFFFFu;
	uint8_t* p = Fn<PedMake_t>(0x53A8970)(D);
	if (p) Fn<PedAdd_t>(0x1FCD9A0)(p, 0, 0);
	void* holder = *(void**)(D + 0x130);
	if (holder) Fn<PedFree_t>(0x1832910)(holder, D + 0x130);
	uint64_t o = *(uint64_t*)(D + 0x110);
	if (o >= 0x100001 && !(o >> 39) && Readable(o, 8)) { uint64_t vt = *(uint64_t*)o; if (Readable(vt + 0x10, 8)) ((void (*)(void*))(*(uint64_t*)(vt + 0x10)))((void*)o); }
	Log("[lab4] ped factory: model %016llx index %u -> %p", (unsigned long long)model, idx, p);
	return p;
}

void Init(uint64_t base)
{
	s_base = base;
	s_val[S_Step] = 3;
	s_val[S_RainMax] = 12;
	s_on[T_FactoryModel] = true;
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
void SpawnPedModel(uint64_t m) { s_spawnModel.store(m); Request(O_SpawnPedModel); }
void SpawnObjModel(uint64_t m) { s_spawnObjModel.store(m); Request(O_SpawnObjModel); }
void SetTyped(const char* n) { snprintf(s_typed, sizeof(s_typed), "%s", n ? n : ""); }
const char* Status() { return s_status; }
int ObjCatCount() { return (int)(sizeof(kObjCats) / sizeof(kObjCats[0])); }
const char* ObjCatName(int c) { return c >= 0 && c < ObjCatCount() ? kObjCats[c].name : "?"; }
int ObjCatStart(int c) { return c >= 0 && c < ObjCatCount() ? kObjCats[c].start : 0; }
int ObjCatSize(int c) { return c >= 0 && c < ObjCatCount() ? kObjCats[c].count : 0; }
const char* ObjName(int i, char* buf, int len)
{

	static const char* s_mark[(kObjCount + 255) / 256 + 1];
	static bool s_built = false, s_tried = false;
	if (!s_built && !s_tried) {
		s_tried = true;
		SceKernelStat st;
		const char* path = "/data/GTA6Menu/objects.dat";
		int fd = sceKernelStat(path, &st) >= 0 && st.st_size > 0 ? sceKernelOpen(path, SCE_KERNEL_O_RDONLY, 0) : -1;
		char* blob = fd >= 0 ? (char*)malloc((size_t)st.st_size + 1) : nullptr;
		int64_t got = blob ? sceKernelRead(fd, blob, (size_t)st.st_size) : -1;
		if (fd >= 0) sceKernelClose(fd);
		if (got > 0) {
			blob[got] = 0;
			const char* p = blob; const char* end = blob + got;
			int k = 0;
			for (; k < kObjCount && p < end; k++) { if (!(k & 255)) s_mark[k >> 8] = p; p += strlen(p) + 1; }
			s_built = k == kObjCount;
			Log("[lab4] objects.dat: %d names%s", k, s_built ? "" : " (short: list not used)");
		} else {
			free(blob);
			Log("[lab4] objects.dat missing or unreadable");
		}
	}
	if (!s_built || i < 0 || i >= kObjCount) { snprintf(buf, len, "?"); return buf; }
	const char* p = s_mark[i >> 8];
	for (int k = i & ~255; k < i; k++) p += strlen(p) + 1;
	if (*p == '!') snprintf(buf, len, "%s", p + 1); else snprintf(buf, len, "prop_am_%s", p);
	return buf;
}
int SpCount() { return s_spN; }
bool SpEntity(int i, uint64_t* lo, uint64_t* hi, bool* ped)
{
	if (!SpAlive(i)) return false;
	*lo = s_sp[i].r.lo; *hi = s_sp[i].r.hi; *ped = s_sp[i].ped;
	return true;
}
int SpSelected() { return s_sel; }
bool SpFlag(int i, int w) { return i >= 0 && i < s_spN && w >= 0 && w < 4 ? s_sp[i].fl[w] : false; }
const char* SpLine(int i, char* buf, int len)
{
	if (i < 0 || i >= s_spN) { snprintf(buf, len, "?"); return buf; }
	const char* nm = s_sp[i].ped ? Features::ModelName(s_sp[i].model) : nullptr;
	if (nm) snprintf(buf, len, "%s%d. %s", i == s_sel ? "> " : "", i + 1, nm);
	else snprintf(buf, len, "%s%d. %s %016llx", i == s_sel ? "> " : "", i + 1, s_sp[i].ped ? "ped" : "object", (unsigned long long)s_sp[i].model);
	return buf;
}
const char* StepName(int s)
{
	static const char* const k[6] = { "0.01 m | 1 deg", "0.1 m | 5 deg", "0.5 m | 15 deg", "1 m | 45 deg", "10 m | 90 deg", "100 m | 90 deg" };
	return s >= 0 && s < 6 ? k[s] : "?";
}
}
