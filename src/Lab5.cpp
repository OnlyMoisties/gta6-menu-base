#include "Lab5.h"
#include "Lab3.h"
#include "Lab4.h"
#include "Features.h"
#include "Gta6.h"
#include "Log.h"
#include "NativeInvoker.h"
#include "ScriptHook.h"
#include <kernel.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <atomic>

namespace Lab5 {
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
		Log("[lab5] %s", s_status);
	}
	bool Readable(uint64_t p, uint64_t n)
	{
		SceKernelVirtualQueryInfo info;
		return p && !(p & 7) && sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) >= 0 && info.isCommitted &&
			(info.protection & SCE_KERNEL_PROT_CPU_READ) && (uint64_t)info.end >= p + n;
	}
	template <typename T> T Fn(uint64_t staticAddr) { return (T)(s_base + staticAddr); }

	Ref Ped() { Call c(0x6471F11FF69D8A77ull); return c.Run() ? c.Get<Ref>() : Ref{}; }
	Vec3 Coords(const Ref& e) { Call c(0x6C660BB25792A0F9ull); c.Arg(e).Arg(1); c.Run(); return c.Get<Vec3>(); }
	void SetCoords(const Ref& e, const Vec3& p) { Call c(0xA3DF0FC3F6E71CA9ull); c.Arg(e).Arg(Vec3{ p.x, p.y, p.z, 0 }).Arg(0).Arg(0).Arg(0).Arg(0).Run(); }
	void Invincible(const Ref& e, bool b) { Call c(0x3BD903475A3C78C9ull); c.Arg(e).Arg(b).Run(); }
	bool HasWeapon(const Ref& p, uint32_t w) { Call c(0x770BD74372134FD0ull); c.Arg(p).Arg((uint64_t)w).Arg(0).Arg(0); return c.Run() && (c.Get<int>() & 1); }
	int LifeState(const Ref& p) { Call c(0x7B4746AD264EF619ull); c.Arg(p); return c.Run() ? c.Get<int>() : -1; }
	void SetHealth(const Ref& p, int h) { Call c(0x742054EA53D89812ull); c.Arg(p).Arg(h).Arg(0).Arg(0).Arg(0).Arg(0).Run(); }
	alignas(16) Ref s_delRef;
	void DeletePed(const Ref& r) { s_delRef = r; Call c(0x066C9A3A33F10EBFull); c.Arg((uint64_t)&s_delRef).Run(); }
	Ref RefOfPtr(uint8_t* e) { Ref r{}; if (e) Gta6::FunRef(e, &r.lo, &r.hi); return r; }
	bool Same(const Ref& a, const Ref& b) { return a.lo == b.lo && a.hi == b.hi; }

	alignas(16) const uint64_t kTypeMove[4] = { 0, 0, 0x86BA714288F9BB91ull, 0 };
	alignas(16) const uint64_t kTypeLoc[4] = { 0, 0, 0xC71D41D80AB4970Cull, 0 };
	alignas(16) uint8_t s_op[48], s_loc[40], s_list[48];
	const uint32_t kReason = 0x05A6C39D;

	const uint8_t kHolsterMask[14] = { 0xFF, 0x9F, 0x18, 0, 0, 0, 0, 0xD0, 0, 0, 0, 0, 0, 0 };

	uint8_t* Inventory(uint32_t* invId)
	{
		uint8_t* me = *(uint8_t* volatile*)(s_base + 0xDCDBCB0);
		if (!me || !Readable((uint64_t)me + 0x98, 8)) return nullptr;
		uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(0x1ADFF60)(*(uint32_t*)(me + 0x9C));
		uint8_t* inv = comp && Readable((uint64_t)comp + 0x18, 8) ? *(uint8_t**)(comp + 0x18) : nullptr;
		if (!inv || !Readable((uint64_t)inv, 0x3C0)) return nullptr;
		*invId = *(uint32_t*)(inv + 8);
		return inv;
	}
	uint32_t ItemHash(uint8_t* it)
	{
		uint64_t d = *(uint64_t*)(it + 0x38);
		return Readable(d, 0x10) ? *(uint32_t*)(d + 8) : 0;
	}
	uint64_t LocHolster() { return s_base + 0xA3682F0; }
	uint64_t LocStorage() { return s_base + 0xA3685F0; }
	uint8_t* StoredItem(uint8_t* inv, uint32_t invId, uint32_t hash)
	{
		void* lock = (void*)(s_base + 0xE6B6F10);
		Fn<void (*)(void*)>(0x1050)(lock);
		uint32_t h = hash;
		uint8_t* it = Fn<uint8_t* (*)(void*, uint32_t*, int)>(0x342E010)(inv + 0x190, &h, -1);
		bool ok = it && Readable((uint64_t)it, 0x68) && *(uint64_t*)(it + 0x48) == LocStorage() &&
			*(uint32_t*)(it + 0x58) != invId && *(uint32_t*)(it + 0x5C) == invId;
		Fn<void (*)(void*)>(0x1000)(lock);
		return ok ? it : nullptr;
	}

	uint32_t HolsterMask(uint8_t* inv, uint32_t invId, int wantSlot, uint8_t** inSlot)
	{
		uint32_t n = *(uint32_t*)(inv + 0x3B4); if (n > 1024) n = 1024;
		uint64_t* arr = *(uint64_t**)(inv + 0x3B8);
		if (inSlot) *inSlot = nullptr;
		if (!n || !Readable((uint64_t)arr, 8ull * n)) return 0;
		uint32_t m = 0;
		for (uint32_t i = 0; i < n; i++) {
			uint8_t* it = (uint8_t*)arr[i];
			if (!Readable((uint64_t)it, 0x68)) continue;
			uint32_t s = *(uint32_t*)(it + 0x50);
			if (s > 17 || *(uint64_t*)(it + 0x48) != LocHolster() || *(uint32_t*)(it + 0x58) != invId) continue;
			m |= 1u << s;
			if ((int)s == wantSlot && inSlot) *inSlot = it;
		}
		return m;
	}
	uint8_t* CarriedItem(uint8_t* inv, uint32_t invId, uint32_t hash)
	{
		uint32_t n = *(uint32_t*)(inv + 0x3B4); if (n > 1024) n = 1024;
		uint64_t* arr = *(uint64_t**)(inv + 0x3B8);
		if (!n || !Readable((uint64_t)arr, 8ull * n)) return nullptr;
		for (uint32_t i = 0; i < n; i++) {
			uint8_t* it = (uint8_t*)arr[i];
			if (Readable((uint64_t)it, 0x68) && *(uint64_t*)(it + 0x48) == LocHolster() && *(uint32_t*)(it + 0x58) == invId && ItemHash(it) == hash) return it;
		}
		return nullptr;
	}

	uint32_t s_recentMask = 0; uint64_t s_recentFrame = 0;
	int PickSlot(uint8_t* inv, uint32_t invId, int r)
	{
		if (r >= 104) return -1;
		if ((r >= 55 && r <= 58) || (r >= 64 && r <= 103)) return 0;
		int base = (kHolsterMask[r >> 3] >> (r & 7)) & 1 ? 2 : 9;
		uint32_t m = HolsterMask(inv, invId, -1, nullptr);
		if (s_frame - s_recentFrame < 300) m |= s_recentMask;
		if (!(m & (1u << base))) return base;
		if (!(m & (1u << (base + 1)))) return base + 1;
		return -2;
	}

	bool SetLocation(uint8_t* it, uint32_t invId, uint32_t container, int slot, uint32_t* why)
	{
		memset(s_op, 0, sizeof(s_op)); memset(s_loc, 0, sizeof(s_loc)); memset(s_list, 0, sizeof(s_list));
		uint64_t k0 = *(uint64_t*)(it + 0x20), k1 = *(uint64_t*)(it + 0x28);
		*(const uint64_t**)(s_op + 0) = kTypeMove;
		*(uint32_t*)(s_op + 0x08) = kReason;
		*(uint32_t*)(s_op + 0x14) = (uint32_t)(k0 >> 32); *(uint32_t*)(s_op + 0x18) = (uint32_t)k0;
		*(uint32_t*)(s_op + 0x1C) = (uint32_t)(k1 >> 32); *(uint32_t*)(s_op + 0x20) = (uint32_t)k1;
		*(uint8_t**)(s_op + 0x28) = s_loc;
		*(const uint64_t**)(s_loc + 0) = kTypeLoc;
		*(int32_t*)(s_loc + 0x08) = slot;
		*(uint32_t*)(s_loc + 0x0C) = *(uint32_t*)(it + 0x54);
		*(uint32_t*)(s_loc + 0x10) = container;
		*(uint32_t*)(s_loc + 0x14) = *(uint32_t*)(it + 0x5C);
		*(float*)(s_loc + 0x1C) = ((float)it[0x64] + 0.5f) / 255.0f;
		uint8_t f = it[0x65];
		s_loc[0x24] = f & 1; s_loc[0x25] = (f >> 1) & 1; s_loc[0x26] = (f >> 2) & 1;
		*(uint64_t*)(s_list + 0x08) = 0x100000001ull;
		*(uint32_t*)(s_list + 0x10) = 8;
		*(uint8_t**)(s_list + 0x28) = s_op;
		*why = 0;
		Call chk(0xDB7F6CAE1493F80Eull); chk.Arg((uint64_t)invId).Arg((uint64_t)s_list).Arg(0);
		if (!chk.Run()) { *why = 1; return false; }
		uint32_t v = chk.Get<uint32_t>();
		if (v) { *why = v; return false; }
		Call b(0x63DA4F4BDF9233AAull); b.Arg((uint64_t)invId).Arg((uint64_t)kReason).Arg(-1);
		int slotT = b.Run() ? b.Get<int>() : -1;
		if (slotT < 0 || slotT > 14) { *why = 2; return false; }
		Call a(0x3478D513180FEE2Full); a.Arg((uint64_t)slotT).Arg((uint64_t)s_op).Arg(0);
		if (!a.Run() || a.Get<int64_t>() < 0) { Call ab(0x9BD7612F1564857Bull); ab.Arg((uint64_t)slotT).Arg(0).Arg(0).Run(); *why = 3; return false; }
		Call cm(0x0F6ED769F4BE5742ull); cm.Arg((uint64_t)slotT).Arg(0).Arg(0);
		uint32_t id = cm.Run() ? cm.Get<uint32_t>() : 0;
		if (!id || id == *(volatile uint32_t*)(s_base + 0xD796260)) { *why = 4; return false; }
		return true;
	}

	uint32_t s_moved[111]; int s_movedN = 0;
	void GiveAllFromStorage(const Ref& ped)
	{
		uint32_t invId = 0;
		uint8_t* inv = Inventory(&invId);
		if (!inv) { Result("storage: no inventory"); return; }
		int moved = 0, onYou = 0, left = 0, refused = 0, none = 0;
		for (int r = 0; r < Lab3::WeapRowCount(); r++) {
			uint32_t w = Lab3::WeapRowHash(r);
			if (!w || w == 0x63701876u) continue;
			if (HasWeapon(ped, w)) { onYou++; continue; }
			uint8_t* it = StoredItem(inv, invId, w);
			if (!it) { none++; continue; }
			if (r >= 64 && r <= 103) { left++; continue; }
			int slot = PickSlot(inv, invId, r);
			if (slot < 0) { refused++; Log("[lab5] weap move %08x: %s", w, slot == -2 ? "no free holster" : "kind not moved"); continue; }
			uint32_t why = 0;
			if (!SetLocation(it, invId, invId, slot, &why)) { refused++; Log("[lab5] weap set loc %08x -> %08x slot %d refused (%x)", w, invId, slot, why); continue; }
			if (slot > 0) { if (s_frame - s_recentFrame >= 300) s_recentMask = 0; s_recentMask |= 1u << slot; s_recentFrame = s_frame; }
			bool dup = false;
			for (int k = 0; k < s_movedN && !dup; k++) dup = s_moved[k] == w;
			if (!dup && s_movedN < 111) s_moved[s_movedN++] = w;
			moved++;
			Log("[lab5] weap %08x taken from storage to slot %d", w, slot);
		}
		Result("storage: %d taken, %d already on you, %d left (carry limit), %d refused, %d not owned", moved, onYou, left, refused, none);
	}
	void PutBack()
	{
		uint32_t invId = 0;
		uint8_t* inv = Inventory(&invId);
		if (!inv) { Result("put back: no inventory"); return; }
		int done = 0, keep = 0;
		for (int k = 0; k < s_movedN; k++) {
			uint8_t* it = CarriedItem(inv, invId, s_moved[k]);
			uint32_t why = 0;
			if (it && SetLocation(it, invId, 0, -1, &why)) { done++; continue; }
			s_moved[keep++] = s_moved[k];
			Log("[lab5] put back %08x: %s (%x)", s_moved[k], it ? "refused" : "not carried", why);
		}
		Result("put back in storage: %d of %d weapons", done, s_movedN);
		s_movedN = keep;
	}

	const int kGuardMax = 8;
	struct Guard { uint32_t h; uint64_t blip; uint64_t taskFrame; };
	Guard s_g[kGuardMax]; int s_gN = 0;
	struct GJob { int st, left, frames; uint64_t model; alignas(16) uint8_t look[16]; } s_gj = {};
	const char* const kForm[6] = { "Loose", "Line behind", "Single file", "V / wedge", "Circle around me", "Side by side" };

	uint8_t* GuardPtr(int k) { return k >= 0 && k < s_gN ? Gta6::FunResolvePed(s_g[k].h) : nullptr; }
	void Offset(int k, int n, float s, float* ox, float* oy)
	{
		float side = (k & 1) ? 1.0f : -1.0f, r = (float)(k / 2 + 1);
		switch (s_val[S_Formation]) {
		default:
		case 0: *ox = side * s * 0.8f * r; *oy = -s * (0.6f + 0.5f * r); break;
		case 1: *ox = ((float)k - (float)(n - 1) * 0.5f) * s; *oy = -s; break;
		case 2: *ox = 0; *oy = -s * (float)(k + 1); break;
		case 3: *ox = side * s * r; *oy = -s * r; break;
		case 4: {
			float rad = fmaxf(s, (float)n * s / 6.2831853f), a = 6.2831853f * (float)k / (float)(n > 0 ? n : 1);
			*ox = rad * sinf(a); *oy = rad * cosf(a); break;
		}
		case 5: *ox = side * s * r; *oy = 0; break;
		}
	}
	void Follow(const Ref& g, const Ref& me, float ox, float oy, float speed)
	{
		float stop = s_val[S_Formation] == 0 ? 2.0f : 0.4f;
		Call c(0xCA847381CFB51BD1ull);
		c.Arg(g).Arg(me).Arg(Vec3{ ox, oy, 0, 0 }).Arg(speed).Arg(-1).Arg(stop).Arg(1).Arg(0).Arg(1).Arg(0).Arg(0).Run();
	}
	void GiveGuardWeapon(const Ref& g, int row)
	{
		uint32_t w = Lab3::WeapRowHash(row), am = Lab3::WeapRowAmmo(row);
		if (!w) return;
		Call c(0x338DA2FB7665FB50ull); c.Arg(g).Arg((uint64_t)w).Arg(1).Arg(0).Run();
		if (am) { Call a(0x338DA2FB7665FB50ull); a.Arg(g).Arg((uint64_t)am).Arg(250).Arg(0).Run(); }
		Call e(0xAB6883F352096D4Dull); e.Arg(g).Arg((uint64_t)w).Arg(1).Arg(0).Arg(0).Arg(0).Arg(0).Run();
	}
	void BlipAdd(const Ref& e, uint64_t* blip)
	{
		if (*blip) return;
		Call c(0x2591839EDC08B3D0ull); c.Arg((uint64_t)0xFAAB5A29u).Arg(e).Arg((uint64_t)0xFAAB5A29u).Arg(0).Arg(0).Arg(0).Arg(0);
		if (c.Run()) *blip = c.Get<uint32_t>() ? c.Get<uint64_t>() : 0;
		if (*blip) { Call col(0xDDBB343E2839E45Eull); col.Arg(*blip).Arg((uint64_t)0x1F45069Cu).Run(); }
	}
	alignas(16) uint64_t s_blipArg[2];
	void BlipRemove(uint64_t* blip)
	{
		if (!*blip) return;
		s_blipArg[0] = *blip; s_blipArg[1] = 0;
		Call c(0xB8555AB50D3C3625ull); c.Arg((uint64_t)s_blipArg).Run();
		*blip = 0;
	}
	void SetupGuard(uint8_t* p, const Ref& me)
	{
		Ref g = RefOfPtr(p);
		if (s_on[T_GuardInvincible]) Invincible(g, true);
		Call gi(0x4B18598A0E9D1ECCull); gi.Arg(me);
		if (gi.Run()) { Ref grp = gi.Get<Ref>(); Call j(0x9A24CE4A60CB7F01ull); j.Arg(g).Arg(grp).Run(); }
		Call rel(0x9D26A0FB82422FB7ull); rel.Arg(me);
		uint32_t myRel = rel.Run() ? rel.Get<uint32_t>() : 0;
		if (myRel) { Call sr(0x7D62226D37F58B53ull); sr.Arg(g).Arg((uint64_t)myRel).Run(); }
		{ Call c(0x9268240B607556B2ull); c.Arg(g).Arg(1).Run(); }
		{ Call c(0xE2B62149851047A3ull); c.Arg(g).Arg(60).Run(); }
		GiveGuardWeapon(g, s_val[S_GuardWeapon]);
		Guard& G = s_g[s_gN++];
		G = {}; G.h = Gta6::FunHandle(p);
		Log("[lab5] guard %d: handle %08x rel %08x", s_gN, G.h, myRel);
	}
	void GuardJobStart(uint64_t model)
	{
		if (s_gj.st) { Result("guards: still spawning"); return; }
		Call v(0xF848F103C6D37271ull); v.Arg(model).Arg(0);
		if (!v.Run() || !(v.Get<int>() & 1)) { Result("guard model %016llx not in this game", (unsigned long long)model); return; }
		s_gj = {}; s_gj.st = 1; s_gj.model = model;
		s_gj.left = s_val[S_GuardCount] < 1 ? 1 : s_val[S_GuardCount];
		if (s_gj.left > kGuardMax - s_gN) s_gj.left = kGuardMax - s_gN;
		if (s_gj.left <= 0) { s_gj.st = 0; Result("guards: already %d (max)", s_gN); return; }
		Call r(0x9DB903CF05D701C5ull); r.Arg(model).Arg(0).Run();
		Result("guards: spawning %d", s_gj.left);
	}
	void GuardJobStep(const Ref& me)
	{
		if (!s_gj.st) return;
		s_gj.frames++;
		if (s_gj.st == 1) {
			Call l(0x622A2E49ED7C4747ull); l.Arg(s_gj.model).Arg(0);
			if (l.Run() && (l.Get<int>() & 1)) {
				if (!Lab4::LookBegin(s_gj.model, s_gj.look)) { Result("guards: look refused"); s_gj.st = 0; return; }
				s_gj.st = 2; s_gj.frames = 0;
			} else if (s_gj.frames % 30 == 0) { Call r(0x9DB903CF05D701C5ull); r.Arg(s_gj.model).Arg(0).Run(); }
			if (s_gj.frames > 300) { Result("guards: model never loaded"); s_gj.st = 0; }
			return;
		}
		if (s_gj.st == 2) {
			if (!Lab4::LookPoll(s_gj.look)) { if (s_gj.frames > 300) { Result("guards: look never loaded"); Lab4::LookRelease(s_gj.look); s_gj.st = 0; } return; }
			Vec3 p = Coords(me);
			float ox, oy; Offset(s_gN, s_gN + s_gj.left, (float)s_val[S_Spacing], &ox, &oy);
			uint8_t* mePtr = Gta6::FunPed();
			float fx = 0, fy = 1;
			if (mePtr) { fx = *(float*)(mePtr + 0x50); fy = *(float*)(mePtr + 0x54); float L = sqrtf(fx * fx + fy * fy); if (L > 0.01f) { fx /= L; fy /= L; } else { fx = 0; fy = 1; } }
			float pos[3] = { p.x + fy * ox + fx * oy, p.y - fx * ox + fy * oy, p.z };
			uint8_t* g = Lab4::FactoryPed(s_gj.model, pos, s_gj.look);
			Lab4::LookRelease(s_gj.look);
			if (!g) { Result("guards: factory refused, %d made", s_gN); s_gj.st = 0; return; }
			SetupGuard(g, me);
			if (--s_gj.left > 0 && s_gN < kGuardMax) { s_gj.st = 1; s_gj.frames = 0; return; }
			Call rel(0xD742B065B5269106ull); rel.Arg(s_gj.model).Arg(0).Run();
			s_gj.st = 0;
			Result("guards: %d with you", s_gN);
		}
	}
	void GuardsStep(const Ref& me)
	{
		int alive = 0;
		for (int k = 0; k < s_gN; k++) {
			if (Gta6::FunResolvePed(s_g[k].h)) s_g[alive++] = s_g[k];
			else { BlipRemove(&s_g[k].blip); Log("[lab5] guard %08x gone", s_g[k].h); }
		}
		s_gN = alive;
		if (s_on[T_GuardInvincible] != s_was[T_GuardInvincible])
			for (int k = 0; k < s_gN; k++) Invincible(RefOfPtr(GuardPtr(k)), s_on[T_GuardInvincible]);
		if (!s_on[T_GuardBlips] && s_was[T_GuardBlips]) for (int k = 0; k < s_gN; k++) BlipRemove(&s_g[k].blip);
		if (!s_gN || (s_frame % 15)) return;
		Vec3 m = Coords(me);
		for (int k = 0; k < s_gN; k++) {
			Ref g = RefOfPtr(GuardPtr(k));
			if (!g.Valid()) continue;
			if (s_on[T_GuardBlips]) BlipAdd(g, &s_g[k].blip);
			if (!s_on[T_GuardFollow] || LifeState(g) >= 5) continue;
			Vec3 q = Coords(g);
			float d = sqrtf((q.x - m.x) * (q.x - m.x) + (q.y - m.y) * (q.y - m.y));
			if (d > 60.0f) {
				uint8_t* mp = Gta6::FunPed();
				float fx = mp ? *(float*)(mp + 0x50) : 0, fy = mp ? *(float*)(mp + 0x54) : 1;
				SetCoords(g, Vec3{ m.x - fx * 20.0f, m.y - fy * 20.0f, m.z, 0 });
				Log("[lab5] guard %d %d m behind: placed 20 m behind the player", k, (int)d);
				s_g[k].taskFrame = 0;
			}
			if (s_frame - s_g[k].taskFrame < 120 && d < 12.0f) continue;
			float ox, oy; Offset(k, s_gN, (float)s_val[S_Spacing], &ox, &oy);
			Follow(g, me, ox, oy, d > 10.0f ? 3.0f : 2.0f);
			s_g[k].taskFrame = s_frame;
		}
	}
	bool Revive(const Ref& p)
	{
		int st = LifeState(p);
		if (st < 5) return false;
		Call r(0x74639FCA8E43717Cull); r.Arg(p).Run();
		Call mh(0x17CDB10CB8FF5BE9ull); mh.Arg(p);
		int h = mh.Run() ? mh.Get<int>() : 0;
		SetHealth(p, h > 0 ? h : 200);
		Call t(0x73B08EDD443F0130ull); t.Arg(p).Arg(0).Arg(0).Arg(0).Arg(0).Arg(0).Run();
		Log("[lab5] revive %016llx: state %d -> %d, health %d", (unsigned long long)p.lo, st, LifeState(p), h);
		return true;
	}

	struct SpBlip { uint64_t lo, hi, blip; } s_spb[64]; int s_spbN = 0;
	void SpoonerBlipsStep()
	{
		if (!s_on[T_SpoonerBlips]) {
			if (s_was[T_SpoonerBlips]) { for (int i = 0; i < s_spbN; i++) BlipRemove(&s_spb[i].blip); s_spbN = 0; }
			return;
		}
		if (s_frame % 30) return;

		bool keep[64] = {};
		int n = Lab4::SpCount();
		for (int i = 0; i < n; i++) {
			uint64_t lo, hi; bool ped;
			if (!Lab4::SpEntity(i, &lo, &hi, &ped)) continue;
			int f = -1;
			for (int k = 0; k < s_spbN && f < 0; k++) if (s_spb[k].lo == lo && s_spb[k].hi == hi) f = k;
			if (f < 0 && s_spbN < 64) { f = s_spbN++; s_spb[f] = { lo, hi, 0 }; }
			if (f < 0) continue;
			keep[f] = true;
			if (!s_spb[f].blip) BlipAdd(Ref{ lo, hi }, &s_spb[f].blip);
		}
		int w = 0;
		for (int k = 0; k < s_spbN; k++) { if (keep[k]) s_spb[w++] = s_spb[k]; else BlipRemove(&s_spb[k].blip); }
		s_spbN = w;
	}

	struct GoreSave { bool saved; float f0, f1; uint8_t b0, b1; int mode; } s_gore = {};
	void GoreStep()
	{
		int mode = s_val[S_Gore] < 0 || s_val[S_Gore] > 2 ? 0 : s_val[S_Gore];
		volatile float* f0 = (volatile float*)(s_base + 0xD7733F4);
		volatile float* f1 = (volatile float*)(s_base + 0xCDC6644);
		volatile uint8_t* b = (volatile uint8_t*)(s_base + 0xD7733F8);
		if (mode != s_gore.mode) {
			if (s_gore.saved) { *f0 = s_gore.f0; *f1 = s_gore.f1; b[0] = s_gore.b0; b[1] = s_gore.b1; s_gore.saved = false; Log("[lab5] gore: game values back"); }
			s_gore.mode = mode;
			if (!mode) { Result("blood & gore: game"); return; }
		}
		if (!mode) return;
		float want = mode == 1 ? 0.01f : 2.0f;
		uint8_t wb = mode == 1 ? 1 : 0;
		if (*f0 == want && *f1 == want && b[0] == wb && b[1] == wb) return;
		if (!s_gore.saved) {
			float a = *f0, c = *f1;
			if (!(a >= 0.0f && a <= 100.0f) || !(c >= 0.0f && c <= 100.0f) || b[0] > 1 || b[1] > 1) {
				Result("blood & gore: values look wrong (%d %d %d %d), not touched", (int)(a * 100), (int)(c * 100), b[0], b[1]);
				s_val[S_Gore] = 0; s_gore.mode = 0; return;
			}
			s_gore = { true, a, c, b[0], b[1], mode };
			Log("[lab5] gore: saved %d/100 %d/100 %d %d", (int)(a * 100), (int)(c * 100), b[0], b[1]);
		}
		*f0 = want; *f1 = want; b[0] = wb; b[1] = wb;
		Result(mode == 1 ? "blood & gore: no blood" : "blood & gore: extra gore");
	}

	void DoOp(int op, int arg, const Ref& me)
	{
		switch (op) {
		case O_GiveAllStorage: GiveAllFromStorage(me); break;
		case O_PutBack: PutBack(); break;
		case O_SpawnGuards: {
			int i = s_val[S_GuardModel];
			uint64_t m = i < 0 ? Gta6::ModelHash("s_m_x_privatesecuritybodyguard_00") : Gta6::PedModelHash(i);
			GuardJobStart(m);
			break;
		}
		case O_SpawnGuardHash: if (s_typed[0]) GuardJobStart(Gta6::ModelHash(s_typed)); break;
		case O_GuardsWeapon: {
			for (int k = 0; k < s_gN; k++) GiveGuardWeapon(RefOfPtr(GuardPtr(k)), s_val[S_GuardWeapon]);
			Result("guards given weapon %08x: %d", Lab3::WeapRowHash(s_val[S_GuardWeapon]), s_gN);
			break;
		}
		case O_GuardsKill: {
			for (int k = 0; k < s_gN; k++) { Ref g = RefOfPtr(GuardPtr(k)); Invincible(g, false); SetHealth(g, 0); }
			Result("guards killed: %d", s_gN);
			break;
		}
		case O_GuardsDelete: {
			int n = s_gN;
			for (int k = 0; k < s_gN; k++) { BlipRemove(&s_g[k].blip); Ref g = RefOfPtr(GuardPtr(k)); if (g.Valid()) DeletePed(g); }
			s_gN = 0;
			Result("guards deleted: %d", n);
			break;
		}
		case O_GuardsRevive: {
			int n = 0;
			for (int k = 0; k < s_gN; k++) if (Revive(RefOfPtr(GuardPtr(k)))) n++;
			Result("guards revived: %d", n);
			break;
		}
		case O_ReviveNearest: {
			Vec3 m = Coords(me);
			uint8_t* list[32];
			int n = Gta6::FunNearby(3, m.x, m.y, m.z, 10.0f, list, 32);
			uint8_t* mine = Gta6::FunPed();
			float best = 101.0f; Ref pick{};
			for (int i = 0; i < n; i++) {
				if (list[i] == mine) continue;
				Ref r = RefOfPtr(list[i]);
				if (LifeState(r) < 5) continue;
				Vec3 q = Coords(r);
				float d = (q.x - m.x) * (q.x - m.x) + (q.y - m.y) * (q.y - m.y) + (q.z - m.z) * (q.z - m.z);
				if (d < best) { best = d; pick = r; }
			}
			if (!pick.Valid()) { Result("revive: nobody dead within 10 m"); break; }
			Revive(pick);
			Result("revived (%.1f m)", sqrtf(best));
			break;
		}
		default: break;
		}
	}

	bool AnyActive()
	{
		if (s_tail.load() != s_head.load() || s_gj.st || s_gN || s_spbN || s_val[S_Gore] || s_gore.saved) return true;
		for (int i = 0; i < T_Count; i++) if (s_was[i] != s_on[i] || (i == T_SpoonerBlips && s_on[i])) return true;
		return false;
	}
	void Tick()
	{
		if (!s_base || !Gta6::Ready()) return;
		s_frame++;
		if (!AnyActive()) return;
		Ref me = Ped();
		if (!me.Valid()) { s_tail.store(s_head.load()); return; }
		while (s_tail.load() != s_head.load()) {
			Req r = s_ring[s_tail.load() & 31];
			s_tail.fetch_add(1);
			DoOp(r.op, r.arg, me);
		}
		GuardJobStep(me);
		GuardsStep(me);
		SpoonerBlipsStep();
		GoreStep();
		for (int i = 0; i < T_Count; i++) s_was[i] = s_on[i];
	}
}

void Init(uint64_t base)
{
	s_base = base;
	s_val[S_GuardModel] = -1;
	s_val[S_GuardCount] = 3;
	s_val[S_Formation] = 3;
	s_val[S_Spacing] = 2;
	s_val[S_GuardWeapon] = 2;
	s_on[T_GuardFollow] = true;
	s_on[T_GuardInvincible] = true;
	s_on[T_GuardBlips] = true;
	s_was[T_GuardFollow] = s_was[T_GuardInvincible] = s_was[T_GuardBlips] = true;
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
void SetTyped(const char* n) { snprintf(s_typed, sizeof(s_typed), "%s", n ? n : ""); }
const char* Status() { return s_status; }
const char* FormationName(int f) { return f >= 0 && f < 6 ? kForm[f] : "?"; }
int GuardCount() { return s_gN; }
bool GuardRef(int i, uint64_t* lo, uint64_t* hi)
{
	uint8_t* p = GuardPtr(i);
	if (!p) return false;
	Gta6::FunRef(p, lo, hi);
	return true;
}
}
