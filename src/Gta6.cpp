#include "Gta6.h"
#include <stdlib.h>
#include "VehicleTokens.h"
#include "Log.h"
#include "Vehicles.h"
#include "ItemNames.h"
#include "Gta6More.h"
#include "Movies.h"
#include "Lab.h"
#include "Lab2.h"
#include "ScriptHook.h"
#include "base/Notify.h"
#include "Features.h"
#include "ModSlots.h"
#include "NativeInvoker.h"
#include <stdio.h>
#include <kernel.h>
#include <np/np_common.h>
#include <user_service/user_service_api.h>
#include <atomic>
#include <xmmintrin.h>
#include <pad.h>
#include "Input.h"
#include "HudDraw.h"
#include <string.h>
#include <math.h>
#include <stdarg.h>

namespace Gta6 {

namespace {

	const uint64_t kCheatTable = 0x9ECE1D0;
	const uint64_t kCheat2_HealRepair = 0x53775C0;

	const uint64_t kCheat3_WantedUp = 0x5377AC0;
	const uint64_t kCheat4_WantedDown = 0x5377D50;
	const uint64_t kCheat6_Weather = 0x53780C0;
	const uint64_t kSpawnVehicle = 0x5378380;
	const uint64_t kClockSetTime = 0x537AFD0;
	const uint64_t kGetPlayerComp = 0x1637050;
	const uint64_t kLocalPlayerPed = 0xDCDBCB0;
	const uint64_t kGameClock = 0xDCEC6D0;
	const uint32_t kWantedOffset      = 0x5EFC;
	const uint64_t kExpectedImageSize = 0xebc8000 - 0x400000;

	const uint64_t kSetPlayerWanted = 0x53ACD60;
	const uint64_t kHealthRestore = 0x4F0C3B0;
	const uint64_t kVehicleFix = 0x80FEF80;
	const uint64_t kLocalPlayerVeh = 0xDCEBCE0;
	const uint64_t kStreamRequest = 0x1908520;
	const uint64_t kStreamReadyA = 0x693730;
	const uint64_t kStreamReadyB = 0x685DF0;
	const uint64_t kStreamRelease = 0x6B9DA0;
	const uint64_t kStreamCtxDefault = 0xCC64B30;
	const uint64_t kArchetypeMap = 0xE561800;
	const uint64_t kLastCheatVehicle = 0xA753E4C;

	const uint64_t kPedFlags = 0x788D0;
	const uint64_t kInvGiveItem = 0x1ADC2B0;
	const uint64_t kItemTable = 0xC31EE78;
	const uint64_t kItemTableCount = 0xC31EE80;
	const uint64_t kGiveFailId = 0xD796260;
	const uint64_t kVehiclePool = 0xE799510;
	const uint64_t kPedIntoVehicle = 0x5DA3E20;
	const uint64_t kSetConfigFlag = 0x1FD29E0;
	const uint64_t kCameraMatrix = 0xD826970;
	const uint64_t kPhysicsComp = 0x497140;
	const uint64_t kPhysicsSetVel = 0x1E7C8A0;
	const uint32_t kVtSetVelocity     = 0x150;
	const uint64_t kServiceReady = 0x1FA3AA0;
	const uint64_t kServices = 0xDCECE90;
	const uint64_t kPostSetMatrix = 0x33EE4D0;
	const uint64_t kScriptLock = 0xE6B6F10;
	const uint64_t kLock              = 0x1050;
	const uint64_t kUnlock            = 0x1000;
	const uint64_t kVehPhysics = 0xDFB600;
	const uint64_t kVehPhysicsSync = 0x3761070;
	const uint32_t kVtSetMatrix       = 0x178;
	const uint64_t kTimeScale = 0xA913724;
	const uint64_t kDensity[6]        = { 0xB14EC60, 0xB14EC68, 0xB14EC6C, 0xB14EC70, 0xB14EC74, 0xB14EC78 };
	const uint64_t kStatComp = 0x1421A0;
	const uint64_t kSeatDesc = 0x3F57400;
	const uint64_t kWarpTaskInit = 0x4533510;
	const uint64_t kTaskParamInsert = 0x344A500;
	const uint64_t kTaskParamInit = 0x3B60D0;
	const uint64_t kTaskQueue = 0x344F3C0;
	const uint64_t kTaskDtor = 0x344A010;
	const uint32_t kSeatParamKey      = 0x6AA75EC3;
	const uint32_t kGiveDefault       = 0x066532DD;
	const uint32_t kCurrencyCash      = 0x7C407083;

	const uint64_t kCheatVehicles[kVehicleCount] = {
		0x3B9B283A5603D341ull, 0x4E8641A568EE2D15ull, 0x71C465A140565342ull, 0xC39F87F8ECBDA3FBull,
		0x1D2791CEE56C976Bull, 0x76E8A9BAE0C07D92ull, 0x53B4CEE6BF57A0ACull, 0x10D323D555AC74DBull };

	typedef void (*Void_t)();
	typedef void (*SetTime_t)(int, int, int);
	typedef void (*Spawn_t)(uint64_t);
	typedef uint8_t* (*GetComp_t)(uint32_t);
	typedef void (*SetWanted_t)(uint8_t*, int, int, int, char);
	typedef void (*Handle_t)(uint32_t);
	typedef void (*Obj_t)(uint8_t*);
	typedef void (*StreamRequest_t)(uint16_t*, uint32_t*, void*, int, int, int, int, void*);
	typedef bool (*StreamReady_t)(uint16_t*);
	typedef void (*StreamRelease_t)(uint16_t*);
	typedef uint8_t* (*PedFlags_t)(uint32_t);
	typedef void (*GiveItem_t)(uint32_t*, uint8_t*, uint32_t, uint32_t, uint8_t, int, void*, void*, void*);
	typedef void (*PedIntoVeh_t)(uint8_t*, uint8_t*, bool);

	std::atomic<bool> g_godMode{false}, g_funNoFall{false}, g_tpNoFall{false}, g_spawnInside{false}, g_infArmour{false}, g_infStamina{false};
	uint64_t g_lastStaminaMs = 0;
	uint64_t g_jumpStartMs = 0, g_jumpSafeUntilMs = 0, g_fallLastMs = 0, g_lastFallLogMs = 0;
	uint64_t g_lastArmourMs = 0;
	bool g_godWasOn = false;
	uint64_t g_lastGodHealMs = 0;
	bool g_seatPending = false;
	bool g_seatNextSpawn = false;
	uint64_t g_seatAtMs = 0;

	const int kMaxItems = 4096;
	uint32_t g_items[kMaxItems];
	std::atomic<int> g_itemCount{0};
	std::atomic<uint32_t> g_lastGive{0};
	uint8_t g_functors[3][0xA0];

	typedef bool (*Ready_t)(void*);
	typedef void (*SetMatrix_t)(uint8_t*, float*, int, int, int);
	typedef void (*SeatDesc_t)(uint8_t*, uint8_t*);
	typedef void (*WarpInit_t)(uint8_t*, uint8_t*, int, uint8_t*);
	typedef void (*ParamInsert_t)(uint8_t*, uint8_t*, uint32_t);
	typedef void (*ParamInit_t)(uint8_t*);
	typedef bool (*TaskQueue_t)(uint8_t*);
	typedef void (*TaskDtor_t)(uint8_t*);

	std::atomic<int> g_seat{-1}, g_timeScale{100};
	std::atomic<int> g_flagReq{-1};
	std::atomic<bool> g_flagReqOn{false};
	std::atomic<bool> g_emptyCity{false};
	bool g_timeScaleWasSet = false, g_emptyWasOn = false;
	std::atomic<bool> g_tests[(int)Test::Count];
	bool g_testsWasOn[(int)Test::Count];
	alignas(32) uint8_t g_task[0x2C0];
	alignas(16) uint8_t g_desc[0x60], g_descCopy[0x60];

	struct Spawn { bool active; uint64_t hash; uint16_t req; uint32_t value; uint64_t startMs; const char* name; };
	Spawn g_spawn = {};
	uint8_t g_aux[16];

	bool g_spawnIsPreview = false;
	int g_spawnModelIdx = -1;
	std::atomic<int> g_previewWant{-1};
	std::atomic<uint64_t> g_previewSeenMs{0};
	uint64_t g_previewWantChangedMs = 0;
	int g_previewLastWant = -1, g_previewSuppress = -2;
	std::atomic<uint32_t> g_previewHandle{0};
	int g_previewModel = -1;
	uint64_t g_previewBornMs = 0;
	uint64_t g_lastRealSpawnMs = 0;

	struct PendingDestroy { uint32_t h; uint64_t atMs; };
	PendingDestroy g_destroyQ[8] = {};
	uint32_t g_lowerHandle = 0; uint64_t g_lowerAtMs = 0;
	std::atomic<int> g_previewAlpha{80};
	std::atomic<bool> g_previewAlphaFlag{false};
	std::atomic<float> g_speedMph{0};
	std::atomic<bool> g_inVehicle{false};
	std::atomic<float> g_radGain{0}, g_radPan{0}, g_radMuffle{0}, g_radDist{9999};
	std::atomic<bool> g_radInCar{false};
	uint32_t g_radioCarHandle = 0;
	std::atomic<double> g_odoMiles{0}, g_tripMiles{0};

	std::atomic<float> g_rpm{0};
	std::atomic<int> g_gear{0};
	std::atomic<uint32_t> g_lights{0};
	std::atomic<uint32_t> g_warn{0};

	std::atomic<float> g_realRpm{0}, g_engineHealth{1};
	std::atomic<bool> g_engineOn{true}, g_reversing{false};
	std::atomic<int> g_lightMode{0};
	std::atomic<uint32_t> g_indicators{0};
	std::atomic<float> g_fuel{-1.0f};
	std::atomic<float> g_throttle{0};
	std::atomic<bool> g_brakeOn{false};
	std::atomic<bool> g_handbrake{false};
	std::atomic<bool> g_engRanInCar{false};
	std::atomic<float> g_bodyDamage{0};
	std::atomic<uint64_t> g_realMs{0};
	std::atomic<uint32_t> g_groundHandle{0};

	bool g_capturePending = false, g_captureIsPreview = false;

	struct FunSpawn { bool armed; float p[3], v[3]; uint32_t handle; uint64_t atMs, bornMs; };
	FunSpawn g_fun = {};
	std::atomic<bool> g_funReq{false};
	int g_funModel = 0;
	float g_funP[3], g_funV[3];
	uint32_t g_funLive[6] = {}; uint64_t g_funBorn[6] = {}; int g_funNext = 0;
	uint64_t g_captureStartMs = 0;
	std::atomic<uint64_t> g_groundAt0{0}, g_groundAt1{0};

	uint64_t g_base = 0;
	bool g_gateOk = false;
	std::atomic<bool> g_npSignedIn{false};
	const char* g_reason = "not initialised";

	struct Action { Op op; int64_t arg; };
	Action g_queue[32];
	std::atomic<uint32_t> g_head{0}, g_tail{0};

	std::atomic<bool> g_neverWanted{false}, g_freezeTime{false};
	int g_frozenH = 12, g_frozenM = 0;
	bool g_freezeArmed = false;
	uint64_t g_lastWantedFixMs = 0, g_lastNpCheckMs = 0;

	Status g_status = {0, 0, -1, -1, -1};

	template <typename T> T Fn(uint64_t staticAddr) { return (T)(g_base + staticAddr); }
	uint64_t NowMs() { return sceKernelGetProcessTime() / 1000; }

	bool Readable(uint64_t addr, uint64_t len)
	{
		SceKernelVirtualQueryInfo info;
		if (sceKernelVirtualQuery((void*)addr, 0, &info, sizeof(info)) < 0) return false;
		return info.isCommitted && (info.protection & SCE_KERNEL_PROT_CPU_READ) &&
			(uint64_t)info.start <= addr && (uint64_t)info.end >= addr + len;
	}

	int g_lastNpState = -1, g_lastReach = -1;
	void CheckNp()
	{
		SceUserServiceUserId uid = -1;
		SceNpState st = SCE_NP_STATE_UNKNOWN;
		SceNpReachabilityState reach = SCE_NP_REACHABILITY_STATE_UNAVAILABLE;
		if (sceUserServiceGetInitialUser(&uid) != 0) return;
		int r1 = sceNpGetState(uid, &st);
		int r2 = sceNpGetNpReachabilityState(uid, &reach);
		bool online = r1 == 0 && st == SCE_NP_STATE_SIGNED_IN && r2 == 0 && reach == SCE_NP_REACHABILITY_STATE_REACHABLE;
		if ((int)st != g_lastNpState || (int)reach != g_lastReach) {
			g_lastNpState = (int)st; g_lastReach = (int)reach;
			Log("Gta6: NP state %d (ret 0x%x), reachability %d (ret 0x%x) -> %s", (int)st, r1, (int)reach, r2,
				online ? "ONLINE, features locked" : "offline, features allowed");
		}
		g_npSignedIn.store(online);
	}

	uint8_t* PlayerPed()
	{
		uint64_t p = g_base + kLocalPlayerPed;
		return *(uint8_t* volatile*)p;
	}

	int ReadWanted(uint8_t* ped)
	{
		if (!ped) return -1;
		uint32_t handle = *(uint32_t*)(ped + 0x9C);
		if (((handle >> 17) & 0x1F) != 3) return -1;
		uint8_t* comp = Fn<GetComp_t>(kGetPlayerComp)(handle);
		return comp ? *(int*)(comp + kWantedOffset) : -1;
	}

	bool LookupModel(uint64_t hash, uint32_t* value)
	{
		uint64_t map = g_base + kArchetypeMap;
		uint32_t buckets = *(volatile uint32_t*)(map + 4);
		if (!buckets) return false;
		uint64_t b = map + 8 + (hash % buckets) * 0x58;
		uint32_t n = *(uint32_t*)(b + 4);
		uint64_t* keys = *(uint64_t**)(b + 8);
		uint32_t* vals = *(uint32_t**)(b + 0x18);
		uint32_t v = 0; bool found = false;
		if (n && keys && vals && Readable((uint64_t)keys, 8ull * n) && Readable((uint64_t)vals, 4ull * n))
			for (uint32_t i = 0; i < n; i++) if (keys[i] == hash) { v = vals[i]; found = true; break; }
		if (!found) {
			uint8_t* arr = *(uint8_t**)(b + 0x48);
			uint16_t cnt = *(uint16_t*)(b + 0x50);
			if (arr && cnt && Readable((uint64_t)arr, 16ull * cnt))
				for (uint32_t i = 0; i < cnt; i++) if (*(uint64_t*)(arr + 16 * i) == hash) { v = *(uint32_t*)(arr + 16 * i + 8); found = true; break; }
		}
		if (!found) return false;
		uint32_t ex = *(uint32_t*)(b + 0x24);
		uint32_t* exl = *(uint32_t**)(b + 0x28);
		if (ex && exl && Readable((uint64_t)exl, 4ull * ex))
			for (uint32_t i = 0; i < ex; i++) if (((v ^ exl[i]) & 0x3FFFFF) == 0) return false;
		*value = v;
		return true;
	}

	void StartSpawn(uint64_t hash, const char* name)
	{
		if (g_spawn.active) { Log("Gta6: spawn already in progress"); return; }
		uint32_t v = 0;
		if (!LookupModel(hash, &v)) { Log("Gta6: model %s (%016llx) not registered / excluded", name, (unsigned long long)hash); return; }
		memset(g_aux, 0, sizeof(g_aux));
		g_spawn = { true, hash, 0, v, NowMs(), name };
		Fn<StreamRequest_t>(kStreamRequest)(&g_spawn.req, &g_spawn.value, (void*)(g_base + kStreamCtxDefault), 0, 9, 1, 0, g_aux);
		Log("Gta6: spawn %s: model value %08x, request %04x", name, v, g_spawn.req);
	}

	uint8_t* ResolveVehicle(uint32_t h);
	NativeInvoker::Ref RefOf(uint8_t* ent);

	void ScriptGround(uint64_t now)
	{
		std::atomic<uint64_t>* ats[2] = { &g_groundAt0, &g_groundAt1 };
		for (auto* a : ats) {
			uint64_t at = a->load();
			if (!at || now < at) continue;
			a->store(0);
			uint32_t h = g_groundHandle.load();
			uint8_t* veh = ResolveVehicle(h);
			if (!veh) continue;
			NativeInvoker::Ref r = RefOf(veh);
			if (!r.Valid()) continue;
			if (a == &g_groundAt0) { NativeInvoker::Call en(0x3465D18749B305EBull); en.Arg(r).Arg(1).Arg(1).Arg(0).Run(); }
			NativeInvoker::Call v(0x91692E90E3664484ull);
			v.Arg(r).Arg(NativeInvoker::Vec3{ 0, 0, -3.0f, 0 });
			bool pushed = v.Run();
			NativeInvoker::Call c(0xFE1F80AD8D9CCCDAull);
			c.Arg(r).Arg(1).Arg(0).Arg(0);
			Log("Gta6: spawned car %08x: push %d, on the ground %d (script tick)", h, (int)pushed, (int)c.Run());
		}
	}

	bool DestroyVehicle(uint32_t h)
	{
		uint8_t* ent = ResolveVehicle(h);
		if (!ent) return false;
		uint8_t* tc = Fn<uint8_t* (*)(uint32_t)>(0x22430)(h);
		if (tc && (__atomic_fetch_or((uint32_t*)(tc + 0x6A4), 1u, __ATOMIC_SEQ_CST) & 1)) return true;
		uint32_t cap = *(volatile uint32_t*)(g_base + 0xCC5CD50);
		uint32_t* ctr = (uint32_t*)(g_base + 0xCC5CD60);
		uint64_t* buf = *(uint64_t* volatile*)(g_base + 0xCC5CD58);
		if (!cap || !buf) return false;
		uint32_t old, idx;
		do { old = *(volatile uint32_t*)ctr; idx = (old + 1) % cap; } while (!__sync_bool_compare_and_swap(ctr, old, idx));
		uint8_t type = ent[0x30];
		uint8_t* pool = *(uint8_t* volatile*)(g_base + 0xE799500 + 8 * (uint64_t)type);
		if (!pool) return false;
		uint32_t slot = (uint32_t)(((uint64_t)ent - *(uint64_t*)pool) / *(uint32_t*)(pool + 8)) & 0x1FFFF;
		uint32_t gen = (*(uint32_t**)(pool + 0x20))[slot];
		uint32_t i = (idx - 1 < cap - 1) ? idx - 1 : cap - 1;
		buf[i] = ((gen * 32) & 0xFFC00000) | slot | ((uint32_t)(type & 0x1F) << 17);
		return true;
	}

	void GetPos(uint8_t* ent, float* x, float* y, float* z);
	void SetPos(uint8_t* ent, float x, float y, float z);
	void SetVelocity(uint8_t* ent, float vx, float vy, float vz);
	uint8_t* CurrentVehicle(uint8_t* ped);

	void SetPosYaw(uint8_t* ent, float x, float y, float z, float yaw)
	{
		alignas(16) float m[16];
		memcpy(m, ent + 0x40, 64);
		float r = yaw * 0.0174533f, c = __builtin_cosf(r), s = __builtin_sinf(r);
		m[0] = c;  m[1] = s;  m[2] = 0;
		m[4] = -s; m[5] = c;  m[6] = 0;
		m[8] = 0;  m[9] = 0;  m[10] = 1;
		int sx = (int)(x / 32.0f), sy = (int)(y / 32.0f);
		m[12] = x - 32.0f * sx; m[13] = y - 32.0f * sy; m[14] = z;
		((int16_t*)&m[15])[0] = (int16_t)sx;
		((int16_t*)&m[15])[1] = (int16_t)sy;
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		SetMatrix_t set = *(SetMatrix_t*)(*(uint8_t**)ent + kVtSetMatrix);
		set(ent, m, 1, 1, 0);
		uint8_t* phys = Fn<uint8_t* (*)(uint32_t)>(kVehPhysics)(*(uint32_t*)(ent + 0x9C));
		if (phys) Fn<Obj_t>(kVehPhysicsSync)(phys);
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
	}

	void PlacePreview(uint32_t h, uint64_t now)
	{
		if (now < g_previewBornMs + 300) return;
		uint8_t* veh = ResolveVehicle(h);
		uint8_t* ped = PlayerPed();
		if (!veh || !ped) return;
		uint8_t* car = CurrentVehicle(ped);
		uint8_t* from = car ? car : ped;
		float px, py, pz;
		GetPos(from, &px, &py, &pz);
		const float* f = (const float*)(from + 0x50);
		float fx = f[0], fy = f[1], len = __builtin_sqrtf(fx * fx + fy * fy);
		if (len < 0.01f) { fx = 0; fy = 1; len = 1; }
		fx /= len; fy /= len;
		float d = car ? 9.0f : 6.5f;
		float z = car ? pz : pz - 0.45f;
		float yaw = (float)((now - g_previewBornMs) % 20000) / 20000.0f * 360.0f;
		SetPosYaw(veh, px + fx * d, py + fy * d, z, yaw);
		SetVelocity(veh, 0, 0, 0);
	}

	void QueueDestroy(uint32_t h, uint64_t bornMs, uint64_t now)
	{
		uint64_t at = bornMs + 1200 > now ? bornMs + 1200 : now;
		if (at > now) {
			uint8_t* veh = ResolveVehicle(h);
			if (veh) { float x, y, z; GetPos(veh, &x, &y, &z); SetPos(veh, x, y, z + 60.0f); SetVelocity(veh, 0, 0, 0); }
		}
		for (auto& q : g_destroyQ) if (!q.h) { q.h = h; q.atMs = at; Log("Gta6: car %08x will be removed in %llu ms", h, (unsigned long long)(at - now)); return; }
		Log("Gta6: destroy queue full, car %08x left", h);
	}
	void StepDestroyQueue(uint64_t now)
	{
		for (auto& q : g_destroyQ) {
			if (!q.h || now < q.atMs) continue;
			Log("Gta6: car %08x removed: %s", q.h, DestroyVehicle(q.h) ? "destroy queued" : "already gone");
			q.h = 0;
		}
	}

	void StepLower(uint64_t now)
	{
		if (!g_lowerHandle || now < g_lowerAtMs) return;
		uint32_t h = g_lowerHandle; g_lowerHandle = 0;
		uint8_t* veh = ResolveVehicle(h);
		uint8_t* ped = PlayerPed();
		if (!veh || !ped) return;
		float vx, vy, vz, px, py, pz;
		GetPos(veh, &vx, &vy, &vz);
		uint8_t* car = CurrentVehicle(ped);
		GetPos(car ? car : ped, &px, &py, &pz);
		float target = car ? pz + 0.3f : pz - 0.15f;
		if (target < vz) { SetPos(veh, vx, vy, target); Log("Gta6: spawned car %08x lowered %.1f m", h, vz - target); }
	}

	void StepCluster(uint64_t now, float mph, float prevMph)
	{
		static float s_rpm = 800;
		static uint64_t s_ms = 0, s_absUntil = 0, s_launchMs = 0;
		float dt = s_ms && now > s_ms ? (now - s_ms) / 1000.0f : 0.016f;
		s_ms = now;
		uint32_t held = Input::Held();
		bool gas = held & SCE_PAD_BUTTON_R2, brake = held & SCE_PAD_BUTTON_L2, hand = held & SCE_PAD_BUTTON_CROSS;

		if (now - g_realMs.load() < 500) { gas = g_throttle.load() > 0.3f; brake = g_brakeOn.load(); hand = g_handbrake.load(); }

		static const float kTop[7] = { 0, 28, 48, 72, 98, 128, 999 };
		int gear = 0;
		float target;
		if (mph < 1.0f) {
			gear = gas ? 1 : 0;
			target = gas ? 3600.0f : 850.0f;
		} else {
			gear = 1;
			while (gear < 6 && mph > kTop[gear]) gear++;
			float lo = kTop[gear - 1], hi = gear == 6 ? 170.0f : kTop[gear];
			float f = (mph - lo) / (hi - lo);
			target = (gear == 1 ? 1100.0f : 3000.0f) + f * (gear == 1 ? 5600.0f : 3900.0f);
			if (!gas) target *= 0.82f;
		}
		bool real = now - g_realMs.load() < 500;
		if (real) target = g_realRpm.load();
		s_rpm += (target - s_rpm) * (dt * 10.0f > 1 ? 1 : dt * 10.0f);
		g_rpm.store(s_rpm);

		if (real) gear = !g_engineOn.load() ? 0 : g_reversing.load() ? -1 : (mph < 1.0f && !gas) ? 0 : 7;
		else gear = gear ? 7 : 0;
		g_gear.store(gear);

		float decel = dt > 0 ? (prevMph - mph) / dt : 0;
		if (brake && mph > 10 && decel > 14) s_absUntil = now + 400;
		if (gas && mph < 12) { if (!s_launchMs) s_launchMs = now; } else s_launchMs = 0;
		uint32_t m = 0;
		if (hand) m |= 1u << 4;
		if (now - g_realMs.load() < 500) {
			float hp = g_engineHealth.load();
			bool on = g_engineOn.load();
			if (hp < 0.5f) m |= 1u << 0;
			else if (hp < 0.985f && (now / 400) % 2) m |= 1u << 0;
			if (!on || hp < 0.6f) m |= 1u << 1;
			if (!on) m |= 1u << 2;
			if (g_lightMode.load() == 2) m |= 1u << 7;
			uint32_t ind = g_indicators.load();
			if ((now / 400) % 2) {
				if (ind & 0x8000) m |= 1u << 8;
				if (ind & 0x4000) m |= 1u << 9;
			}
		}
		if (now < s_absUntil && (now / 120) % 2) m |= 1u << 3;
		if (s_launchMs && now - s_launchMs > 150 && now - s_launchMs < 1500 && (now / 100) % 2) m |= 1u << 5;
		g_lights.store(m);

		uint32_t w = 0;
		if (now - g_realMs.load() < 500) {
			float hp = g_engineHealth.load();
			if (hp < 0.5f) w |= 1u << 0; else if (hp < 0.985f) w |= 1u << 1;
			if (g_engineOn.load()) g_engRanInCar.store(true);
			else if (g_engRanInCar.load()) w |= 1u << 2;
			if (g_bodyDamage.load() > 0.05f) w |= 1u << 4;
			if (g_indicators.load() & 0x10000) w |= 1u << 6;
			float f = g_fuel.load();
			if (f >= 0 && f < 0.15f) w |= 1u << 8;
		}
		if (hand && mph > 5) w |= 1u << 3;
		if (s_rpm > 6800) w |= 1u << 5;
		g_warn.store(w);
	}

	void StepOdometerFile(uint64_t now)
	{
		static bool s_loaded = false;
		static uint64_t s_saveMs = 0;
		static double s_saved = -1;
		const char* path = "/data/GTA6Menu/odometer.txt";
		if (!s_loaded) {
			s_loaded = true;
			int fd = sceKernelOpen(path, SCE_KERNEL_O_RDONLY, 0);
			if (fd >= 0) {
				char b[32] = {};
				sceKernelRead(fd, b, sizeof(b) - 1);
				sceKernelClose(fd);
				double v = 0;
				if (sscanf(b, "%lf", &v) == 1 && v >= 0) g_odoMiles.store(v);
			}
			s_saved = g_odoMiles.load();
			s_saveMs = now;
		}
		if (now - s_saveMs < 20000) return;
		s_saveMs = now;
		double v = g_odoMiles.load();
		if (v - s_saved < 0.01) return;
		s_saved = v;
		int fd = sceKernelOpen(path, SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
		if (fd < 0) return;
		char b[32];
		int n = snprintf(b, sizeof(b), "%.3f\n", v);
		sceKernelWrite(fd, b, n);
		sceKernelClose(fd);
	}

	void StepRadioSpatial()
	{
		uint8_t* ped = PlayerPed();
		if (!ped) return;
		uint8_t* car = CurrentVehicle(ped);
		if (car) {
			g_radioCarHandle = *(uint32_t*)(car + 0x9C);
			g_radInCar.store(true); g_radGain.store(1); g_radPan.store(0); g_radMuffle.store(0); g_radDist.store(0);
			return;
		}
		g_radInCar.store(false);
		uint8_t* rc = g_radioCarHandle ? ResolveVehicle(g_radioCarHandle) : nullptr;
		if (!rc) { g_radGain.store(0); g_radDist.store(9999); return; }
		float px, py, pz, cx, cy, cz;
		GetPos(ped, &px, &py, &pz);
		GetPos(rc, &cx, &cy, &cz);
		float dx = cx - px, dy = cy - py, dz = cz - pz;
		float d = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
		float g = d < 3.0f ? 1.0f : 1.0f - (d - 3.0f) / 27.0f;
		if (g < 0) g = 0;
		g *= g;
		const float* f = (const float*)(ped + 0x50);
		float pan = d > 0.5f ? (dx * f[1] - dy * f[0]) / d : 0;
		if (pan > 1) pan = 1;
		if (pan < -1) pan = -1;
		float m = 0.55f + d / 60.0f;
		if (m > 0.92f) m = 0.92f;
		g_radGain.store(g); g_radPan.store(pan); g_radMuffle.store(m); g_radDist.store(d);
	}

	void StepSpeed(uint64_t now)
	{
		static float s_x = 0, s_y = 0, s_z = 0, s_mph = 0;
		static uint64_t s_ms = 0;
		static uint8_t* s_car = nullptr;
		uint8_t* ped = PlayerPed();
		uint8_t* car = ped ? CurrentVehicle(ped) : nullptr;
		StepOdometerFile(now);
		if (!car) { g_inVehicle.store(false); g_speedMph.store(0); s_car = nullptr; s_mph = 0; return; }
		if (car != s_car) { g_tripMiles.store(0); g_engRanInCar.store(false); }
		float x, y, z;
		GetPos(car, &x, &y, &z);
		if (car == s_car && now > s_ms) {
			float dt = (now - s_ms) / 1000.0f;
			if (dt < 0.004f) return;
			float dx = x - s_x, dy = y - s_y, dz = z - s_z;
			float d = __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
			float mph = dt < 0.5f && d < 60.0f ? d / dt * 2.23694f : s_mph;
			if (dt < 0.5f && d < 60.0f && d > 0.01f) {
				g_odoMiles.store(g_odoMiles.load() + d / 1609.34);
				g_tripMiles.store(g_tripMiles.load() + d / 1609.34);
			}
			s_mph += (mph - s_mph) * 0.25f;
			if (s_mph < 0.3f) s_mph = 0;
		}
		float prevMph = g_speedMph.load();
		s_car = car; s_x = x; s_y = y; s_z = z; s_ms = now;
		g_inVehicle.store(true);
		g_speedMph.store(s_mph);
		StepCluster(now, s_mph, prevMph);
	}

	void StepCapture(uint64_t now)
	{
		if (!g_capturePending) return;
		uint32_t h = *(volatile uint32_t*)(g_base + kLastCheatVehicle);
		if (h == 0x1FFFF || h == 0) {
			if (now > g_captureStartMs && now - g_captureStartMs > 2000) { g_capturePending = false; Log("Gta6: spawned car handle never showed up"); }
			return;
		}
		g_capturePending = false;
		Log("Gta6: spawned car handle %08x%s after %llu ms", h, g_captureIsPreview ? " (preview)" : "",
			(unsigned long long)(now > g_captureStartMs ? now - g_captureStartMs : 0));
		if (g_captureIsPreview) {
			g_previewHandle.store(h);
			g_previewBornMs = now;
		} else if (g_fun.armed) {
			g_fun.handle = h; g_fun.atMs = now + 300; g_fun.bornMs = now;
		} else {
			g_lastRealSpawnMs = now;
			g_lowerHandle = h; g_lowerAtMs = now + 250;
			g_groundHandle.store(h);
			g_groundAt0.store(now + 400); g_groundAt1.store(now + 1100);
		}
	}

	void QueueDestroy(uint32_t h, uint64_t bornMs, uint64_t now);
	void StartSpawn(uint64_t hash, const char* name);
	uint8_t* ResolveVehicle(uint32_t h);
	void SetPos(uint8_t* ent, float x, float y, float z);
	void SetVelocity(uint8_t* ent, float vx, float vy, float vz);

	void StepFunSpawn(uint64_t now)
	{
		if (g_funReq.exchange(false) && !g_spawn.active && !g_capturePending && !g_fun.armed) {
			g_fun = {};
			g_fun.armed = true;
			for (int k = 0; k < 3; k++) { g_fun.p[k] = g_funP[k]; g_fun.v[k] = g_funV[k]; }
			int m = g_funModel;
			if (m >= 0 && m < kVehicleModelCount) StartSpawn(kVehicleModels[m].hash, kVehicleModels[m].name);
			if (!g_spawn.active) g_fun.armed = false;
		}
		if (g_fun.armed && !g_spawn.active && !g_capturePending && !g_fun.handle) g_fun.armed = false;
		if (g_fun.armed && g_fun.handle && now >= g_fun.atMs) {
			uint8_t* car = ResolveVehicle(g_fun.handle);
			if (car) { SetPos(car, g_fun.p[0], g_fun.p[1], g_fun.p[2]); SetVelocity(car, g_fun.v[0], g_fun.v[1], g_fun.v[2]); }

			if (g_funLive[g_funNext]) QueueDestroy(g_funLive[g_funNext], g_funBorn[g_funNext], now);
			g_funLive[g_funNext] = g_fun.handle; g_funBorn[g_funNext] = g_fun.bornMs;
			g_funNext = (g_funNext + 1) % 6;
			g_fun = {};
		}
	}

	void StepPreview(uint64_t now)
	{
		StepCapture(now);
		StepFunSpawn(now);
		int raw = g_previewWant.load();
		if (now - g_previewSeenMs.load() > 400) raw = -1;
		if (raw != g_previewLastWant) {
			g_previewLastWant = raw;
			g_previewWantChangedMs = now;
			if (raw != g_previewSuppress) g_previewSuppress = -2;
		}
		StepDestroyQueue(now);
		StepLower(now);
		int want = raw == g_previewSuppress ? -1 : raw;
		uint32_t h = g_previewHandle.load();
		if (want < 0) {
			if (h) { QueueDestroy(h, g_previewBornMs, now); g_previewHandle.store(0); }
			g_previewModel = -1;
			return;
		}
		if (h) PlacePreview(h, now);
		if (want == g_previewModel || g_spawn.active || g_capturePending) return;
		if (now > g_lastRealSpawnMs && now - g_lastRealSpawnMs < 1500) return;
		if (now - g_previewWantChangedMs < 300) return;
		g_previewModel = want;
		g_spawnIsPreview = true;
		StartSpawn(kVehicleModels[want].hash, kVehicleModels[want].name);
		if (!g_spawn.active) g_spawnIsPreview = false;
	}

	void ScriptPreviewGhost(uint64_t now)
	{

		static uint32_t s_car = 0;
		static int s_done = 0;
		uint32_t h = g_previewHandle.load();
		if (h != s_car) { s_car = h; s_done = 0; }
		if (!h || s_done >= 2) return;
		uint64_t due = g_previewBornMs + (s_done == 0 ? 400 : 1200);
		if (now < due) return;
		s_done++;
		uint8_t* veh = ResolveVehicle(h);
		if (!veh) return;
		NativeInvoker::Ref r = RefOf(veh);
		if (!r.Valid()) return;
		NativeInvoker::Call c(0xE2618458F20896D4ull);
		bool ok = c.Arg(r).Arg(g_previewAlpha.load()).Arg(g_previewAlphaFlag.load()).Run();
		NativeInvoker::Call nc(0x3BF3E1677C6F8AE2ull);
		bool okc = nc.Arg(r).Arg(false).Arg(false).Run();
		if (s_done == 1) Log("Gta6: preview %08x hologram: alpha %d -> %d, no collision -> %d", h, g_previewAlpha.load(), (int)ok, (int)okc);
	}

	uint8_t* g_tankCar = nullptr; uint8_t* g_tankPtr = nullptr; uint32_t g_tankN = 0; bool g_tankOk = false;
	void ScriptClusterRead(uint64_t now)
	{
		static uint64_t s_last = 0;
		if (!HudDraw::SpeedoActive()) return;
		if (now - s_last < 30) return;
		s_last = now;
		uint8_t* ped = PlayerPed();
		uint8_t* car = ped ? CurrentVehicle(ped) : nullptr;
		if (!car) { g_tankCar = nullptr; return; }
		NativeInvoker::Ref r = RefOf(car);
		if (!r.Valid()) return;
		NativeInvoker::Call rpm(0xC69FD0AC27EBDCDCull);
		if (!rpm.Arg(r).Run()) return;
		NativeInvoker::Call on(0xD33613CFE552CF8Aull);
		NativeInvoker::Call hp(0x44D7211106D733B8ull);
		NativeInvoker::Call sv(0x95BE623A0D24F67Eull);
		NativeInvoker::Call lm(0x869C1F4818C690F1ull);
		bool okOn = on.Arg(r).Run(), okHp = hp.Arg(r).Run(), okSv = sv.Arg(r).Arg(true).Run(), okLm = lm.Arg(r).Run();
		if (okLm) g_lightMode.store(lm.Get<int32_t>());

		{
			uint8_t* eng = Fn<uint8_t* (*)(uint32_t)>(0x28BDB0)(*(uint32_t*)(car + 0x9C));
			float fuel = -1.0f;
			if (eng) {
				uint32_t n = *(volatile uint32_t*)(eng + 196);
				uint8_t* tanks = *(uint8_t* volatile*)(eng + 200);

				if (car != g_tankCar || tanks != g_tankPtr || n != g_tankN) {
					g_tankCar = car; g_tankPtr = tanks; g_tankN = n;
					g_tankOk = n && n <= 8 && tanks && Readable((uint64_t)tanks, 20ull * n);
				}
				if (g_tankOk) {
					float cap = 0, lvl = 0;
					for (uint32_t i = 0; i < n; i++) { cap += *(float*)(tanks + 20 * i); lvl += *(float*)(tanks + 20 * i + 4); }
					if (cap > 0) fuel = lvl / cap;
				}
			}
			g_fuel.store(fuel);
			if (eng) g_throttle.store(*(volatile float*)(eng + 0x128));
			NativeInvoker::Call bk(0x065EEE33E7F82B83ull);
			if (bk.Arg(r).Run()) g_brakeOn.store(bk.Get<int32_t>() != 0);
			NativeInvoker::Call hb(0x2BDACD959D4223F0ull);
			if (hb.Arg(r).Run()) g_handbrake.store(hb.Get<int32_t>() != 0);
		}
		uint8_t* lit = Fn<uint8_t* (*)(uint32_t)>(0xE17640)(*(uint32_t*)(car + 0x9C));
		g_indicators.store(lit ? *(volatile uint32_t*)(lit + 0x20) : 0);
		NativeInvoker::Call bd(0xB682036E53B403BEull);
		if (bd.Arg(r).Run()) g_bodyDamage.store(bd.Get<float>());
		g_realRpm.store(rpm.Get<float>());
		if (okOn) g_engineOn.store(on.Get<int32_t>() != 0);
		if (okHp) g_engineHealth.store(hp.Get<float>());
		if (okSv) g_reversing.store(sv.Get<NativeInvoker::Vec3>().y < -0.5f);
		g_realMs.store(now);
	}

	const uint64_t kScriptCreateVehicle = 0x6DDD370;
	typedef uint32_t (*CreateVeh_t)(void*, void*, uint32_t*);
	alignas(16) uint8_t g_dsDesc[0xB0];
	alignas(16) uint8_t g_dsParams[0x60];
	std::atomic<int> g_dsState{0};
	uint64_t g_dsHash = 0, g_dsAskMs = 0;
	uint32_t g_dsHandle = 0, g_dsStatus = 0, g_seatHandle = 0;
	int g_dsTries = 0, g_dsFails = 0;
	void GetPos(uint8_t* ent, float* x, float* y, float* z);
	void ScriptDirectSpawn()
	{
		int want = 1;
		if (!g_dsState.compare_exchange_strong(want, 4)) return;
		uint8_t* ped = *(uint8_t* volatile*)(g_base + kLocalPlayerPed);
		if (!ped || !Readable((uint64_t)ped, 0x80)) { g_dsStatus = 0; g_dsState.store(3); return; }
		uint8_t* veh = g_inVehicle.load() ? *(uint8_t* volatile*)(g_base + kLocalPlayerVeh) : nullptr;
		uint8_t* from = veh && Readable((uint64_t)veh, 0x80) ? veh : ped;
		float x, y, z;
		GetPos(from, &x, &y, &z);
		const float* f = (const float*)(from + 0x50);
		float fx = f[0], fy = f[1], fl = sqrtf(fx * fx + fy * fy);
		if (fl < 0.1f) { fx = 0; fy = 1; } else { fx /= fl; fy /= fl; }
		float dist = from == ped ? 6.0f : 9.0f;
		uint8_t* D = g_dsDesc;
		memset(D, 0, sizeof(g_dsDesc));
		memset(g_dsParams, 0, sizeof(g_dsParams));
		*(uint64_t*)(D + 0x00) = g_dsHash;
		*(int32_t*)(D + 0x1C) = -1;
		*(float*)(D + 0x20) = x + fx * dist;
		*(float*)(D + 0x24) = y + fy * dist;
		*(float*)(D + 0x28) = z - (from == ped ? 0.9f : 0.5f);
		*(float*)(D + 0x30) = atan2f(-fx, fy);
		D[0x3A] = 1;
		D[0x45] = 1;
		*(float*)(D + 0x54) = 3.0f;
		uint32_t st = 0;
		uint32_t h = Fn<CreateVeh_t>(kScriptCreateVehicle)(D, g_dsParams, &st);
		g_dsStatus = st;
		if (st == 5 && h != 0xFFFFFFFFu) { g_dsHandle = h; g_dsState.store(2); }
		else if (st == 1 && ++g_dsTries < 30) g_dsState.store(1);
		else g_dsState.store(3);
	}

	void ScriptTick()
	{
		uint64_t now = NowMs();
		ScriptDirectSpawn();
		ScriptGround(now);
		ScriptPreviewGhost(now);
		ScriptClusterRead(now);
	}

	void StepSpawn(uint64_t now)
	{
		if (!g_spawn.active) return;
		bool ready = (g_spawn.req & 0x3FFF) && Fn<StreamReady_t>(kStreamReadyA)(&g_spawn.req) &&
			Fn<StreamReady_t>(kStreamReadyB)(&g_spawn.req);
		if (ready && !g_spawnIsPreview && !g_fun.armed && g_dsFails < 3) {

			int ds = g_dsState.load();
			if (ds == 0) { g_dsHash = g_spawn.hash; g_dsTries = 0; g_dsAskMs = now; g_dsState.store(1); return; }
			if (ds == 1 || ds == 4) {
				if (now - g_dsAskMs < 1500) return;
				int w = 1;
				if (!g_dsState.compare_exchange_strong(w, 0)) return;
				Log("Gta6: direct create %s: no script tick answer, cheat spawn instead", g_spawn.name);
			} else if (ds == 2) {
				uint32_t h = g_dsHandle;
				g_dsState.store(0);
				g_dsFails = 0;
				uint32_t oldPreview = g_previewHandle.load();
				if (oldPreview) {
					QueueDestroy(oldPreview, g_previewBornMs, now);
					g_previewHandle.store(0);
					g_previewModel = -1;
					g_previewSuppress = g_spawnModelIdx;
				}
				Log("Gta6: spawned %s (direct create, handle %08x) after %llu ms", g_spawn.name, h,
					(unsigned long long)(now > g_spawn.startMs ? now - g_spawn.startMs : 0));
				g_lastRealSpawnMs = now;
				g_groundHandle.store(h);
				g_groundAt0.store(now + 300);
				if (g_spawnInside.load() || g_seatNextSpawn) { g_seatHandle = h; g_seatPending = true; g_seatAtMs = now + 200; }
				g_seatNextSpawn = false;
				g_spawnModelIdx = -1;
				if (g_spawn.req & 0x3FFF) Fn<StreamRelease_t>(kStreamRelease)(&g_spawn.req);
				g_spawn.active = false;
				return;
			} else if (ds == 3) {
				g_dsState.store(0);
				g_dsFails++;
				Log("Gta6: direct create %s failed (status %u, tries %d), cheat spawn instead%s", g_spawn.name, g_dsStatus,
					g_dsTries, g_dsFails >= 3 ? "; direct create off until restart" : "");
			}
		}
		if (ready) {
			bool preview = g_spawnIsPreview;
			uint32_t oldPreview = g_previewHandle.load();
			if (!preview && oldPreview) {
				QueueDestroy(oldPreview, g_previewBornMs, now);
				g_previewHandle.store(0);
				g_previewModel = -1;
				g_previewSuppress = g_spawnModelIdx;
			}

			bool cheatDeletes = preview && oldPreview && now > g_previewBornMs + 1200;
			if (preview && oldPreview && !cheatDeletes) { QueueDestroy(oldPreview, g_previewBornMs, now); g_previewHandle.store(0); }
			*(volatile uint32_t*)(g_base + kLastCheatVehicle) = cheatDeletes ? oldPreview : 0x1FFFF;
			Fn<Spawn_t>(kSpawnVehicle)(g_spawn.hash);
			*(volatile uint32_t*)(g_base + kLastCheatVehicle) = 0x1FFFF;
			Log("Gta6: spawned %s%s after %llu ms", g_spawn.name, preview ? " (preview)" : "",
				(unsigned long long)(now > g_spawn.startMs ? now - g_spawn.startMs : 0));
			if (preview) g_previewHandle.store(0);
			else if ((g_spawnInside.load() || g_seatNextSpawn) && !g_fun.armed) { g_seatPending = true; g_seatAtMs = now + 300; }
			g_seatNextSpawn = false;
			g_capturePending = true; g_captureIsPreview = preview; g_captureStartMs = now;
			g_spawnIsPreview = false;
			g_spawnModelIdx = -1;
		} else if (now <= g_spawn.startMs || now - g_spawn.startMs < 6000) {
			return;
		} else {
			Log("Gta6: spawn %s timed out (request %04x)", g_spawn.name, g_spawn.req);
			g_seatNextSpawn = false;
			g_spawnIsPreview = false;
			g_spawnModelIdx = -1;
		}
		if (g_spawn.req & 0x3FFF) Fn<StreamRelease_t>(kStreamRelease)(&g_spawn.req);
		g_spawn.active = false;
	}

	uint8_t* ResolveVehicle(uint32_t h)
	{
		uint8_t* pool = *(uint8_t* volatile*)(g_base + kVehiclePool);
		if (!pool || !Readable((uint64_t)pool, 0x30)) return nullptr;
		uint8_t* base = *(uint8_t**)pool;
		uint32_t stride = *(uint32_t*)(pool + 8), cap = *(uint32_t*)(pool + 0xC);
		uint32_t slot = h & 0x1FFFF;
		if (!base || !stride || slot >= cap) return nullptr;
		uint8_t* obj = base + (uint64_t)slot * stride;
		if (!Readable((uint64_t)obj, 0xA0) || *(uint32_t*)(obj + 0x9C) != h) return nullptr;
		return obj;
	}

	NativeInvoker::Ref RefOf(uint8_t* ent)
	{
		NativeInvoker::Ref r = { 0, 0 };
		if (!ent) return r;
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		Fn<void (*)(uint8_t*, NativeInvoker::Ref*, int)>(0x8962F0)(ent, &r, 2);
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
		return r;
	}

	NativeInvoker::Ref g_lastVehRef{};
	uint8_t* g_lastVehPtr = nullptr;

	void StepLastVehicle()
	{
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (!veh || veh == g_lastVehPtr) return;
		NativeInvoker::Ref r = RefOf(veh);
		if (r.Valid()) { g_lastVehRef = r; g_lastVehPtr = veh; }
	}

	enum class TK : uint8_t { PedBool, PedFloat, PedFlag, PedVelUp, PedCoordsUp, PedTurn, PedSpeedLog,
		VehBool, VehFloat, VehVoid, VehEngine, VehForceUp, ExplodeNear, ClockDate,
		PedVisible, PedOutline, PedAmmo, PedVoid, Density, VehUpright, VehSpin, VehCollision, VehVisible };
	std::atomic<bool> g_densityZero{false};
	const uint64_t kDensityNatives[] = { 0x68EF9B06B8871B09ull, 0x99493085D9FE3483ull, 0x2FA6155207FE6D2Eull,
		0x281F2AEA2300C516ull, 0xF9FD66AF8509B6C3ull, 0x4B7555797DC86C67ull };
	struct TestNative { const char* name; uint64_t hash; TK kind; float f; };
	const TestNative kTests[] = {
		{ "Infinite ammo (candidate)",        0x0C193C41D7E53FD3ull, TK::PedAmmo,      0 },
		{ "Proof flag on me",                 0xCF6A2BCFB8CA6797ull, TK::PedBool,      0 },
		{ "Revive / reset health",            0x38FC39F2C9AEC500ull, TK::PedVoid,      0 },
		{ "Last car: forward speed 30",       0xD264EE6C33562751ull, TK::VehFloat,     30.0f },
	};
	const int kTestCount = (int)(sizeof(kTests) / sizeof(kTests[0]));

	NativeInvoker::Ref PlayerRef();

	NativeInvoker::Vec3 MyCoords(const NativeInvoker::Ref& me)
	{
		NativeInvoker::Call c(0x6C660BB25792A0F9ull); c.Arg(me).Arg(true).Run();
		return c.Get<NativeInvoker::Vec3>();
	}

	float MyHeading(const NativeInvoker::Ref& me)
	{
		NativeInvoker::Call h(0x91D0AAF83DCF226Aull); h.Arg(me).Run();
		return h.Get<float>();
	}

	void RunTestNow(int i, bool on)
	{
		if (i < 0 || i >= kTestCount) return;
		const TestNative& t = kTests[i];
		NativeInvoker::Ref me = PlayerRef();
		NativeInvoker::Call c(t.hash);
		switch (t.kind) {
		case TK::PedBool:   c.Arg(me).Arg(on).Run(); break;
		case TK::PedFloat:  c.Arg(me).Arg(t.f).Run(); break;
		case TK::PedFlag:   c.Arg(me).Arg((int)t.f).Arg(on).Run(); break;
		case TK::PedVelUp:  { NativeInvoker::Vec3 v{0, 0, t.f, 0}; c.Arg(me).Arg(v).Run(); break; }
		case TK::PedCoordsUp: { NativeInvoker::Vec3 p = MyCoords(me); p.z += t.f; c.Arg(me).Arg(p).Arg(false).Arg(false).Run(); break; }
		case TK::PedTurn:   { float h = MyHeading(me) + t.f; if (h >= 360.0f) h -= 360.0f; c.Arg(me).Arg(h).Run(); break; }
		case TK::PedSpeedLog:
			c.Arg(me).Run();
			Log("Gta6: test speed %.2f heading %.1f", c.Get<float>(), MyHeading(me));
			return;
		case TK::ExplodeNear: {
			NativeInvoker::Vec3 p = MyCoords(me);
			float h = MyHeading(me) * 0.0174533f;
			p.x += -__builtin_sinf(h) * t.f; p.y += __builtin_cosf(h) * t.f;
			c.Arg(me).Arg(p).Arg(2).Arg(1.0f).Arg(true).Arg(false).Arg(1.0f).Run();
			break;
		}
		case TK::ClockDate: c.Arg(1).Arg(0).Arg(2027).Run(); break;
		case TK::PedVisible: c.Arg(me).Arg(!on).Arg(false).Run(); break;
		case TK::PedOutline: { NativeInvoker::Vec3 col{1, 0, 0, 0}; c.Arg(me).Arg(on).Arg(col).Run(); break; }
		case TK::PedAmmo:    c.Arg(me).Arg(0).Arg(on).Run(); break;
		case TK::PedVoid:    c.Arg(me).Run(); break;
		case TK::Density:    g_densityZero.store(on); break;
		default: {
			if (!g_lastVehRef.Valid()) { Log("Gta6: test '%s': no last vehicle yet (sit in one first)", t.name); return; }
			const NativeInvoker::Ref& v = g_lastVehRef;
			if (t.kind == TK::VehBool) c.Arg(v).Arg(on).Run();
			else if (t.kind == TK::VehFloat) c.Arg(v).Arg(t.f).Run();
			else if (t.kind == TK::VehEngine) c.Arg(v).Arg(true).Arg(true).Arg(false).Run();
			else if (t.kind == TK::VehUpright) { NativeInvoker::Vec3 r{0, 0, 0, 0}; c.Arg(v).Arg(r).Arg(2).Arg(true).Run(); }
			else if (t.kind == TK::VehSpin) { NativeInvoker::Vec3 w{0, 0, t.f, 0}; c.Arg(v).Arg(w).Run(); }
			else if (t.kind == TK::VehCollision) c.Arg(v).Arg(!on).Arg(true).Run();
			else if (t.kind == TK::VehVisible) c.Arg(v).Arg(!on).Arg(false).Run();
			else if (t.kind == TK::VehForceUp) {
				NativeInvoker::Vec3 force{0, 0, t.f, 0}, off{0, 0, 0, 0};
				c.Arg(v).Arg(1).Arg(force).Arg(off).Arg(0).Arg(false).Arg(false).Arg(true).Arg(false).Arg(true).Run();
			} else c.Arg(v).Run();
			break;
		}
		}
		Log("Gta6: test '%s' (%016llx) on=%d", t.name, (unsigned long long)t.hash, (int)on);
	}

	struct Token { const char* name; uint32_t hash; };
	const Token kTokens[] = {
		{ "Paint: red",              0x642399F6 }, { "Paint: black",          0xA59DCC59 },
		{ "Paint: pure black",       0x33AF81DE }, { "Paint: white",          0x36661F50 },
		{ "Paint: off white",        0x9BC10D6C }, { "Paint: lead grey",      0x282765CC },
		{ "Paint: dark blue",        0xAAEE0F3C }, { "Paint: steel blue",     0x66353FAB },
		{ "Paint: maui blue",        0x9458637F }, { "Paint: blue silver",    0xE864738C },
		{ "Paint: desert red",       0x21F2181C }, { "Paint: gold orange",    0x731C4477 },
		{ "Paint: race yellow",      0x11C1FE8F }, { "Paint: slime green",    0xE52F64D9 },
		{ "Paint 2: fire orange",    0x6691E199 }, { "Paint 2: jungle green", 0xEE16B83A },
		{ "Paint 2: nautical blue",  0xDE096183 },
		{ "Neon: blue",              0x3AE60A65 }, { "Neon: green",           0x0049D949 },
		{ "Neon: pink",              0xE26D0DF2 }, { "Neon: white",           0xE7EF6242 },
		{ "Window tint: blackout",   0x141E86FF },
		{ "Styling: race",           0x9432707C }, { "Styling: street",       0xB33293E9 },
		{ "Styling: high end",       0x4B0FEBCB }, { "Styling: muscle",       0x5DA26FB6 },
		{ "Styling: lowrider",       0x3F1CF2BE }, { "Styling: donk",         0x12056C74 },
		{ "Styling: hot rod",        0x213842E0 }, { "Styling: offroad",      0x1EB5D5B1 },
		{ "Styling: retro",          0x88EBDFA6 }, { "Styling: vinyl",        0xEDB6AEEF },
	};
	const int kTokenCount = (int)(sizeof(kTokens) / sizeof(kTokens[0]));

	NativeInvoker::Ref CarRef()
	{
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (veh) { NativeInvoker::Ref r = RefOf(veh); if (r.Valid()) return r; }
		return g_lastVehRef;
	}

	bool LookReady(uint8_t* veh, const char* what);
	uint64_t g_lastLookChangeMs = 0;
	void CustomToken(int i, bool add)
	{
		if (i < 0 || i >= kTokenCount) return;
		NativeInvoker::Ref car = CarRef();
		if (!car.Valid()) { Log("Gta6: customs: no car (sit in one first)"); return; }
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (veh && !LookReady(veh, "paint")) return;
		g_lastLookChangeMs = NowMs();
		Log("Gta6: customs %s %08X: calling recipe native", add ? "add" : "remove", kTokens[i].hash);
		NativeInvoker::Call ok(0x2A3EF9B7C56C783Aull); ok.Arg(car).Arg((int)kTokens[i].hash).Run();
		NativeInvoker::Call c(add ? 0xF8D9720AB9633C40ull : 0xBAF45734DD937C4Eull);
		c.Arg(car).Arg((int)kTokens[i].hash).Run();
		Log("Gta6: customs %s '%s' %08X (car accepts: %d)", add ? "add" : "remove", kTokens[i].name, kTokens[i].hash, ok.Get<int>() & 1);
	}

	void CustomCommit()
	{
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (!veh) { Log("Gta6: customs commit: not in a car"); return; }
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		uint8_t* c30 = Fn<uint8_t* (*)(uint32_t)>(0x69CB50)(*(uint32_t*)(veh + 0x9C));
		int pending = -1;
		if (c30 && Readable((uint64_t)c30, 0x300)) {
			uint8_t* pl = *(uint8_t**)(c30 + 0x288);
			if (pl && Readable((uint64_t)pl, 0x10)) pending = (int)*(uint32_t*)(pl + 0xC);
			Fn<void (*)(uint8_t*, int, int)>(0x2118890)(c30, 0, 0);
		}
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
		Log("Gta6: customs commit c30=%p pending=%d", c30, pending);
	}

	const uint64_t kLookCooldownMs = 2500;
	char g_carStatus[64] = "";

	void CarStatus(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
	void CarStatus(const char* fmt, ...)
	{
		va_list a; va_start(a, fmt); vsnprintf(g_carStatus, sizeof(g_carStatus), fmt, a); va_end(a);
		Log("Gta6: car look: %s", g_carStatus);
	}

	int PendingCount(uint8_t* c30, uint32_t off)
	{
		uint8_t* pl = *(uint8_t**)(c30 + off);
		return pl && Readable((uint64_t)pl, 0x10) ? (int)*(uint32_t*)(pl + 0xC) : 0;
	}

	bool LookReady(uint8_t* veh, const char* what)
	{
		uint64_t now = NowMs();
		if (g_lastLookChangeMs && now - g_lastLookChangeMs < kLookCooldownMs) {
			CarStatus("wait... (%s ignored, %llu ms cooldown left)", what, (unsigned long long)(kLookCooldownMs - (now - g_lastLookChangeMs)));
			return false;
		}
		uint32_t vh = *(uint32_t*)(veh + 0x9C);
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		uint8_t* c30 = Fn<uint8_t* (*)(uint32_t)>(0x69CB50)(vh);
		uint8_t* c13 = Fn<uint8_t* (*)(uint32_t)>(0x22430)(vh);
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
		if (!c30 || !Readable((uint64_t)c30, 0x300)) { CarStatus("no look component on this car"); return false; }
		uint32_t b1 = *(uint32_t*)(c30 + 0x2D8), b2 = *(uint32_t*)(c30 + 0x2DC);
		int pa = PendingCount(c30, 0x288), pr = PendingCount(c30, 0x290);
		bool c13busy = c13 && Readable((uint64_t)c13, 0x680) && (c13[0x678] & 1);
		if (b1 || b2 || pa || pr || c13busy) {
			CarStatus("wait... car still changing (busy %u/%u, pending %d/%d%s)", b1, b2, pa, pr, c13busy ? ", streaming" : "");
			return false;
		}
		return true;
	}

	int g_presetNext = 0;
	void CustomPresetNext()
	{
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (!veh) { Log("Gta6: preset: not in a car"); return; }
		uint8_t* db = *(uint8_t**)(g_base + 0xCC65208);
		uint8_t* blob = *(uint8_t**)(g_base + 0xE67DAC0);
		uint8_t* arch = *(uint8_t**)(veh + 0x20);
		if (!db || !blob || !arch || !Readable((uint64_t)db, 0x20) || !Readable((uint64_t)arch, 0x68)) { Log("Gta6: preset: db not ready"); return; }
		uint64_t set = *(uint64_t*)(arch + 0x60);
		uint32_t n = *(uint32_t*)(db + 0x14);
		uint32_t* offs = *(uint32_t**)(db + 0x18);
		if (!offs || n > 200000 || !Readable((uint64_t)offs, 4ull * n)) { Log("Gta6: preset: bad table n=%u", n); return; }
		uint32_t mine[64]; int m = 0;
		for (uint32_t i = 0; i < n && m < 64; i++) {
			if (!offs[i]) continue;
			uint8_t* rec = blob + offs[i];
			if (!Readable((uint64_t)rec, 0x30) || rec[0x19] != 1 || *(uint64_t*)(rec + 0x28) != set) continue;
			mine[m++] = *(uint32_t*)(rec + 0x1C);
		}
		if (!m) { CarStatus("no presets for this car"); return; }
		if (!LookReady(veh, "preset")) return;
		if (g_presetNext >= m) g_presetNext = 0;
		uint32_t preset = mine[g_presetNext];
		NativeInvoker::Ref ref = RefOf(veh);
		if (!ref.Valid()) { CarStatus("preset: no car ref"); return; }
		Log("Gta6: preset %d/%d -> %08X: calling SET_VEHICLE_PRESET 6641A3E95C5A9BCF", g_presetNext + 1, m, preset);
		g_presetNext++;
		g_lastLookChangeMs = NowMs();
		NativeInvoker::Call p(0x6641A3E95C5A9BCFull); p.Arg(ref).Arg((int)preset).Run();
		CarStatus("preset %d/%d applied (%08X)", g_presetNext, m, preset);
	}

	struct CarOpt { uint32_t hash, cat; uint8_t own; };
	const int kMaxCarOpts = 4096, kMaxCarGroups = 320, kMaxPerGroup = 48;
	struct CarGroup { uint32_t slot; uint16_t first, count; uint8_t own; char name[32]; };
	CarGroup g_carGroups[kMaxCarGroups];
	std::atomic<int> g_carGroupCount{0};
	CarOpt g_carOpts[kMaxCarOpts];
	std::atomic<int> g_carTokenCount{0};
	bool g_carApplied[kMaxCarOpts];
	char (*g_carOptLabel)[40] = nullptr;
	uint8_t* g_carOptsVeh = nullptr;
	uint64_t g_carAppliedMs = 0;
	uint32_t* g_lookSorted = nullptr;

	const char* TokenNameOf(uint32_t h)
	{
		int lo = 0, hi = kVehicleTokenCount - 1;
		while (lo <= hi) {
			int mid = (lo + hi) / 2;
			if (kVehicleTokens[mid].hash == h) return kVehicleTokens[mid].name;
			if (kVehicleTokens[mid].hash < h) lo = mid + 1; else hi = mid - 1;
		}
		return nullptr;
	}

	uint8_t* FindDbRecord(uint64_t dbAddr, uint32_t hash)
	{
		uint8_t* db = *(uint8_t**)(g_base + dbAddr);
		uint8_t* blob = *(uint8_t**)(g_base + 0xE67DAC0);
		if (!db || !blob || !Readable((uint64_t)db, 0x20)) return nullptr;
		uint32_t n = *(uint32_t*)(db + 0x14);
		uint32_t* offs = *(uint32_t**)(db + 0x18);
		if (!offs || n > 200000 || !Readable((uint64_t)offs, 4ull * n)) return nullptr;

		SceKernelVirtualQueryInfo info;
		if (sceKernelVirtualQuery((void*)blob, 0, &info, sizeof(info)) < 0 || !info.isCommitted || !(info.protection & SCE_KERNEL_PROT_CPU_READ)) return nullptr;
		uint64_t lo = (uint64_t)info.start, hi = (uint64_t)info.end;
		for (uint32_t i = 0; i < n; i++) {
			if (!offs[i]) continue;
			uint8_t* rec = blob + offs[i];
			if ((uint64_t)rec < lo || (uint64_t)rec + 0x20 > hi) continue;
			if (rec[0x19] == 1 && *(uint32_t*)(rec + 0x1C) == hash) return rec;
		}
		return nullptr;
	}

	bool SortedHas(const uint32_t* a, int n, uint32_t h)
	{
		int lo = 0, hi = n - 1;
		while (lo <= hi) { int mid = (lo + hi) / 2; if (a[mid] == h) return true; if (a[mid] < h) lo = mid + 1; else hi = mid - 1; }
		return false;
	}

	void SortU32(uint32_t* a, int n)
	{
		for (int gap = n / 2; gap > 0; gap /= 2)
			for (int i = gap; i < n; i++) { uint32_t t = a[i]; int j = i; for (; j >= gap && a[j - gap] > t; j -= gap) a[j] = a[j - gap]; a[j] = t; }
	}

	struct AppliedRaw { uint32_t hash, slot; };
	AppliedRaw g_appliedRaw[128]; std::atomic<int> g_appliedRawN{0};

	std::atomic<uint64_t> g_carOptsActiveMs{0};
	uint16_t g_optByHash[kMaxCarOpts];
	int g_optByHashN = 0;
	void BuildOptIndex()
	{
		int n = g_carTokenCount.load();
		for (int i = 0; i < n; i++) g_optByHash[i] = (uint16_t)i;
		for (int gap = n / 2; gap > 0; gap /= 2)
			for (int i = gap; i < n; i++) {
				uint16_t t = g_optByHash[i]; int j = i;
				for (; j >= gap && g_carOpts[g_optByHash[j - gap]].hash > g_carOpts[t].hash; j -= gap) g_optByHash[j] = g_optByHash[j - gap];
				g_optByHash[j] = t;
			}
		g_optByHashN = n;
	}
	void MarkApplied(uint32_t h)
	{
		int lo = 0, hi = g_optByHashN - 1, first = -1;
		while (lo <= hi) {
			int mid = (lo + hi) / 2;
			if (g_carOpts[g_optByHash[mid]].hash >= h) { if (g_carOpts[g_optByHash[mid]].hash == h) first = mid; hi = mid - 1; }
			else lo = mid + 1;
		}
		for (int i = first; i >= 0 && i < g_optByHashN && g_carOpts[g_optByHash[i]].hash == h; i++) g_carApplied[g_optByHash[i]] = true;
	}
	struct ApRgn { uint64_t lo, hi; };
	ApRgn g_apRgn[8]; int g_apRgnN = 0, g_apRgnNext = 0; uint64_t g_apRgnMs = 0;
	uint8_t* g_apC30 = nullptr; uint64_t g_apSig = 0;
	bool ApOk(const uint8_t* p, uint64_t len, int& budget)
	{
		uint64_t a = (uint64_t)p;
		for (int i = 0; i < g_apRgnN; i++) if (a >= g_apRgn[i].lo && a + len <= g_apRgn[i].hi) return true;
		if (budget <= 0) return false;
		budget--;
		SceKernelVirtualQueryInfo info;
		if (sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) < 0 || !info.isCommitted || !(info.protection & SCE_KERNEL_PROT_CPU_READ)) return false;
		uint64_t lo = (uint64_t)info.start, hi = (uint64_t)info.end;
		int k = g_apRgnN < 8 ? g_apRgnN++ : (g_apRgnNext++ & 7);
		g_apRgn[k] = { lo, hi };
		return a >= lo && a + len <= hi;
	}
	void ClearApplied()
	{
		int n = g_carTokenCount.load();
		for (int i = 0; i < n; i++) g_carApplied[i] = false;
		g_appliedRawN.store(0);
		g_apSig = 0;
	}
	void ReadApplied(uint8_t* veh, bool force)
	{
		if (!veh) { ClearApplied(); return; }
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		uint8_t* c30 = Fn<uint8_t* (*)(uint32_t)>(0x69CB50)(*(uint32_t*)(veh + 0x9C));
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
		if (!c30) { ClearApplied(); return; }
		uint64_t now = NowMs();
		if (c30 != g_apC30 || now - g_apRgnMs > 5000) { g_apRgnN = 0; g_apRgnMs = now; g_apC30 = c30; force = true; }
		int budget = 16;
		if (!ApOk(c30, 0x310, budget)) { ClearApplied(); return; }
		uint32_t na = *(uint32_t*)(c30 + 0x304);
		uint8_t** ar = *(uint8_t***)(c30 + 0x308);
		if (!ar || na > 256 || !ApOk((const uint8_t*)ar, 8ull * na, budget)) { ClearApplied(); return; }
		uint64_t sig = 0x9E3779B97F4A7C15ull ^ ((uint64_t)na << 48) ^ (uint64_t)ar;
		for (uint32_t k = 0; k < na; k++) { sig ^= (uint64_t)ar[k]; sig *= 0x100000001B3ull; }
		if (!sig) sig = 1;
		if (!force && sig == g_apSig) return;
		int n = g_carTokenCount.load();
		for (int i = 0; i < n; i++) g_carApplied[i] = false;
		bool complete = true;
		int raw = 0;
		for (uint32_t k = 0; k < na; k++) {
			uint8_t* R = ar[k];
			if (!R) continue;
			if (!ApOk(R, 0x20, budget)) { complete = false; continue; }
			uint32_t h = *(uint32_t*)(R + 0x1C);
			MarkApplied(h);
			uint8_t* obj = *(uint8_t**)(R + 0x10);
			if (raw < 128 && obj) {
				if (ApOk(obj, 0x10, budget)) g_appliedRaw[raw++] = { h, *(uint32_t*)(obj + 0xC) };
				else complete = false;
			}
		}
		g_appliedRawN.store(raw);
		g_apSig = complete ? sig : 0;
	}

	struct Rgn { uint64_t lo, hi; };
	Rgn g_objRgn[8]; int g_objRgnN = 0, g_objRgnQ = 0;
	bool ObjOk(const uint8_t* p, uint64_t len)
	{
		uint64_t a = (uint64_t)p;
		for (int i = 0; i < g_objRgnN; i++) if (a >= g_objRgn[i].lo && a + len <= g_objRgn[i].hi) return true;
		if (g_objRgnQ >= 128) return false;
		g_objRgnQ++;
		SceKernelVirtualQueryInfo info;

		if (sceKernelVirtualQuery((void*)p, 0, &info, sizeof(info)) < 0 || !(info.protection & SCE_KERNEL_PROT_CPU_READ)) return false;
		uint64_t lo = (uint64_t)info.start, hi = (uint64_t)info.end;
		int k = 0;
		for (; k < g_objRgnN; k++) if (g_objRgn[k].hi == hi) { if (lo < g_objRgn[k].lo) g_objRgn[k].lo = lo; break; }
		if (k == g_objRgnN) { if (g_objRgnN >= 8) k = 7; else g_objRgnN++; g_objRgn[k] = { lo, hi }; }
		return a >= lo && a + len <= hi;
	}
	const ModSlotName* SlotNameOf(uint32_t h)
	{
		int lo = 0, hi = kModSlotNameCount - 1;
		while (lo <= hi) { int m = (lo + hi) / 2; if (kModSlotNames[m].hash == h) return &kModSlotNames[m]; if (kModSlotNames[m].hash < h) lo = m + 1; else hi = m - 1; }
		return nullptr;
	}
	const char* ModNameOf(uint32_t h)
	{
		int lo = 0, hi = kModNameCount - 1;
		while (lo <= hi) { int m = (lo + hi) / 2; if (kModNames[m].hash == h) return kModNames[m].name; if (kModNames[m].hash < h) lo = m + 1; else hi = m - 1; }
		return nullptr;
	}
	void SlotDisplay(uint32_t slot, char* out, int cap)
	{
		const ModSlotName* s = SlotNameOf(slot);
		if (s && s->label[0] && strcmp(s->label, "Style") != 0) { snprintf(out, cap, "%s", s->label); return; }
		if (s && s->token[0]) {
			int o = 0; bool up = true;
			for (const char* c = s->token; *c && o < cap - 1; c++) { char ch = *c == '_' ? ' ' : *c; out[o++] = up && ch >= 'a' && ch <= 'z' ? ch - 32 : ch; up = ch == ' '; }
			out[o] = 0; return;
		}
		snprintf(out, cap, "Slot %08X", slot);
	}

	bool SlotHidden(uint32_t slot, bool own)
	{
		const ModSlotName* s = SlotNameOf(slot);
		if (!s || !s->token[0]) return false;
		const char* t = s->token;
		if (!strcmp(t, "chassis") || !strcmp(t, "chassis_damage")) return true;
		if (own) return false;
		if (!strncmp(t, "wear_", 5) || !strncmp(t, "propset_", 8) || (!strncmp(t, "manufacturer_", 13) && strcmp(t, "manufacturer_paint"))) return true;
		static const char* kHide[] = { "cargo", "dirt", "sfx", "handling", "weight", "tracker", "rental", "taxi_ads_disable_slots", "stickers_damage" };
		for (const char* h : kHide) if (!strcmp(t, h)) return true;
		return false;
	}
	CarOpt* s_allOpts = nullptr;
	std::atomic<int> s_allCount{0};
	uint32_t s_ownSorted[4096];

	bool EnsureCarBuffers()
	{
		if (s_allOpts && g_lookSorted && g_carOptLabel) return true;
		if (!s_allOpts) s_allOpts = (CarOpt*)calloc(32768, sizeof(CarOpt));
		if (!g_lookSorted) g_lookSorted = (uint32_t*)calloc(32768, sizeof(uint32_t));
		if (!g_carOptLabel) g_carOptLabel = (char (*)[40])calloc(kMaxCarOpts, 40);
		bool ok = s_allOpts && g_lookSorted && g_carOptLabel;
		Log("Gta6: mod shop buffers %s", ok ? "allocated" : "could not be allocated (out of memory)");
		return ok;
	}

	uint8_t* g_vehSeen = nullptr;
	uint64_t g_vehSeenMs = 0;
	bool g_carLoadPending = false;
	uint8_t* g_carLoadTriedVeh = nullptr;
	uint32_t g_carLoadTriedHandle = 0;
	void LoadCarTokens(bool automatic = false)
	{

		if (automatic && g_carLoadTriedVeh) {
			uint8_t* cur = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
			if (cur == g_carLoadTriedVeh && Readable((uint64_t)cur, 0xA0) && *(uint32_t*)(cur + 0x9C) == g_carLoadTriedHandle) return;
		}
		if (!EnsureCarBuffers()) { CarStatus("not enough memory for the mod shop"); return; }
		g_carTokenCount.store(0);
		g_carOptsVeh = nullptr;
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		Log("Gta6: car options: load, car %p", veh);
		if (!veh || !Readable((uint64_t)veh, 0xA0)) { CarStatus("not in a car"); return; }

		if (veh != g_vehSeen || NowMs() - g_vehSeenMs < 1500) {
			g_carLoadPending = true;
			CarStatus("getting in... loading options in a moment");
			Log("Gta6: car options: car not settled yet, will retry");
			return;
		}
		g_carLoadPending = false;
		g_carLoadTriedVeh = veh;
		g_carLoadTriedHandle = *(uint32_t*)(veh + 0x9C);
		Log("Gta6: car options: seated, reading look component (handle %08x)", *(uint32_t*)(veh + 0x9C));
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		uint8_t* c30 = Fn<uint8_t* (*)(uint32_t)>(0x69CB50)(*(uint32_t*)(veh + 0x9C));
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
		Log("Gta6: car options: look component %p", c30);
		if (!c30 || !Readable((uint64_t)c30, 0x300)) { CarStatus("no look component"); return; }
		uint32_t look = *(uint32_t*)(c30 + 0x2E0);
		Log("Gta6: car options: finding look-set %08X", look);
		uint8_t* rec = FindDbRecord(0xDCECDD8, look);
		if (!rec) { CarStatus("look-set %08X not found", look); return; }

		struct { uint32_t cap, count; uint32_t* p; uint64_t spare[30]; } L = {};
		Log("Gta6: car options: expanding look-set %08X (0x55EA450)", look);
		Fn<void (*)(uint8_t*, void*)>(0x55EA450)(rec, &L);
		int nl = 0;
		if (L.p && L.count && L.count < 1000000 && Readable((uint64_t)L.p, 4ull * L.count))
			for (uint32_t i = 0; i < L.count && nl < 32768; i++) g_lookSorted[nl++] = L.p[i];
		Log("Gta6: car options: look-set expanded, %u entries", L.count);

		SortU32(g_lookSorted, nl);
		Log("Gta6: car options: sorted %d, walking recipe DB", nl);

		uint8_t* db = *(uint8_t**)(g_base + 0xCC65280);
		uint8_t* blob = *(uint8_t**)(g_base + 0xE67DAC0);
		if (!db || !blob || !Readable((uint64_t)db, 0x20)) { CarStatus("recipe DB not ready"); return; }
		uint32_t n = *(uint32_t*)(db + 0x14);
		uint32_t* offs = *(uint32_t**)(db + 0x18);
		if (!offs || n > 400000 || !Readable((uint64_t)offs, 4ull * n)) { CarStatus("recipe DB bad (n=%u)", n); return; }

		uint64_t rlo = 0, rhi = 0;
		{
			SceKernelVirtualQueryInfo info;
			if (sceKernelVirtualQuery((void*)blob, 0, &info, sizeof(info)) < 0 || !info.isCommitted || !(info.protection & SCE_KERNEL_PROT_CPU_READ)) {
				CarStatus("recipe data not readable"); return;
			}
			rlo = (uint64_t)info.start; rhi = (uint64_t)info.end;
		}
		auto ok = [&](const uint8_t* a, uint64_t len) -> bool {
			uint64_t x = (uint64_t)a;
			return x >= rlo && x + len <= rhi;
		};
		if (n > 200000) n = 200000;

		g_objRgnN = 0; g_objRgnQ = 0;
		uint8_t* lobj = *(uint8_t**)(rec + 0x10);
		uint32_t nOwn = 0; uint32_t* own = nullptr;
		Log("Gta6: car options: look-set rec %p obj %p", rec, lobj);
		if (lobj && ObjOk(lobj, 0xD0)) { nOwn = *(uint32_t*)(lobj + 0x2C); own = *(uint32_t**)(lobj + 0x30); }
		if (!own || nOwn > 4096 || !ObjOk((uint8_t*)own, 4ull * nOwn)) { own = nullptr; nOwn = 0; }
		for (uint32_t i = 0; i < nOwn; i++) s_ownSorted[i] = own[i];
		SortU32(s_ownSorted, (int)nOwn);
		int na = 0, loaded = 0, matched = 0;
		for (uint32_t i = 0; i < n && na < 32768; i++) {
			if (!offs[i]) continue;
			uint8_t* r = blob + offs[i];
			if (!ok(r, 0x20) || r[0x19] != 1) continue;
			loaded++;
			uint32_t h = *(uint32_t*)(r + 0x1C);
			if (!SortedHas(g_lookSorted, nl, h)) continue;
			matched++;
			uint8_t* obj = *(uint8_t**)(r + 0x10);
			if (matched <= 4) {
				SceKernelVirtualQueryInfo qi; memset(&qi, 0, sizeof(qi));
				int qr = obj ? sceKernelVirtualQuery((void*)obj, 0, &qi, sizeof(qi)) : -1;
				Log("Gta6: car options: rec %p hash %08X obj %p query %d [%p-%p] prot %x committed %d name '%s'", r, h, obj, qr,
					qi.start, qi.end, qi.protection, qi.isCommitted, qi.name);
			}
			uint32_t slot = obj && ObjOk(obj, 0x48) ? *(uint32_t*)(obj + 0xC) : 0;
			uint8_t isOwn = SortedHas(s_ownSorted, (int)nOwn, h) ? 1 : 0;
			if (SlotHidden(slot, isOwn)) continue;
			s_allOpts[na++] = { h, slot, isOwn };
		}
		Log("Gta6: car options: DB walked, %d loaded, %d accepted, %d shown candidates, own list %u, %d region queries", loaded, matched, na, nOwn, g_objRgnQ);
		s_allCount.store(0);

		auto less = [](const CarOpt& a, const CarOpt& b) { if (a.own != b.own) return a.own > b.own; if (a.cat != b.cat) return a.cat < b.cat; return a.hash < b.hash; };
		for (int gap = na / 2; gap > 0; gap /= 2)
			for (int i = gap; i < na; i++) { CarOpt t = s_allOpts[i]; int jj = i; for (; jj >= gap && less(t, s_allOpts[jj - gap]); jj -= gap) s_allOpts[jj] = s_allOpts[jj - gap]; s_allOpts[jj] = t; }
		int total = 0, ng = 0, nn = 0;
		for (int i = 0; i < na && ng < kMaxCarGroups && total < kMaxCarOpts; ) {
			int jj = i; while (jj < na && s_allOpts[jj].cat == s_allOpts[i].cat && s_allOpts[jj].own == s_allOpts[i].own) jj++;
			CarGroup& g = g_carGroups[ng++];
			g.slot = s_allOpts[i].cat; g.own = s_allOpts[i].own; g.first = (uint16_t)total;
			int take = jj - i; if (take > kMaxPerGroup) take = kMaxPerGroup; if (take > kMaxCarOpts - total) take = kMaxCarOpts - total;
			char sd[32]; SlotDisplay(g.slot, sd, sizeof(sd));
			snprintf(g.name, sizeof(g.name), "%s%s", g.own ? "" : "* ", sd);
			for (int k = 0; k < take; k++) {
				g_carOpts[total] = s_allOpts[i + k];
				const char* mn = ModNameOf(s_allOpts[i + k].hash);
				if (mn) { snprintf(g_carOptLabel[total], 40, "%s", mn); nn++; }
				else snprintf(g_carOptLabel[total], 40, "%s %d", sd, k + 1);
				total++;
			}
			g.count = (uint16_t)take;
			Log("  group %08X %-24s %s %d of %d", g.slot, g.name, g.own ? "own" : "shared", take, jj - i);
			i = jj;
		}
		g_carGroupCount.store(ng);
		g_carTokenCount.store(total);
		s_allCount.store(na);
		g_carOptsVeh = veh;
		BuildOptIndex();
		Log("Gta6: car options: reading what's on the car");
		g_apC30 = nullptr;
		ReadApplied(veh, true);
		Log("Gta6: car options: done");
		g_carAppliedMs = NowMs();
		CarStatus("%d groups, %d options (%d named)", ng, total, nn);
		Log("Gta6: car options: look-set %08X -> %u accepted hashes, recipe DB %u records (%d loaded), %d accepted+loaded, %d groups, kept %d (%d named)",
			look, L.count, n, loaded, matched, ng, total, nn);
		for (int i = 0; i < total && i < 24; i++) {
			const char* nm = TokenNameOf(g_carOpts[i].hash);
			Log("  option %08X cat %08X %s%s", g_carOpts[i].hash, g_carOpts[i].cat, nm ? nm : "?", g_carApplied[i] ? " [on]" : "");
		}
	}

	void StepMaxUpgrade(uint64_t now);
	extern int g_maxCount, g_maxNext;
	void StepCarOptions(uint64_t now)
	{
		StepMaxUpgrade(now);
		{
			uint8_t* cur = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
			if (cur != g_vehSeen) { g_vehSeen = cur; g_vehSeenMs = now; }
			if (g_carLoadPending && cur && now - g_vehSeenMs >= 1500) LoadCarTokens();
			if (!cur) g_carLoadPending = false;
		}
		if (!g_carTokenCount.load()) return;
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (!veh) return;
		if (veh != g_carOptsVeh) { g_carTokenCount.store(0); g_carOptsVeh = nullptr; CarStatus("new car: reload the options"); return; }

		bool needed = now - g_carOptsActiveMs.load() < 1000 || g_maxNext < g_maxCount;
		if (!needed || now - g_carAppliedMs < 500) return;
		g_carAppliedMs = now;
		ReadApplied(veh, false);
	}

	void ApplyCarToken(int i, bool add);

	int g_maxQueue[64]; int g_maxCount = 0, g_maxNext = 0; uint64_t g_maxTryMs = 0;
	bool PerformanceSlot(uint32_t slot)
	{
		const ModSlotName* s = SlotNameOf(slot);
		if (!s) return false;
		static const char* kTok[] = { "engine", "transmission", "brakes", "suspension", "suspension_front", "suspension_rear",
			"tyre_armour", "turbo", "armour", "armor" };
		for (const char* t : kTok) if (!strcmp(s->token, t)) return true;
		return !strcmp(s->label, "Full Engine") || !strcmp(s->label, "Transmission") || !strcmp(s->label, "Suspension Kits");
	}
	int TrailingNumber(const char* n)
	{
		if (!n) return -1;
		const char* e = n + strlen(n);
		const char* p = e;
		while (p > n && p[-1] >= '0' && p[-1] <= '9') p--;
		if (p == e) return -1;
		int v = 0; for (; p < e; p++) v = v * 10 + (*p - '0');
		return v;
	}
	bool BodySlotSkip(const CarGroup& G)
	{
		static const char* kSkip[] = { "Propset", "Sfx", "Radio", "Plate", "Extras", "Accessories", "Tow Hook", "Drag Chute", "Wheelie Bar", "Slot " };
		for (const char* k : kSkip) if (strstr(G.name, k)) return true;
		return false;
	}
	void StartMaxUpgrade(bool everything)
	{
		g_maxCount = g_maxNext = 0;
		int ng = g_carGroupCount.load();
		for (int g = 0; g < ng && g_maxCount < 64; g++) {
			const CarGroup& G = g_carGroups[g];
			bool want = PerformanceSlot(G.slot) || (everything && G.own && !BodySlotSkip(G));
			if (!want || !G.count) continue;
			int best = G.first + G.count - 1, bestNum = -1;
			for (int k = 0; k < G.count; k++) {
				int n = TrailingNumber(ModNameOf(g_carOpts[G.first + k].hash));
				if (n > bestNum) { bestNum = n; best = G.first + k; }
			}
			if (g_carApplied[best]) { Log("Gta6: max upgrade: %s already on", G.name); continue; }
			g_maxQueue[g_maxCount++] = best;
			Log("Gta6: max upgrade: %s -> option %d %08X (%s)", G.name, best, g_carOpts[best].hash, bestNum >= 0 ? "highest number" : "last in group");
		}
		CarStatus(g_maxCount ? "max upgrade: fitting %d parts..." : "max upgrade: nothing to fit (no performance parts / all on)", g_maxCount);
		g_maxTryMs = 0;
	}
	void StepMaxUpgrade(uint64_t now)
	{
		if (g_maxNext >= g_maxCount || now - g_maxTryMs < 400) return;
		g_maxTryMs = now;
		uint64_t before = g_lastLookChangeMs;
		ApplyCarToken(g_maxQueue[g_maxNext], true);
		if (g_lastLookChangeMs != before) {
			g_maxNext++;
			if (g_maxNext >= g_maxCount) CarStatus("max upgrade: %d parts fitted", g_maxCount);
			else CarStatus("max upgrade: %d / %d...", g_maxNext, g_maxCount);
		}
	}

	void ApplyCarHash(uint32_t hash, bool add)
	{
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (!veh || veh != g_carOptsVeh) { CarStatus("option: not in the car the list was read from"); return; }
		if (!LookReady(veh, add ? "add" : "remove")) return;
		NativeInvoker::Ref car = RefOf(veh);
		if (!car.Valid()) { CarStatus("option: no car ref"); return; }
		const char* nm = TokenNameOf(hash);
		if (!nm) nm = ModNameOf(hash);
		Log("Gta6: car option (by hash) %s %08X %s", add ? "add" : "remove", hash, nm ? nm : "?");
		g_lastLookChangeMs = NowMs();
		NativeInvoker::Call c(add ? 0xF8D9720AB9633C40ull : 0xBAF45734DD937C4Eull);
		c.Arg(car).Arg((int)hash).Run();
		CarStatus("%s %s", add ? "added" : "removed", nm ? nm : "option");
	}
	void ApplyCarToken(int i, bool add)
	{
		if (i < 0 || i >= g_carTokenCount.load()) return;
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (!veh || veh != g_carOptsVeh) { CarStatus("option: not in the car the list was read from"); return; }
		if (!LookReady(veh, add ? "add" : "remove")) return;
		NativeInvoker::Ref car = RefOf(veh);
		if (!car.Valid()) { CarStatus("option: no car ref"); return; }
		const char* nm = TokenNameOf(g_carOpts[i].hash);
		Log("Gta6: car option %s %08X %s: calling %s", add ? "add" : "remove", g_carOpts[i].hash, nm ? nm : "?",
			add ? "ADD_VEHICLE_RECIPE F8D9720AB9633C40" : "REMOVE_VEHICLE_RECIPE BAF45734DD937C4E");
		g_lastLookChangeMs = NowMs();
		NativeInvoker::Call c(add ? 0xF8D9720AB9633C40ull : 0xBAF45734DD937C4Eull);
		c.Arg(car).Arg((int)g_carOpts[i].hash).Run();
		CarStatus("%s %s", add ? "added" : "removed", nm ? nm : "option");
	}

	struct PriceEdit { int32_t* p; int32_t old; };
	PriceEdit* g_priceSaved = nullptr;
	int g_priceCount = 0;
	uint8_t* g_priceCat = nullptr;
	std::atomic<bool> g_freeShop{false};
	std::atomic<bool> g_keepCash{false};
	uint64_t g_keepCashMs = 0;
	std::atomic<int> g_freeShopShown{0};

	void RestorePrices()
	{
		for (int i = 0; i < g_priceCount; i++) if (Readable((uint64_t)g_priceSaved[i].p, 4)) *g_priceSaved[i].p = g_priceSaved[i].old;
		if (g_priceCount) Log("Gta6: free shop off: restored %d prices", g_priceCount);
		g_priceCount = 0; g_priceCat = nullptr; g_freeShopShown.store(0);
	}

	void StepFreeShop()
	{
		uint8_t* C = *(uint8_t* volatile*)(g_base + 0xDCF0030);
		if (!g_freeShop.load()) { if (g_priceCount) RestorePrices(); return; }
		static bool s_warned = false;
		if (!C) { if (!s_warned) { Log("Gta6: free shop: catalogue not loaded yet (open a store)"); s_warned = true; } return; }
		s_warned = false;
		if (C == g_priceCat) return;
		if (g_priceCount) RestorePrices();
		if (!g_priceSaved && !(g_priceSaved = (PriceEdit*)calloc(16384, sizeof(PriceEdit)))) { Log("Gta6: free shop: out of memory"); return; }
		if (!Readable((uint64_t)C, 0x70)) return;
		static const int kTabs[3] = { 0x30, 0x48, 0x60 };
		for (int t = 0; t < 3; t++) {
			uint8_t* rows = *(uint8_t**)(C + kTabs[t]);
			uint16_t nr = *(uint16_t*)(C + kTabs[t] + 8);
			if (!rows || !Readable((uint64_t)rows, 40ull * nr)) continue;
			for (uint16_t r = 0; r < nr; r++) {
				uint8_t* row = rows + 40 * r;
				uint8_t* offers = *(uint8_t**)(row + 0x18);
				uint16_t no = *(uint16_t*)(row + 0x20);
				if (!offers || !Readable((uint64_t)offers, 48ull * no)) continue;
				for (uint16_t o = 0; o < no; o++) {
					uint8_t* of = offers + 48 * o;
					uint32_t* pl = *(uint32_t**)(of + 0x10);
					uint16_t np = *(uint16_t*)(of + 0x18);
					if (!pl || !Readable((uint64_t)pl, 8ull * np)) continue;
					for (uint16_t k = 0; k < np && g_priceCount < 16384; k++)
						if (pl[2 * k] == 0x7C407083 && (int32_t)pl[2 * k + 1] > 1) {
							g_priceSaved[g_priceCount++] = { (int32_t*)&pl[2 * k + 1], (int32_t)pl[2 * k + 1] };
							pl[2 * k + 1] = 1;
						}
				}
			}
		}
		g_priceCat = C;
		g_freeShopShown.store(g_priceCount);
		Log("Gta6: free shop on: %d cash prices -> $1 (catalogue %p)", g_priceCount, C);
	}

	void WarpNative(uint8_t* ped, uint8_t* veh, int seat)
	{
		NativeInvoker::Ref v = RefOf(veh), p = RefOf(ped);
		bool ran = false;

		if (v.Valid() && p.Valid()) { NativeInvoker::Call w(0xEE3A097B6582F6EBull); w.Arg(p).Arg(v).Arg(seat); ran = w.Run(); }
		Log("Gta6: native warp veh %016llx/%016llx ped %016llx/%016llx seat %d ran %d",
			(unsigned long long)v.lo, (unsigned long long)v.hi, (unsigned long long)p.lo, (unsigned long long)p.hi, seat, ran);
	}

	NativeInvoker::Ref PlayerRef()
	{
		NativeInvoker::Call c(0x2DFE46C8D8A0DAA1ull);
		c.Arg(false).Run();
		return c.Get<NativeInvoker::Ref>();
	}

	void WarpIntoVehicle(uint8_t* ped, uint8_t* veh, int seat)
	{
		uint8_t* D = g_desc;
		uint8_t* S = g_descCopy;
		memset(D, 0, 0x60);
		*(uint32_t*)(D + 0x18) = 0x17;
		*(uint32_t*)(D + 0x30) = 3;
		*(uint32_t*)(D + 0x44) = 0xFFFFFFFF;
		Fn<SeatDesc_t>(kSeatDesc)(D, veh);

		uint32_t n = *(uint32_t*)(D + 0x34);
		if (n > 3) { Log("Gta6: warp: descriptor holds %u entries, not handled", n); return; }
		memset(S, 0, 0x60);
		memcpy(S, D, 0x30);
		*(uint64_t*)(S + 0x30) = 3;
		if (n) { memcpy(S + 0x38, D + 0x38, n * 4); *(uint32_t*)(S + 0x34) = n; }
		memcpy(S + 0x44, D + 0x44, 0x1C);

		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		uint8_t* T = g_task;
		memset(T, 0, sizeof(g_task));
		Fn<WarpInit_t>(kWarpTaskInit)(T, S, seat, ped);

		uint8_t tmp[24] = {};
		Fn<ParamInsert_t>(kTaskParamInsert)(tmp, T + 0x58, kSeatParamKey);
		if (tmp[0x10] == 1) {
			uint32_t idx = *(uint32_t*)(tmp + 0xC);
			uint8_t* slot = *(uint8_t**)tmp + (idx >> 4) * 0x210 + (idx & 15) * 0x20 + 0x18;
			*(uint32_t*)(slot - 8) = kSeatParamKey;
			Fn<ParamInit_t>(kTaskParamInit)(slot);
			*(int32_t*)(slot + 0x10) = seat;
		}
		if (!T[0x44]) T[0x44] = 1;
		*(uint32_t*)(T + 0x48) = 0;
		bool ok = Fn<TaskQueue_t>(kTaskQueue)(T);
		Fn<TaskDtor_t>(kTaskDtor)(T);
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
		Log("Gta6: warp: seat %d, desc entries %u, param %d, queued %d", seat, n, tmp[0x10], ok);
	}

	void GetPos(uint8_t* ent, float* x, float* y, float* z)
	{
		*x = *(float*)(ent + 0x70) + 32.0f * *(int16_t*)(ent + 0x7C);
		*y = *(float*)(ent + 0x74) + 32.0f * *(int16_t*)(ent + 0x7E);
		*z = *(float*)(ent + 0x78);
	}

	void SetPos(uint8_t* ent, float x, float y, float z)
	{
		alignas(16) float m[16];
		memcpy(m, ent + 0x40, 64);
		int sx = (int)(x / 32.0f), sy = (int)(y / 32.0f);
		m[12] = x - 32.0f * sx;
		m[13] = y - 32.0f * sy;
		m[14] = z;
		((int16_t*)&m[15])[0] = (int16_t)sx;
		((int16_t*)&m[15])[1] = (int16_t)sy;

		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		SetMatrix_t set = *(SetMatrix_t*)(*(uint8_t**)ent + kVtSetMatrix);
		set(ent, m, 1, 1, 0);
		if (ent[0x30] == 2) {
			uint8_t* phys = Fn<uint8_t* (*)(uint32_t)>(kVehPhysics)(*(uint32_t*)(ent + 0x9C));
			if (phys) Fn<Obj_t>(kVehPhysicsSync)(phys);
		}
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
	}

	void SetVelocity(uint8_t* ent, float vx, float vy, float vz)
	{
		__m128 v = _mm_set_ps(0.0f, vz, vy, vx);
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(kPhysicsComp)(*(uint32_t*)(ent + 0x9C));
		if (comp) {
			uint8_t* base = (uint8_t*)(*(uint64_t*)(comp + 8) & ~0xFull);
			uint8_t* inst = base ? *(uint8_t**)(base + 0x38) : nullptr;
			if (inst && *(uint32_t*)(inst + 0x10)) Fn<void (*)(uint8_t*, __m128)>(kPhysicsSetVel)(inst, v);
			typedef void (*SetVel_t)(uint8_t*, __m128);
			(*(SetVel_t*)(*(uint8_t**)comp + kVtSetVelocity))(comp, v);
		}
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
	}

	struct Motion { uint8_t* ent; float x, y, z, vx, vy, vz; uint64_t ms; };
	Motion g_pedMotion = {}, g_vehMotion = {};

	void Track(Motion& m, uint8_t* ent, uint64_t now)
	{
		float x, y, z;
		GetPos(ent, &x, &y, &z);
		if (m.ent == ent && now > m.ms && now - m.ms < 200) {
			float dt = (now - m.ms) / 1000.0f;
			float k = 0.5f;
			m.vx = m.vx * (1 - k) + (x - m.x) / dt * k;
			m.vy = m.vy * (1 - k) + (y - m.y) / dt * k;
			m.vz = m.vz * (1 - k) + (z - m.z) / dt * k;
		} else {
			m.vx = m.vy = m.vz = 0;
		}
		m.ent = ent; m.x = x; m.y = y; m.z = z; m.ms = now;
	}

	void VehiclePush(bool jump)
	{
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (!veh || g_vehMotion.ent != veh) return;
		const Motion& m = g_vehMotion;
		if (jump) {
			SetVelocity(veh, m.vx, m.vy, 14.0f);
		} else {
			const float* f = (const float*)(veh + 0x50);
			SetVelocity(veh, m.vx + f[0] * 25.0f, m.vy + f[1] * 25.0f, m.vz + f[2] * 25.0f);
		}
		Log("Gta6: vehicle %s (speed %.1f %.1f %.1f)", jump ? "jump" : "boost", m.vx, m.vy, m.vz);
	}

	const uint16_t kFlagGroups[(int)FlagGroup::Count][16] = {
		{ 139, 473, 213, 106, 358, 378, 405, 321, 299, 1053, 317, 414, 684, 636, 809, 0xFFFF },
		{ 94, 856, 297, 100, 68, 123, 260, 356, 1085, 21, 243, 486, 233, 291, 0xFFFF },
		{ 773, 885, 3, 401, 1062, 25, 381, 565, 569, 9, 221, 237, 265, 692, 312, 0xFFFF },
		{ 1070, 1081, 1082, 589, 197, 19, 792, 870, 845, 853, 12, 803, 828, 894, 0xFFFF },
		{ 96, 77, 950, 1048, 930, 129, 156, 452, 801, 662, 833, 1043, 696, 725, 0xFFFF },
		{ 219, 425, 42, 204, 966, 1042, 355, 20, 220, 174, 124, 506, 776, 846, 0xFFFF },
		{ 0xFFFF },
	};
	std::atomic<int> g_groupReq{-1};
	std::atomic<bool> g_groupReqOn{false}, g_superJump{false}, g_vehGod{false};
	bool g_damageBitsOn = false;
	std::atomic<int> g_wantedLock{-1};
	uint64_t g_lastWantedLockMs = 0;
	std::atomic<bool> g_infClip{false}, g_infAmmo{false}, g_tpReq{false}, g_noclipOn{false};
	float g_tpX = 0, g_tpY = 0, g_tpZ = 0;
	bool g_infAmmoWasOn = false;
	uint64_t g_lastAmmoMs = 0;
	bool g_infClipWasOn = false, g_noclipWasOn = false;
	uint64_t g_lastClipMs = 0;
	uint32_t g_prevLive = 0;

	float g_fallLastZ = 0;
	float g_jumpVx = 0, g_jumpVy = 0;

	void MoveTo(uint8_t* ped, float x, float y, float z);
	uint8_t* CurrentVehicle(uint8_t* ped);

	void StepExtras(uint8_t* ped)
	{
		uint32_t live = Input::LiveButtons();
		int g = g_groupReq.exchange(-1);
		if (g >= 0 && g < (int)FlagGroup::Count) {
			bool on = g_groupReqOn.load();
			for (int i = 0; i < 16 && kFlagGroups[g][i] != 0xFFFF; i++)
				Fn<void (*)(uint8_t*, uint32_t, bool)>(kSetConfigFlag)(ped, kFlagGroups[g][i], on);
			if (g == (int)FlagGroup::DamageBits) g_damageBitsOn = on;
			Log("Gta6: flag group %d -> %d", g, (int)on);
		}

		if (g_damageBitsOn) {
			*(uint32_t*)(ped + 0xEC) |= (1u << 13) | (1u << 14);
			uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
			if (veh) *(uint32_t*)(veh + 0xEC) |= (1u << 13) | (1u << 14);
		}
		bool ic = g_infClip.load();
		if ((ic && NowMs() - g_lastClipMs > 1000) || (!ic && g_infClipWasOn)) {
			g_lastClipMs = NowMs();
			const int G = (int)FlagGroup::InfiniteClip;
			for (int i = 0; i < 16 && kFlagGroups[G][i] != 0xFFFF; i++)
				Fn<void (*)(uint8_t*, uint32_t, bool)>(kSetConfigFlag)(ped, kFlagGroups[G][i], ic);
			g_infClipWasOn = ic;
		}
		bool clip = g_noclipOn.load();

		uint8_t* col = *(uint8_t**)(ped + 0x38);
		bool colOk = col && Readable((uint64_t)col + 0x18, 1);
		static uint64_t s_flyMs = 0;
		if (clip) {
			if (colOk) col[0x18] |= 0x40;
			static uint64_t s_freezeMs = 0;
			if (!g_noclipWasOn) { Input::SetNeutralLeftStick(true); s_flyMs = NowMs(); s_freezeMs = 0; }

			if (NowMs() - s_freezeMs > 2000) {
				s_freezeMs = NowMs();
				NativeInvoker::Call fz(0x2142081B5B71B7FEull); fz.Arg(PlayerRef()).Arg(true).Run();
			}
			uint64_t nowMs = NowMs();
			float dt = (float)(nowMs - s_flyMs) / 1000.0f;
			s_flyMs = nowMs;
			if (dt > 0.1f) dt = 0.1f;
			const float* M = (const float*)(g_base + kCameraMatrix);
			const float* R = M + 0; const float* F = M + 4;
			uint32_t st = Input::Sticks(), tr = Input::Triggers();
			auto axis = [](int v) { float f = (float)(v - 128) / 127.0f; return (f > -0.15f && f < 0.15f) ? 0.0f : f; };
			float lx = axis(st & 0xFF), ly = -axis((st >> 8) & 0xFF);
			float up = (float)((tr >> 8) & 0xFF) / 255.0f - (float)(tr & 0xFF) / 255.0f;
			float speed = (live & SCE_PAD_BUTTON_L3) ? 45.0f : 12.0f;
			float vx = (F[0] * ly + R[0] * lx) * speed, vy = (F[1] * ly + R[1] * lx) * speed, vz = (F[2] * ly + up) * speed;
			SetVelocity(ped, 0.0f, 0.0f, 0.0f);
			if (vx != 0.0f || vy != 0.0f || vz != 0.0f) {
				float x, y, z; GetPos(ped, &x, &y, &z);
				SetPos(ped, x + vx * dt, y + vy * dt, z + vz * dt);
			}
			g_noclipWasOn = true;
		} else if (g_noclipWasOn) {
			if (colOk) col[0x18] &= ~0x40;
			Input::SetNeutralLeftStick(false);
			{ NativeInvoker::Call fz(0x2142081B5B71B7FEull); fz.Arg(PlayerRef()).Arg(false).Run(); }
			g_noclipWasOn = false;
		}
		int wl = g_wantedLock.load();
		if (wl >= 0 && NowMs() - g_lastWantedLockMs > 1000) {
			g_lastWantedLockMs = NowMs();
			Fn<SetWanted_t>(kSetPlayerWanted)(ped, wl, 1, 1, 1);
		}
		bool ammo = g_infAmmo.load();
		if ((ammo && NowMs() - g_lastAmmoMs > 1000) || (!ammo && g_infAmmoWasOn)) {
			g_lastAmmoMs = NowMs();
			Fn<void (*)(uint8_t*, uint32_t, bool)>(kSetConfigFlag)(ped, 482, ammo);
			g_infAmmoWasOn = ammo;
		}
		if (g_tpReq.exchange(false)) { MoveTo(ped, g_tpX, g_tpY, g_tpZ + 1.0f); Log("Gta6: teleport to %.0f %.0f %.0f", g_tpX, g_tpY, g_tpZ); }
		if (g_vehGod.load()) {

			static uint8_t* s_godCar = nullptr;
			static uint64_t s_godSince = 0, s_godLast = 0;
			uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
			uint64_t t = NowMs();
			if (veh != s_godCar) { s_godCar = veh; s_godSince = t; }
			if (veh && t - s_godSince > 1500 && t - s_godLast > 1000) {
				s_godLast = t;
				Fn<Obj_t>(kVehicleFix)(veh);
				Fn<Handle_t>(kHealthRestore)(*(uint32_t*)(veh + 0x9C));
			}
		}
		uint64_t now = NowMs();
		Track(g_pedMotion, ped, now);
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (veh) Track(g_vehMotion, veh, now);

		if (g_superJump.load() && (live & SCE_PAD_BUTTON_SQUARE) && !(g_prevLive & SCE_PAD_BUTTON_SQUARE)) {
			g_jumpStartMs = now;
			g_jumpVx = g_pedMotion.vx; g_jumpVy = g_pedMotion.vy;
			Fn<void (*)(uint8_t*, uint32_t, bool)>(kSetConfigFlag)(ped, 1049, true);
			g_jumpSafeUntilMs = now + 8000;
		}
		g_prevLive = live;
		if (g_jumpSafeUntilMs && now > g_jumpSafeUntilMs) {
			if (!g_godMode.load()) Fn<void (*)(uint8_t*, uint32_t, bool)>(kSetConfigFlag)(ped, 1049, false);
			g_jumpSafeUntilMs = 0;
		}

		bool softFall = g_godMode.load() || (g_jumpSafeUntilMs && now < g_jumpSafeUntilMs);

		float px, py, pz;
		GetPos(ped, &px, &py, &pz);
		float rawVz = (g_fallLastMs && now > g_fallLastMs && now - g_fallLastMs < 200) ? (pz - g_fallLastZ) / ((now - g_fallLastMs) / 1000.0f) : 0.0f;
		g_fallLastZ = pz; g_fallLastMs = now;
		if (softFall && !g_jumpStartMs && rawVz < -6.0f && !CurrentVehicle(ped)) {
			SetVelocity(ped, g_pedMotion.vx, g_pedMotion.vy, -6.0f);
			if (now - g_lastFallLogMs > 1000) { g_lastFallLogMs = now; Log("Gta6: soft fall (vz %.1f)", rawVz); }
		}
		if (g_jumpStartMs && now - g_jumpStartMs < 350) {
			float t = (now - g_jumpStartMs) / 350.0f;
			const float* f = (const float*)(ped + 0x50);
			SetVelocity(ped, g_jumpVx * 1.5f + f[0] * 4.0f, g_jumpVy * 1.5f + f[1] * 4.0f, 30.0f * (1.0f - 0.5f * t));
		} else {
			g_jumpStartMs = 0;
		}
	}

	uint8_t* CurrentVehicle(uint8_t* ped)
	{
		uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (!veh) return nullptr;
		float px, py, pz, vx, vy, vz;
		GetPos(ped, &px, &py, &pz);
		GetPos(veh, &vx, &vy, &vz);
		float dx = px - vx, dy = py - vy, dz = pz - vz;
		return dx * dx + dy * dy + dz * dz < 9.0f ? veh : nullptr;
	}

	void MoveTo(uint8_t* ped, float x, float y, float z)
	{
		uint8_t* veh = CurrentVehicle(ped);
		SetPos(veh ? veh : ped, x, y, z);
	}

	void Teleport(uint8_t* ped, bool forward)
	{
		float x, y, z;
		GetPos(ped, &x, &y, &z);
		if (forward) {
			const float* fwd = (const float*)(ped + 0x50);
			x += 5.0f * fwd[0]; y += 5.0f * fwd[1]; z += 5.0f * fwd[2];
		} else {
			z += 50.0f;
		}
		Log("Gta6: teleport to %.1f %.1f %.1f%s", x, y, z, CurrentVehicle(ped) ? " (in vehicle)" : "");
		MoveTo(ped, x, y, z);
	}

	struct Location { float x, y, z; };
	const int kMaxLocations = 64;
	Location g_locations[kMaxLocations];
	std::atomic<int> g_locationCount{0};
	bool g_locationsLoaded = false;
	const char* kLocationsFile() { return "/data/GTA6Menu/locations.txt"; }

	void LoadLocations()
	{
		g_locationsLoaded = true;
		int fd = sceKernelOpen(kLocationsFile(), SCE_KERNEL_O_RDONLY, 0);
		if (fd < 0) return;
		char buf[4096];
		int n = (int)sceKernelRead(fd, buf, sizeof(buf) - 1);
		sceKernelClose(fd);
		if (n <= 0) return;
		buf[n] = 0;
		int count = 0;
		for (char* p = buf; *p && count < kMaxLocations; ) {
			Location l;
			if (sscanf(p, "%f %f %f", &l.x, &l.y, &l.z) == 3) g_locations[count++] = l;
			while (*p && *p != '\n') p++;
			if (*p) p++;
		}
		g_locationCount.store(count);
		Log("Gta6: %d saved locations", count);
	}

	void SaveLocation(uint8_t* ped)
	{
		int n = g_locationCount.load();
		if (n >= kMaxLocations) return;
		float x, y, z;
		GetPos(ped, &x, &y, &z);
		g_locations[n] = { x, y, z };
		g_locationCount.store(n + 1);
		int fd = sceKernelOpen(kLocationsFile(), SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_APPEND, 0666);
		if (fd >= 0) {
			char line[64];
			int len = snprintf(line, sizeof(line), "%.2f %.2f %.2f\n", x, y, z);
			sceKernelWrite(fd, line, len);
			sceKernelClose(fd);
		}
		Log("Gta6: saved location %d: %.1f %.1f %.1f", n + 1, x, y, z);
	}

	void ServiceCheck()
	{
		bool ready = Fn<Ready_t>(kServiceReady)((void*)(g_base + kServices));
		uint32_t state = *(volatile uint32_t*)(g_base + kServices + 4);
		uint16_t len = *(uint16_t*)(g_base + kServices + 0x70);
		char url[64] = {};
		if (len && len < sizeof(url)) memcpy(url, (const void*)(g_base + kServices + 0x72), len);
		Log("Gta6: services ready=%d state=%u url[0]='%s'", ready, state, url);
	}

	void StepWorld()
	{
		int ts = g_timeScale.load();
		if (ts < 100) { *(volatile float*)(g_base + kTimeScale) = ts / 100.0f; g_timeScaleWasSet = true; }
		else if (g_timeScaleWasSet) { *(volatile float*)(g_base + kTimeScale) = 1.0f; g_timeScaleWasSet = false; }

		bool empty = g_emptyCity.load();
		if (empty || g_emptyWasOn)
			for (uint64_t a : kDensity) *(volatile float*)(g_base + a) = empty ? 0.0f : 1.0f;
		g_emptyWasOn = empty;
	}

	void StepTests(uint8_t* ped)
	{
		uint32_t h = *(uint32_t*)(ped + 0x9C);
		for (int i = 0; i < (int)Test::Count; i++) {
			bool on = g_tests[i].load();
			if (!on && !g_testsWasOn[i]) continue;
			switch ((Test)i) {
			case Test::InfiniteAmmo: {
				uint8_t* f = Fn<PedFlags_t>(kPedFlags)(h);
				if (f) f[0x4C] = on ? (f[0x4C] | 0x04) : (f[0x4C] & ~0x04);
				break;
			}
			case Test::Stamina: {
				uint8_t* c = Fn<PedFlags_t>(kStatComp)(h);
				if (on && c && Readable((uint64_t)c + 0x10D78, 0x10)) *(float*)(c + 0x10D80) = *(float*)(c + 0x10D78);
				break;
			}
			case Test::EntB0Bit21: *(uint32_t*)(ped + 0xB0) = on ? (*(uint32_t*)(ped + 0xB0) | (1u << 21)) : (*(uint32_t*)(ped + 0xB0) & ~(1u << 21)); break;
			case Test::EntB0Bit7:  *(uint32_t*)(ped + 0xB0) = on ? (*(uint32_t*)(ped + 0xB0) | (1u << 7))  : (*(uint32_t*)(ped + 0xB0) & ~(1u << 7));  break;
			case Test::Ent34Bit20: *(uint32_t*)(ped + 0x34) = on ? (*(uint32_t*)(ped + 0x34) | (1u << 20)) : (*(uint32_t*)(ped + 0x34) & ~(1u << 20)); break;
			default: break;
			}
			g_testsWasOn[i] = on;
		}
	}

	uint64_t ModelHashOfEntity(uint8_t* ent);
	struct WarpTry { uint8_t* skip[8]; int nSkip; uint8_t* veh; uint64_t checkAtMs; int tries; };
	WarpTry g_warpTry = {};
	void StartWarpTry(uint8_t* ped)
	{
		uint8_t* veh = Gta6More::NearestVehicleObject(ped, g_warpTry.skip, g_warpTry.nSkip);
		if (!veh) { Log("Gta6: warp nearest car: no (more) vehicles within 100 m after %d tries", g_warpTry.tries); g_warpTry.veh = nullptr; return; }
		g_warpTry.tries++;
		Log("Gta6: warp nearest car try %d: %p handle %08x model %016llx", g_warpTry.tries, veh, *(uint32_t*)(veh + 0x9C),
			(unsigned long long)ModelHashOfEntity(veh));
		WarpNative(ped, veh, -1);
		g_warpTry.veh = veh;
		g_warpTry.checkAtMs = NowMs() + 400;
	}
	void StepWarpTry(uint8_t* ped)
	{
		if (!g_warpTry.veh || NowMs() < g_warpTry.checkAtMs) return;
		uint8_t* in = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
		if (in == g_warpTry.veh) { Log("Gta6: warp nearest car: in %p after %d tries", in, g_warpTry.tries); g_warpTry.veh = nullptr; return; }
		if (g_warpTry.nSkip < 8) g_warpTry.skip[g_warpTry.nSkip++] = g_warpTry.veh;
		Log("Gta6: warp nearest car: not seated in %p (in %p)", g_warpTry.veh, in);
		if (g_warpTry.tries >= 6) { g_warpTry.veh = nullptr; return; }
		StartWarpTry(ped);
	}

	void StepSeat(uint8_t* ped, uint64_t now)
	{
		StepWarpTry(ped);
		if (!g_seatPending || now < g_seatAtMs) return;
		g_seatPending = false;
		uint32_t h = g_seatHandle ? g_seatHandle : *(volatile uint32_t*)(g_base + kLastCheatVehicle);
		g_seatHandle = 0;
		uint8_t* veh = h != 0x1FFFF ? ResolveVehicle(h) : nullptr;
		Log("Gta6: seat: vehicle handle %08x -> %p", h, veh);
		if (veh) WarpNative(ped, veh, g_seat.load());
	}

	void LoadItems()
	{
		if (g_itemCount.load()) return;
		uint8_t* tbl = *(uint8_t* volatile*)(g_base + kItemTable);
		uint32_t n = *(volatile uint16_t*)(g_base + kItemTableCount);
		if (!tbl || !n || !Readable((uint64_t)tbl, 24ull * n)) return;
		if (n > kMaxItems) n = kMaxItems;
		for (uint32_t i = 0; i < n; i++) g_items[i] = *(uint32_t*)(tbl + 24 * i);
		Log("Gta6: item table: %u items", n);
		for (uint32_t i = 0; i < n; i += 8) {
			char line[160]; int p = 0;
			for (uint32_t j = i; j < i + 8 && j < n; j++) p += snprintf(line + p, sizeof(line) - p, " %08x", g_items[j]);
			Log("items %4u:%s", i, line);
		}
		g_itemCount.store((int)n);
	}

	void GiveItem(uint8_t* ped, uint32_t item, uint32_t a4)
	{
		memset(g_functors, 0, sizeof(g_functors));
		uint32_t out = 0;
		Fn<GiveItem_t>(kInvGiveItem)(&out, ped, item, a4, 1, 0, g_functors[0], g_functors[1], g_functors[2]);
		uint32_t fail = *(volatile uint32_t*)(g_base + kGiveFailId);
		g_lastGive.store(out);
		Log("Gta6: give %08x (a4 %08x) -> %08x %s", item, a4, out, out == fail ? "FAILED" : "ok");
	}

	uint8_t g_svcBackup[0x31A8];

	uint8_t* g_restoreInv = nullptr;
	uint32_t g_restoreId = 0;
	uint64_t FunctorNoop(void*, void*, void*) { return 0; }
	uint64_t FunctorRestoreId(void* dst, void* src, void* row)
	{
		if (g_restoreInv) *(uint32_t*)(g_restoreInv + 8) = g_restoreId;
		return 0;
	}
	uint8_t g_svcDummy[0x400];

	void GiveItemUnlocked(uint8_t* ped, uint32_t item, uint32_t a4, int count, uint32_t spoofId = 0)
	{
		uint8_t* S = (uint8_t*)(g_base + 0xDCECE90);
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		memcpy(g_svcBackup, S, sizeof(g_svcBackup));
		*(uint32_t*)(S + 4) = 3;
		for (int k = 0; k < 4; k++) {
			uint8_t* r = S + k * 0xC60;
			if (!*(uint64_t*)(r + 0xC80)) *(uint64_t*)(r + 0xC80) = (uint64_t)g_svcDummy;
			if (*(int64_t*)(r + 0x60) == -1) *(uint64_t*)(r + 0x60) = 1;
			if (*(uint32_t*)(r + 0x68) == 682) *(uint32_t*)(r + 0x68) = 0;
			*(uint16_t*)(r + 0x70) = 0;
		}
		bool ready = Fn<Ready_t>(kServiceReady)((void*)S);
		{
			uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(0x1ADFF60)(*(uint32_t*)(ped + 0x9C));
			uint8_t* inv = comp ? *(uint8_t**)(comp + 0x18) : nullptr;
			int idOk = inv ? (int)Fn<bool (*)(uint64_t, uint32_t)>(0x1ADCDB0)(*(uint64_t*)inv, *(uint32_t*)(inv + 8)) : -1;
			uint8_t* v = inv ? *(uint8_t**)(inv + 0x10) : nullptr;
			uint64_t v70 = v && Readable((uint64_t)v + 0x70, 8) ? *(uint64_t*)(v + 0x70) : 0;
			uint8_t* ipool = *(uint8_t**)(g_base + 0xB031E28);
			uint32_t freeHead = ipool && Readable((uint64_t)ipool + 0x18, 4) ? *(uint32_t*)(ipool + 0x18) : 0xFFFFFFFF;
			Log("Gta6: give checks: inv %p, id ok %d, inv+10 %p, +70 %llx, item pool free head %x", inv, idOk, v,
				(unsigned long long)v70, freeHead);
		}
		int ok = 0;
		uint32_t last = 0;
		uint8_t* icomp = Fn<uint8_t* (*)(uint32_t)>(0x1ADFF60)(*(uint32_t*)(ped + 0x9C));
		uint8_t* inv = icomp ? *(uint8_t**)(icomp + 0x18) : nullptr;
		uint32_t realId = inv ? *(uint32_t*)(inv + 8) : 0;
		int64_t cashBefore = inv ? Fn<int64_t (*)(void*, uint32_t, uint32_t)>(0x1ADDB30)(inv, kCurrencyCash, 0x96F2DE61) : -1;
		for (int i = 0; i < count; i++) {
			memset(g_functors, 0, sizeof(g_functors));
			uint32_t out = 0;
			if (spoofId && inv) {
				*(uint32_t*)(inv + 8) = spoofId;
				g_restoreInv = inv; g_restoreId = realId;
				*(void**)(g_functors[0] + 0x50) = (void*)FunctorNoop;
				*(void**)(g_functors[0] + 0x58) = (void*)FunctorRestoreId;
				*(void**)(g_functors[0] + 0x60) = (void*)FunctorNoop;
			}
			Fn<GiveItem_t>(kInvGiveItem)(&out, ped, item, a4, spoofId ? 0 : 1, 0, g_functors[0], g_functors[1], g_functors[2]);
			if (spoofId && inv) { *(uint32_t*)(inv + 8) = realId; g_restoreInv = nullptr; }
			if (out) ok++;
			last = out;
		}
		int64_t cashAfter = inv ? Fn<int64_t (*)(void*, uint32_t, uint32_t)>(0x1ADDB30)(inv, kCurrencyCash, 0x96F2DE61) : -1;
		Log("Gta6: give with inventory id %08x (real %08x): %d/%d ok, cash %lld -> %lld", spoofId ? spoofId : realId, realId,
			ok, count, (long long)cashBefore, (long long)cashAfter);
		memcpy(S, g_svcBackup, sizeof(g_svcBackup));
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
		g_lastGive.store(last);
		Log("Gta6: unlocked give %08x x%d: gate %d, %d succeeded (last %08x)", item, count, ready, ok, last);
	}

	void GiveDiagnostics(uint8_t* ped)
	{
		int n = g_itemCount.load();
		uint8_t* tbl = *(uint8_t* volatile*)(g_base + kItemTable);
		int cashRow = -1;
		for (int i = 0; i < n; i++) if (g_items[i] == kCurrencyCash) { cashRow = i; break; }
		Log("Gta6: diag: %d give-table rows, currency_cash %s (row %d, sub-entries %u)", n,
			cashRow >= 0 ? "IS a key" : "is NOT a key", cashRow,
			cashRow >= 0 && tbl ? *(uint16_t*)(tbl + 24 * cashRow + 0x10) : 0);

		uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(0x1ADFF60)(*(uint32_t*)(ped + 0x9C));
		uint8_t* inv = comp ? *(uint8_t**)(comp + 0x18) : nullptr;
		if (!inv) { Log("Gta6: diag: no inventory"); return; }
		uint8_t* v = *(uint8_t**)(inv + 0x10);
		Log("Gta6: diag: inv %p id %08x inv+C %08x, v %p v[0x88] %02x, v+0x60 rec+4 %u",
			inv, *(uint32_t*)(inv + 8), *(uint32_t*)(inv + 0xC), v, v ? v[0x88] : 0, v ? *(uint32_t*)(v + 0x64) : 0);

		uint8_t* db = *(uint8_t**)(g_base + 0xDCEDB10);
		uint8_t* locs = db ? *(uint8_t**)(db + 0xB0) : nullptr;
		uint16_t nl = db ? *(uint16_t*)(db + 0xB8) : 0;
		int found = 0;
		if (locs && Readable((uint64_t)locs, 32ull * nl)) {
			for (uint16_t i = 0; i < nl; i++) {
				uint32_t key = *(uint32_t*)(locs + 32 * i);
				int64_t amt = Fn<int64_t (*)(void*, uint32_t, uint32_t)>(0x1ADDB30)(inv, kCurrencyCash, key);
				if (amt) { Log("Gta6: diag: cash at location %08x = %lld", key, (long long)amt); found++; }
			}
		}
		Log("Gta6: diag: %u location keys, %d with cash", nl, found);
		Log("Gta6: diag: game cash readers: on hand %lld, stash %lld, bank %lld",
			(long long)Fn<int64_t (*)()>(0x3BA94C0)(), (long long)Fn<int64_t (*)()>(0x3BA9500)(), (long long)Fn<int64_t (*)(void*)>(0x3BA93F0)(inv));

		for (int i = 0; i < 3 && i < n; i++) {
			GiveItemUnlocked(ped, g_items[i], kGiveDefault, 1, 0);
			GiveItemUnlocked(ped, g_items[i], kGiveDefault, 1, 0xC0000001);
		}
	}

	uint32_t g_lastLife = 0xFFFFFFFF, g_aliveLife = 0xFFFFFFFF;

	void StepLife(uint8_t* ped)
	{
		uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(0x5F3320)(*(uint32_t*)(ped + 0x9C));
		uint8_t* r0 = comp ? *(uint8_t**)(comp + 0x20) : nullptr;
		if (!r0 || !Readable((uint64_t)r0 + 0xA8, 8)) return;
		uint32_t st = *(volatile uint32_t*)(r0 + 0xA8);
		uint32_t prev = g_lastLife;
		if (st != g_lastLife) {
			Log("Gta6: life state %u -> %u", g_lastLife, st);
			g_lastLife = st;
		}
		if (st != 5 && st != 6) { g_aliveLife = st; return; }

		bool justDied = prev != 5 && prev != 6;
		if (g_godMode.load() && g_aliveLife != 0xFFFFFFFF && justDied) {
			*(volatile uint32_t*)(r0 + 0xA8) = g_aliveLife;
			Fn<Handle_t>(kHealthRestore)(*(uint32_t*)(ped + 0x9C));
			Log("Gta6: god mode revive (state %u -> %u)", st, g_aliveLife);
			g_lastLife = g_aliveLife;
		}
	}

	float g_fallSave[3] = { 0, 0, 0 }, g_tunSave[2] = { 0, 0 };
	bool g_fallSaved = false;
	uint64_t g_lastFallHeightMs = 0;

	void StepNoFall(uint8_t* ped, bool on, uint64_t now)
	{
		uint32_t h = *(uint32_t*)(ped + 0x9C);
		float* tun0 = (float*)(g_base + 0xC3E7F44), *tun1 = (float*)(g_base + 0xC3E7F48);
		uint8_t* c51 = Fn<uint8_t* (*)(uint32_t)>(0x78880)(h);
		if (on) {
			uint8_t* f = Fn<uint8_t* (*)(uint32_t)>(0x113B0)(h);
			if (f && Readable((uint64_t)f + 0xB58, 4)) {
				float x, y, z;
				GetPos(ped, &x, &y, &z);
				*(float*)(f + 0xB58) = z;
			}
			if (!g_fallSaved) {
				if (c51) for (int i = 0; i < 3; i++) g_fallSave[i] = *(float*)(c51 + 0xC80 + 4 * i);
				g_tunSave[0] = *tun0; g_tunSave[1] = *tun1;
				g_fallSaved = true;
			}
			if (now - g_lastFallHeightMs > 1000) {
				g_lastFallHeightMs = now;
				if (c51) for (int i = 0; i < 3; i++) *(float*)(c51 + 0xC80 + 4 * i) = 100000.0f;
				*tun0 = 100000.0f; *tun1 = 200000.0f;
			}
		} else if (g_fallSaved) {
			if (c51) for (int i = 0; i < 3; i++) *(float*)(c51 + 0xC80 + 4 * i) = g_fallSave[i];
			*tun0 = g_tunSave[0]; *tun1 = g_tunSave[1];
			g_fallSaved = false;
		}
	}

	uint64_t g_godLastMs = 0, g_godHealMs = 0;
	uint8_t* g_godPed = nullptr;
	void StepGod(uint8_t* ped, uint64_t now)
	{
		StepNoFall(ped, g_godMode.load() || g_funNoFall.load() || g_tpNoFall.load() || (g_jumpSafeUntilMs && now < g_jumpSafeUntilMs), now);
		bool on = g_godMode.load();
		if (!on && !g_godWasOn) return;
		bool newPed = ped != g_godPed;
		NativeInvoker::Ref me = PlayerRef();

		static int s_savedProofs = 0; static bool s_savedCanDamage = true;
		if (on && (!g_godWasOn || newPed)) {
			NativeInvoker::Call gp(0x05EF7715930F2528ull); gp.Arg(me); if (gp.Run()) s_savedProofs = gp.Get<int>();
			NativeInvoker::Call gd(0x0D0FFA028A20618Cull); gd.Arg(me); if (gd.Run()) s_savedCanDamage = (gd.Get<int>() & 1) != 0;
			NativeInvoker::Call sp(0x9076F4470511F663ull); sp.Arg(me).Arg(0xFF).Arg(0).Run();
			NativeInvoker::Call cd(0x46F179E0F2F92ADDull); cd.Arg(me).Arg(false).Run();
		} else if (!on && g_godWasOn) {
			NativeInvoker::Call sp(0x9076F4470511F663ull); sp.Arg(me).Arg(s_savedProofs).Arg(0).Run();
			NativeInvoker::Call cd(0x46F179E0F2F92ADDull); cd.Arg(me).Arg(s_savedCanDamage).Run();
		}
		if (on) for (int idx : { 7, 10, 17 }) { NativeInvoker::Call a(0x3E81CFC1C0233E07ull); a.Arg(me).Arg(idx).Arg(1.0f).Run(); }
		if (on != g_godWasOn || newPed || now - g_godLastMs > 500) {
			NativeInvoker::Call e(0x3BD903475A3C78C9ull); e.Arg(me).Arg(on).Run();
			if (on != g_godWasOn || newPed) Log("Gta6: god mode %s (proofs + can't be damaged + invincible)%s", on ? "on" : "off", newPed ? " - new ped" : "");
			g_godLastMs = now;
			g_godPed = ped;
		}
		if (on && now - g_godHealMs > 1000) {
			g_godHealMs = now;
			Fn<Handle_t>(kHealthRestore)(*(uint32_t*)(ped + 0x9C));
		}
		g_godWasOn = on;
	}

	inline uint64_t Rotl64(uint64_t x, int r) { return (x << r) | (x >> (64 - r)); }
	inline uint64_t Fmix64(uint64_t k)
	{
		k ^= k >> 33; k *= 0xFF51AFD7ED558CCDull; k ^= k >> 33; k *= 0xC4CEB9FE1A85EC53ull; k ^= k >> 33;
		return k;
	}
	uint64_t Mm3Lower(const char* name)
	{
		uint8_t d[128];
		size_t n = 0;
		for (; name && name[n] && n < sizeof(d); n++) { char c = name[n]; d[n] = (uint8_t)((c >= 'A' && c <= 'Z') ? c + 32 : c); }
		const uint64_t c1 = 0x87C37B91114253D5ull, c2 = 0x4CF5AD432745937Full;
		uint64_t h1 = 0, h2 = 0;
		size_t nb = n / 16;
		for (size_t i = 0; i < nb; i++) {
			uint64_t k1, k2;
			memcpy(&k1, d + 16 * i, 8); memcpy(&k2, d + 16 * i + 8, 8);
			k1 *= c1; k1 = Rotl64(k1, 31); k1 *= c2; h1 ^= k1; h1 = Rotl64(h1, 27); h1 += h2; h1 = h1 * 5 + 0x52DCE729;
			k2 *= c2; k2 = Rotl64(k2, 33); k2 *= c1; h2 ^= k2; h2 = Rotl64(h2, 31); h2 += h1; h2 = h2 * 5 + 0x38495AB5;
		}
		const uint8_t* t = d + 16 * nb;
		size_t tl = n & 15;
		uint64_t k1 = 0, k2 = 0;
		for (size_t i = 0; i < tl; i++) {
			if (i < 8) k1 |= (uint64_t)t[i] << (8 * i);
			else k2 |= (uint64_t)t[i] << (8 * (i - 8));
		}
		if (tl > 8) { k2 *= c2; k2 = Rotl64(k2, 33); k2 *= c1; h2 ^= k2; }
		if (tl > 0) { k1 *= c1; k1 = Rotl64(k1, 31); k1 *= c2; h1 ^= k1; }
		h1 ^= n; h2 ^= n; h1 += h2; h2 += h1;
		h1 = Fmix64(h1); h2 = Fmix64(h2);
		h1 += h2;
		return h1;
	}

	const uint64_t kArchArray = 0xE758058;
	const uint64_t kArchStride = 0xE758060;
	const uint64_t kArchValid = 0xE758078;

	uint8_t* ArchOf(uint64_t hash)
	{
		uint32_t v = 0;
		if (!hash || !LookupModel(hash, &v)) return nullptr;
		uint32_t slot = v & 0x3FFFFF;
		uint8_t* valid = *(uint8_t* volatile*)(g_base + kArchValid);
		uint8_t* arr = *(uint8_t* volatile*)(g_base + kArchArray);
		uint32_t stride = *(volatile uint32_t*)(g_base + kArchStride);
		if (!valid || !arr || !stride || !Readable((uint64_t)(valid + (slot >> 3)), 1) || !(valid[slot >> 3] & (1 << (slot & 7)))) return nullptr;
		uint8_t* cell = arr + (uint64_t)slot * stride;
		if (!Readable((uint64_t)cell, 8)) return nullptr;
		uint8_t* arch = *(uint8_t**)cell;
		return arch && Readable((uint64_t)arch, 0x200) ? arch : nullptr;
	}
	int ArchKind(const uint8_t* arch) { return arch ? (int)(*(const uint32_t*)(arch + 153) & 7) : -1; }

	struct RegionCache {
		uint64_t lo = 0, hi = 0;
		bool Ok(uint64_t a, uint64_t len)
		{
			if (!a) return false;
			if (a >= lo && a + len <= hi) return true;
			SceKernelVirtualQueryInfo info;
			if (sceKernelVirtualQuery((void*)a, 0, &info, sizeof(info)) < 0) return false;
			if (!info.isCommitted || !(info.protection & SCE_KERNEL_PROT_CPU_READ)) return false;
			lo = (uint64_t)info.start; hi = (uint64_t)info.end;
			return a >= lo && a + len <= hi;
		}
	};

	uint64_t ModelHashOfEntity(uint8_t* ent)
	{
		if (!ent || !Readable((uint64_t)ent, 0x28)) return 0;
		uint8_t* arch = *(uint8_t**)(ent + 0x20);
		uint8_t* arr = *(uint8_t* volatile*)(g_base + kArchArray);
		uint32_t stride = *(volatile uint32_t*)(g_base + kArchStride);
		if (!arch || !arr || !stride) return 0;
		uint64_t map = g_base + kArchetypeMap;
		uint32_t buckets = *(volatile uint32_t*)(map + 4);
		RegionCache rk, rv, ra;
		for (uint32_t bi = 0; bi < buckets && bi < 0x100000; bi++) {
			uint64_t b = map + 8 + (uint64_t)bi * 0x58;
			if (!rk.Ok(b, 0x58)) return 0;
			uint32_t n = *(uint32_t*)(b + 4);
			uint64_t* keys = *(uint64_t**)(b + 8);
			uint32_t* vals = *(uint32_t**)(b + 0x18);
			if (n && rv.Ok((uint64_t)keys, 8ull * n) && rv.Ok((uint64_t)vals, 4ull * n))
				for (uint32_t i = 0; i < n; i++) {
					uint64_t cell = (uint64_t)arr + (uint64_t)(vals[i] & 0x3FFFFF) * stride;
					if (ra.Ok(cell, 8) && *(uint8_t**)cell == arch) return keys[i];
				}
			uint8_t* arr2 = *(uint8_t**)(b + 0x48);
			uint16_t cnt = *(uint16_t*)(b + 0x50);
			if (arr2 && cnt && rv.Ok((uint64_t)arr2, 16ull * cnt))
				for (uint32_t i = 0; i < cnt; i++) {
					uint64_t cell = (uint64_t)arr + (uint64_t)(*(uint32_t*)(arr2 + 16 * i + 8) & 0x3FFFFF) * stride;
					if (ra.Ok(cell, 8) && *(uint8_t**)cell == arch) return *(uint64_t*)(arr2 + 16 * i);
				}
		}
		return 0;
	}

	const int kMaxPedModels = 8192;
	uint64_t g_pedModels[kMaxPedModels];
	std::atomic<int> g_pedModelCount{-1};
	void BuildPedModelList()
	{
		uint8_t* arr = *(uint8_t* volatile*)(g_base + kArchArray);
		uint8_t* valid = *(uint8_t* volatile*)(g_base + kArchValid);
		uint32_t stride = *(volatile uint32_t*)(g_base + kArchStride);
		uint64_t map = g_base + kArchetypeMap;
		uint32_t buckets = *(volatile uint32_t*)(map + 4);
		int n = 0;
		if (arr && valid && stride && buckets) {
			RegionCache rk, rv, ra, rr, rb;
			uint32_t exN = 0; const uint32_t* exL = nullptr;

			auto add = [&](uint64_t key, uint32_t v) {
				if (n >= kMaxPedModels) return;
				for (uint32_t e = 0; e < exN; e++) if (((v ^ exL[e]) & 0x3FFFFF) == 0) return;
				uint32_t slot = v & 0x3FFFFF;
				if (!rb.Ok((uint64_t)(valid + (slot >> 3)), 1) || !(valid[slot >> 3] & (1 << (slot & 7)))) return;
				uint64_t cell = (uint64_t)arr + (uint64_t)slot * stride;
				if (!ra.Ok(cell, 8)) return;
				uint8_t* arch = *(uint8_t**)cell;
				if (!arch || !rr.Ok((uint64_t)arch + 153, 4)) return;
				if (ArchKind(arch) != 6) return;
				uint8_t* real = ArchOf(key);
				if (!real || ArchKind(real) != 6) return;
				for (int k = 0; k < n; k++) if (g_pedModels[k] == key) return;
				g_pedModels[n++] = key;
			};
			for (uint32_t bi = 0; bi < buckets && bi < 0x100000; bi++) {
				uint64_t b = map + 8 + (uint64_t)bi * 0x58;
				if (!rk.Ok(b, 0x58)) break;
				uint32_t cnt = *(uint32_t*)(b + 4);
				uint64_t* keys = *(uint64_t**)(b + 8);
				uint32_t* vals = *(uint32_t**)(b + 0x18);
				exN = *(uint32_t*)(b + 0x24); exL = *(const uint32_t**)(b + 0x28);
				if (!exN || !exL || !rv.Ok((uint64_t)exL, 4ull * exN)) { exN = 0; exL = nullptr; }
				if (cnt && rv.Ok((uint64_t)keys, 8ull * cnt) && rv.Ok((uint64_t)vals, 4ull * cnt))
					for (uint32_t i = 0; i < cnt; i++) add(keys[i], vals[i]);
				uint8_t* arr2 = *(uint8_t**)(b + 0x48);
				uint16_t c2 = *(uint16_t*)(b + 0x50);
				if (arr2 && c2 && rv.Ok((uint64_t)arr2, 16ull * c2))
					for (uint32_t i = 0; i < c2; i++) add(*(uint64_t*)(arr2 + 16 * i), *(uint32_t*)(arr2 + 16 * i + 8));
			}
		}
		g_pedModelCount.store(n);
		Log("Gta6: ped model list: %d ped archetypes (%u buckets)%s", n, buckets, n >= kMaxPedModels ? " - CAPPED" : "");
	}

	char g_nameSlots[4][48];
	std::atomic<uint32_t> g_nameNext{0};
	char g_spawnName[48];

	void SpawnByNameNow(int slot)
	{
		if (slot < 0 || slot > 3) return;
		char name[48];
		snprintf(name, sizeof(name), "%s", g_nameSlots[slot]);

		char* p = name; while (*p == ' ') p++;
		size_t len = strlen(p); while (len && p[len - 1] == ' ') p[--len] = 0;
		if (!*p) { Log("Gta6: spawn by name: empty name"); return; }
		if (g_spawn.active) { Log("Gta6: spawn by name '%s': a spawn is already in progress", p); return; }
		for (int i = 0; i < kVehicleModelCount; i++) {
			const char* a = kVehicleModels[i].name; const char* b = p;
			while (*a && *b && ((*a | 32) == (*b | 32))) { a++; b++; }
			if (!*a && !*b) {
				Log("Gta6: spawn by name '%s' -> list entry %d (%s)", p, i, kVehicleModels[i].name);
				StartSpawn(kVehicleModels[i].hash, kVehicleModels[i].name);
				return;
			}
		}
		uint64_t h = Mm3Lower(p);
		uint8_t* arch = ArchOf(h);
		int kind = ArchKind(arch);
		Log("Gta6: spawn by name '%s' (not in list) -> mm3 %016llx, archetype %p kind %d", p, (unsigned long long)h, arch, kind);
		if (kind != 5) { Log("Gta6: spawn by name '%s': not a registered vehicle model, not spawning", p); return; }
		snprintf(g_spawnName, sizeof(g_spawnName), "%s", p);
		StartSpawn(h, g_spawnName);
	}

	const uint64_t kNatRequestModel   = 0x9DB903CF05D701C5ull;
	const uint64_t kNatHasModelLoaded = 0x8D3BF9249A7145EEull;
	const uint64_t kNatIsPedModel     = 0xCA75A408362AA4E5ull;

	enum class SK : uint8_t { LogOnly, LoadOnly, KeyModel, ZeroModel, RefModel, IntArg, SpawnControl, ControlModel, ControlNearest };

	const uint64_t kNatChangePlayerPed = 0x0AB768C90340657Cull;
	const uint64_t kPedPool = 0xE799518;
	const int      kPedStreamFlags     = 6;
	struct SwapTry { const char* name; uint64_t hash; SK kind; int arg; };
	const SwapTry kSwapTries[] = {
		{ "Log my model + target (CA75A408362AA4E5)", kNatIsPedModel,        SK::LogOnly,   0 },
		{ "Load target only (9DB903CF05D701C5)",      kNatRequestModel,      SK::LoadOnly,  0 },
		{ "B5A5A173743AAAFC(char key, model)",        0xB5A5A173743AAAFCull, SK::KeyModel,  0 },
		{ "B5A5A173743AAAFC(0, model)",               0xB5A5A173743AAAFCull, SK::ZeroModel, 0 },
		{ "B8BE88D853EF6F30(char key, model)",        0xB8BE88D853EF6F30ull, SK::KeyModel,  0 },
		{ "B8BE88D853EF6F30(0, model)",               0xB8BE88D853EF6F30ull, SK::ZeroModel, 0 },
		{ "21468974D51C1437(me, model)",              0x21468974D51C1437ull, SK::RefModel,  0 },
		{ "7242767019B55A14(0) story char",           0x7242767019B55A14ull, SK::IntArg,    0 },
		{ "7242767019B55A14(1) story char",           0x7242767019B55A14ull, SK::IntArg,    1 },
		{ "Spawn as ped + take control",              kNatChangePlayerPed,   SK::SpawnControl,   0 },
		{ "Take control of a world ped of this model", kNatChangePlayerPed,  SK::ControlModel,   0 },
		{ "Take control of the nearest ped",          kNatChangePlayerPed,   SK::ControlNearest, 0 },
	};
	const int kSwapSpawnIndex = 9;
	const int kSwapTryCount = (int)(sizeof(kSwapTries) / sizeof(kSwapTries[0]));

	char g_swapNameSlots[4][48];
	uint64_t g_swapHashSlots[4];
	std::atomic<uint32_t> g_swapNameNext{0};
	char g_swapStatus[64] = "idle";

	enum class SwapPhase : uint8_t { Idle, Loading, Creating, Switch, Verify, Cleanup };
	struct Swap {
		SwapPhase phase; int attempt; uint64_t hash; uint64_t beforeHash; uint8_t* beforePed;
		uint64_t startMs, phaseMs; uint16_t req; uint32_t value;
		uint32_t newHandle, beforeHandle; bool streamed; bool spawnOnly;
	};
	std::atomic<bool> g_swapRemoveOld{false};
	std::atomic<bool> g_swapArchClone{false};
	Swap g_swap = {};
	uint8_t g_swapAux[16];

	void SwapStatus(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
	void SwapStatus(const char* fmt, ...)
	{
		va_list a; va_start(a, fmt); vsnprintf(g_swapStatus, sizeof(g_swapStatus), fmt, a); va_end(a);
		Log("Gta6: model swap: %s", g_swapStatus);
	}

	bool SwapModelLoaded() { return NowMs() - g_swap.phaseMs >= 3000; }
	std::atomic<bool> g_swapNoLoad{false};

	void SwapCallCandidate()
	{
		const SwapTry& t = kSwapTries[g_swap.attempt];
		if (!NativeInvoker::Has(t.hash)) { SwapStatus("%016llx not in native table", (unsigned long long)t.hash); g_swap.phase = SwapPhase::Idle; return; }
		NativeInvoker::Ref me = PlayerRef();
		if (!me.Valid()) { SwapStatus("no player ref, not calling"); g_swap.phase = SwapPhase::Idle; return; }
		uint32_t key = Gta6More::CharacterKey();
		NativeInvoker::Call c(t.hash);
		Log("Gta6: model swap: calling %s (%016llx) model %016llx char key %08x", t.name, (unsigned long long)t.hash,
			(unsigned long long)g_swap.hash, key);
		switch (t.kind) {
		case SK::KeyModel:  c.Arg((uint64_t)key).Arg(g_swap.hash); break;
		case SK::ZeroModel: c.Arg((uint64_t)0).Arg(g_swap.hash); break;
		case SK::RefModel:  c.Arg(me).Arg(g_swap.hash); break;
		case SK::IntArg:    c.Arg(t.arg); break;
		default: break;
		}
		bool ran = c.Run();
		Log("Gta6: model swap: %s ran %d, ret %016llx", t.name, (int)ran, (unsigned long long)c.Get<uint64_t>());
		g_swap.phase = SwapPhase::Verify;
		g_swap.phaseMs = NowMs();
	}

	uint8_t* ResolvePed(uint32_t h)
	{
		if (((h >> 17) & 0x1F) != 3) return nullptr;
		uint8_t* pool = *(uint8_t* volatile*)(g_base + kPedPool);
		if (!pool || !Readable((uint64_t)pool, 0x30)) return nullptr;
		uint8_t* base = *(uint8_t**)pool;
		uint32_t stride = *(uint32_t*)(pool + 8), cap = *(uint32_t*)(pool + 0xC);
		uint32_t slot = h & 0x1FFFF;
		if (!base || !stride || slot >= cap) return nullptr;
		uint8_t* obj = base + (uint64_t)slot * stride;
		if (!Readable((uint64_t)obj, 0xA0) || *(uint32_t*)(obj + 0x9C) != h || obj[0x30] != 3) return nullptr;
		return obj;
	}

	void SwapFail()
	{
		if (g_swap.streamed && (g_swap.req & 0x3FFF)) Fn<StreamRelease_t>(kStreamRelease)(&g_swap.req);
		g_swap.streamed = false;
		g_swap.phase = SwapPhase::Idle;
	}

	struct Functor32 { void* cap; void* invoke; void* manager; void* destroy; };
	std::atomic<bool> g_swapEngineAlways{false};
	uint32_t EngineCreatePed(uint32_t value, float x, float y, float z)
	{
		alignas(16) static uint8_t d[0x170];
		memset(d, 0, sizeof(d));
		Fn<void (*)(void*)>(0x8794E0)(d);
		*(uint16_t*)(d + 0x00) = 5;
		*(uint32_t*)(d + 0x04) = 0;
		d[0x08] = 33; d[0x09] = 0;
		*(uint32_t*)(d + 0x0C) = value;
		float* pos = (float*)(d + 0x40); pos[0] = x; pos[1] = y; pos[2] = z; pos[3] = 0.f;
		d[0x60] = 0; d[0x61] = 1; d[0x62] = 1; d[0x63] = 1; d[0x64] = 0; d[0x6D] = 1;
		Functor32 z0 = { nullptr, nullptr, nullptr, nullptr };
		Log("Gta6: model swap: Ped_CreateFromDescriptor 0x2AF2290(model value %08x at %.1f %.1f %.1f)", value, x, y, z);
		typedef int (*PedCreate_t)(void*, int, Functor32, Functor32, Functor32, Functor32);
		int h = Fn<PedCreate_t>(0x2AF2290)(d, 1, z0, z0, z0, z0);
		Log("Gta6: model swap: Ped_CreateFromDescriptor -> %08x", (uint32_t)h);
		return (uint32_t)h;
	}

	void SwapCreate()
	{
		uint8_t* me = PlayerPed();
		uint8_t* arch = ArchOf(g_swap.hash);
		if (!me || ArchKind(arch) != 6) { SwapStatus("create: no player / target not a ped"); SwapFail(); return; }
		uint8_t* src = g_swapEngineAlways.load() ? nullptr : Gta6More::FindPedWithArchetype(arch, me);
		uint32_t h = 0xFFFFFFFFu;
		if (!src) {

			float x, y, z;
			GetPos(me, &x, &y, &z);
			h = EngineCreatePed(g_swap.value, x, y, z + 0.2f);
			if (h == 0xFFFFFFFFu || !h) { SwapStatus("engine create failed (-1)"); SwapFail(); return; }
		} else if (src) {
			Log("Gta6: model swap: Ped_Clone 0x53A8D20 of world ped %p (handle %08x) model %016llx", src,
				*(uint32_t*)(src + 0x9C), (unsigned long long)g_swap.hash);
			h = Gta6More::ClonePedHandle(src);
		} else if (g_swapArchClone.load()) {
			uint8_t** slot = (uint8_t**)(me + 0x20);
			uint8_t* mine = *slot;
			Log("Gta6: model swap: no world ped of this model; archetype-swap clone: me %p arch %p -> %p", me, mine, arch);
			*slot = arch;
			h = Gta6More::ClonePedHandle(me);
			*slot = mine;
			Log("Gta6: model swap: archetype restored %p", *slot);
		} else {
			SwapStatus("none of this model nearby: allow clone w/o world ped");
			SwapFail();
			return;
		}
		Log("Gta6: model swap: clone returned handle %08x", h);
		if (h == 0xFFFFFFFFu || !h) { SwapStatus("clone failed"); SwapFail(); return; }
		g_swap.newHandle = h;
		g_swap.phase = SwapPhase::Creating;
		g_swap.phaseMs = NowMs();
	}

	uint32_t g_oldPedHandle = 0;
	uint64_t g_oldPedModel = 0, g_oldPedAtMs = 0;
	uint32_t g_oldPedCheck = 0; uint64_t g_oldPedCheckAtMs = 0;
	void StepOldPedCleanup(uint64_t now)
	{
		if (!g_oldPedHandle || now - g_oldPedAtMs < 1000) return;
		uint32_t h = g_oldPedHandle; g_oldPedHandle = 0;
		uint8_t* old = ResolvePed(h);
		uint8_t* me = PlayerPed();
		if (!old || old == me) { Log("Gta6: old ped %08x: gone or is me now - nothing to clear", h); return; }
		if (g_oldPedModel == 0x6B13B6B43F959856ull || g_oldPedModel == 0xFBF1DAE41545B75Dull) {
			Log("Gta6: old ped %08x is Lucia/Jason - kept for the story", h); return;
		}

		Log("Gta6: clearing old ped %08x (model %016llx): Ped_DeferredDestroy 0x28D2150", h, (unsigned long long)g_oldPedModel);
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		uint32_t res = Fn<uint32_t (*)(uint8_t*)>(0x28D2150)(old);
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
		Log("Gta6: Ped_DeferredDestroy -> %u (%s)", res, res ? "destroy queued" : "refused: protected ped");
		g_oldPedCheck = h; g_oldPedCheckAtMs = NowMs();
	}
	void StepOldPedCheck(uint64_t now)
	{
		if (!g_oldPedCheck || now - g_oldPedCheckAtMs < 2000) return;
		uint32_t h = g_oldPedCheck; g_oldPedCheck = 0;
		uint8_t* old = ResolvePed(h);
		static int s_retries = 0;
		Log("Gta6: old ped %08x 2 s later: %s", h, old ? "STILL THERE" : "gone");

		if (old && old != PlayerPed() && s_retries < 3) {
			s_retries++;
			Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
			uint32_t res = Fn<uint32_t (*)(uint8_t*)>(0x28D2150)(old);
			Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
			Log("Gta6: old ped %08x: destroy again (try %d) -> %u", h, s_retries, res);
			g_oldPedCheck = h; g_oldPedCheckAtMs = now;
		} else s_retries = 0;
	}

	void SwapTakeControl()
	{
		if (g_swap.spawnOnly) {
			SwapStatus("spawned NPC %08x", g_swap.newHandle);
			Log("Gta6: model swap: spawn only - NPC %08x left as it is", g_swap.newHandle);
			g_swap.streamed = false;
			g_swap.phase = SwapPhase::Idle;
			return;
		}
		uint8_t* obj = ResolvePed(g_swap.newHandle);
		uint8_t* me = PlayerPed();
		if (!obj || !me) { SwapStatus("switch: ped %08x gone", g_swap.newHandle); SwapFail(); return; }
		if (obj == me) { SwapStatus("switch: that ped is already me"); SwapFail(); return; }
		NativeInvoker::Ref r = RefOf(obj);
		if (!r.Valid()) { SwapStatus("switch: no script ref for %08x", g_swap.newHandle); SwapFail(); return; }
		if (!NativeInvoker::Has(kNatChangePlayerPed)) { SwapStatus("CHANGE_PLAYER_PED not in table"); SwapFail(); return; }
		Log("Gta6: model swap: CHANGE_PLAYER_PED %016llx(0, ped %p ref %016llx/%016llx, 0, 0, 0)", (unsigned long long)kNatChangePlayerPed,
			obj, (unsigned long long)r.lo, (unsigned long long)r.hi);
		NativeInvoker::Call c(kNatChangePlayerPed);
		c.Arg((uint64_t)0).Arg(r).Arg(false).Arg(false).Arg(false);
		bool ran = c.Run();
		Log("Gta6: model swap: CHANGE_PLAYER_PED ran %d -> %llu, player ped now %p", (int)ran,
			(unsigned long long)(c.Get<uint64_t>() & 0xFF), PlayerPed());
		if (ran && PlayerPed() == obj && me != obj) {

			NativeInvoker::Ref nr = RefOf(obj);
			if (nr.Valid()) {
				Log("Gta6: model swap: clearing the new ped's tasks 8a0947b3918cd635(%p)", obj);
				NativeInvoker::Call ct(0x8A0947B3918CD635ull); ct.Arg(nr); ct.Run();
			}
		}
		if (ran && PlayerPed() == obj && me != obj) {
			g_oldPedHandle = *(uint32_t*)(me + 0x9C);
			g_oldPedModel = ModelHashOfEntity(me);
			g_oldPedAtMs = NowMs();
		}
		g_swap.phase = SwapPhase::Verify;
		g_swap.phaseMs = NowMs();
	}

	int g_rejModel = 0, g_rejAnimal = 0, g_rejDead = 0, g_rejCar = 0;
	bool SwapCandidateOk(uint8_t* e)
	{
		uint64_t m = ModelHashOfEntity(e);
		if (ArchKind(ArchOf(m)) != 6) { g_rejModel++; return false; }
		if (Features::IsAnimalModel(m)) { g_rejAnimal++; return false; }
		uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(0x5F3320)(*(uint32_t*)(e + 0x9C));
		uint8_t* r0 = comp && Readable((uint64_t)comp + 0x20, 8) ? *(uint8_t**)(comp + 0x20) : nullptr;
		if (r0 && Readable((uint64_t)r0 + 0xA8, 4)) {
			uint32_t life = *(volatile uint32_t*)(r0 + 0xA8);
			if (life == 5 || life == 6) { g_rejDead++; return false; }
		}

		if (Gta6More::VehicleWithin(e, 2.0f)) { g_rejCar++; return false; }
		return true;
	}

	void StartModelSwap(int64_t arg)
	{
		int attempt = (int)(arg & 0xFF), source = (int)((arg >> 8) & 0xFF), slot = (int)((arg >> 16) & 3);
		bool spawnOnly = ((arg >> 24) & 1) != 0;
		if (attempt < 0 || attempt >= kSwapTryCount) return;
		if (g_swap.phase != SwapPhase::Idle) { SwapStatus("busy with attempt %d", g_swap.attempt); return; }
		static uint64_t s_lastSwapMs = 0;
		if (s_lastSwapMs && NowMs() - s_lastSwapMs < 2000) { SwapStatus("wait a moment between switches"); return; }
		s_lastSwapMs = NowMs();
		const SwapTry& t = kSwapTries[attempt];
		uint8_t* ped = PlayerPed();
		NativeInvoker::Ref me = PlayerRef();
		if (!ped || !me.Valid()) { SwapStatus("no player ped"); return; }

		uint64_t mine = ModelHashOfEntity(ped);
		uint64_t target = 0;
		char name[48] = "";
		if (source == 1) {
			snprintf(name, sizeof(name), "%s", g_swapNameSlots[slot]);
			target = name[0] ? Mm3Lower(name) : 0;
		} else if (source == 2) {
			target = g_swapHashSlots[slot];
			snprintf(name, sizeof(name), "list ped %016llx", (unsigned long long)target);
		} else {
			uint8_t* other = Gta6More::NearestPedObject(ped);
			target = ModelHashOfEntity(other);
			snprintf(name, sizeof(name), "nearest ped %p", other);
		}
		uint8_t* arch = ArchOf(target);
		Log("Gta6: model swap: attempt %d '%s', my model %016llx, target %s -> %016llx (archetype %p kind %d), char key %08x",
			attempt, t.name, (unsigned long long)mine, name, (unsigned long long)target, arch, ArchKind(arch), Gta6More::CharacterKey());

		if (t.kind == SK::LogOnly) {

			if (!NativeInvoker::Has(t.hash)) { SwapStatus("my %016llx (check native missing)", (unsigned long long)mine); return; }
			NativeInvoker::Call a(t.hash); a.Arg(me).Arg(mine).Run();
			NativeInvoker::Call b(t.hash); b.Arg(me).Arg(target).Run();
			SwapStatus("my %08llx.. chk %d / target chk %d", (unsigned long long)(mine >> 32),
				(int)(a.Get<uint64_t>() & 0xFF), (int)(b.Get<uint64_t>() & 0xFF));
			return;
		}
		g_swap = {};
		g_swap.attempt = attempt;
		g_swap.spawnOnly = spawnOnly;
		g_swap.hash = target;
		g_swap.beforeHash = mine;
		g_swap.beforePed = ped;
		g_swap.startMs = NowMs();
		g_swap.beforeHandle = *(uint32_t*)(ped + 0x9C);
		if (t.kind == SK::IntArg) { SwapCallCandidate(); return; }
		if (t.kind == SK::ControlNearest) {

			g_rejModel = g_rejAnimal = g_rejDead = g_rejCar = 0;
			uint8_t* other = Gta6More::NearestPedWhere(ped, SwapCandidateOk);
			Log("Gta6: model swap: nearest person filter: rejected model %d, animal %d, dead %d, in car %d", g_rejModel, g_rejAnimal, g_rejDead, g_rejCar);
			if (!other) { SwapStatus("no person on foot within 50 m"); return; }
			Log("Gta6: model swap: nearest person %p model %016llx", other, (unsigned long long)ModelHashOfEntity(other));
			g_swap.hash = ModelHashOfEntity(other);
			g_swap.newHandle = *(uint32_t*)(other + 0x9C);
			SwapStatus("taking control of nearest ped %08x", g_swap.newHandle);
			SwapTakeControl();
			return;
		}
		if (ArchKind(arch) != 6) { SwapStatus("target is not a registered ped model (kind %d)", ArchKind(arch)); return; }
		if (target == mine && !spawnOnly) { SwapStatus("target is already my model"); return; }

		if (t.kind == SK::SpawnControl && !g_swapEngineAlways.load() && !spawnOnly) {
			if (uint8_t* existing = Gta6More::FindPedWithArchetype(arch, ped)) {
				g_swap.newHandle = *(uint32_t*)(existing + 0x9C);
				SwapStatus("a ped of this model exists: taking control of %08x", g_swap.newHandle);
				SwapTakeControl();
				return;
			}
		}
		if (t.kind == SK::ControlModel) {
			uint8_t* src = Gta6More::FindPedWithArchetype(arch, ped);
			if (!src) { SwapStatus("no ped of this model exists right now"); return; }
			g_swap.newHandle = *(uint32_t*)(src + 0x9C);
			SwapStatus("taking control of world ped %08x", g_swap.newHandle);
			SwapTakeControl();
			return;
		}
		if (t.kind == SK::SpawnControl) {

			uint32_t v = 0;
			if (!LookupModel(target, &v)) { SwapStatus("model not registered"); return; }
			memset(g_swapAux, 0, sizeof(g_swapAux));
			g_swap.value = v; g_swap.req = 0;
			Log("Gta6: model swap: stream request 0x1908520(model value %08x, ctx 0xCC64B30, 0, %d, 1, 0)", v, kPedStreamFlags);
			Fn<StreamRequest_t>(kStreamRequest)(&g_swap.req, &g_swap.value, (void*)(g_base + kStreamCtxDefault), 0, kPedStreamFlags, 1, 0, g_swapAux);
			g_swap.streamed = true;
			g_swap.phase = SwapPhase::Loading;
			g_swap.phaseMs = NowMs();
			SwapStatus("loading %08llx.. (stream req %04x)", (unsigned long long)(target >> 32), g_swap.req);
			return;
		}
		if (g_swapNoLoad.load()) { SwapStatus("no load step: calling setter now"); SwapCallCandidate(); return; }

		NativeInvoker::Call r(kNatRequestModel);
		bool req = r.Arg(target).Run();
		g_swap.req = 0;
		g_swap.phase = SwapPhase::Loading;
		g_swap.phaseMs = NowMs();
		SwapStatus("loading %08llx.. (native %d, stream req %04x)", (unsigned long long)(target >> 32), (int)req, g_swap.req);
	}

	void StepModelSwap(uint64_t)
	{
		StepOldPedCleanup(NowMs());
		StepOldPedCheck(NowMs());

		uint64_t now = NowMs();
		if (now < g_swap.phaseMs) now = g_swap.phaseMs;
		if (g_swap.phase == SwapPhase::Loading && kSwapTries[g_swap.attempt].kind == SK::SpawnControl) {
			bool ready = (g_swap.req & 0x3FFF) && Fn<StreamReady_t>(kStreamReadyA)(&g_swap.req) && Fn<StreamReady_t>(kStreamReadyB)(&g_swap.req);
			if (ready) {
				Log("Gta6: model swap: model %016llx streamed in after %llu ms", (unsigned long long)g_swap.hash,
					(unsigned long long)(now - g_swap.phaseMs));
				SwapCreate();
			} else if (now - g_swap.phaseMs > 10000) {
				SwapStatus("load timed out (stream req %04x), nothing spawned", g_swap.req);
				SwapFail();
			}
			return;
		}
		if (g_swap.phase == SwapPhase::Creating) {
			uint8_t* obj = ResolvePed(g_swap.newHandle);
			if (!obj) {

				uint8_t* pool = *(uint8_t* volatile*)(g_base + kPedPool);
				if (pool && Readable((uint64_t)pool, 0x30)) {
					uint8_t* base = *(uint8_t**)pool;
					uint32_t stride = *(uint32_t*)(pool + 8), cap = *(uint32_t*)(pool + 0xC);
					uint32_t slot = g_swap.newHandle & 0x1FFFF;
					if (base && stride && slot < cap) {
						uint8_t* cand = base + (uint64_t)slot * stride;
						if (Readable((uint64_t)cand, 0xA0)) {
							uint32_t stored = *(uint32_t*)(cand + 0x9C);
							static uint32_t s_loggedFor = 0;
							if (s_loggedFor != g_swap.newHandle) {
								s_loggedFor = g_swap.newHandle;
								Log("Gta6: model swap: slot %05x holds handle %08x type byte %u (wanted %08x)", slot, stored, cand[0x30], g_swap.newHandle);
							}
							if (((stored ^ g_swap.newHandle) & 0x1FFFF) == 0 && ((stored >> 17) & 0x1F) == 3) {
								obj = cand;
								g_swap.newHandle = stored;
							}
						}
					}
				}
			}
			if (obj) {
				uint8_t* me = PlayerPed();
				if (me) {
					float x, y, z;
					GetPos(me, &x, &y, &z);
					const float* f = (const float*)(me + 0x50);
					Log("Gta6: model swap: placing new ped %p next to me", obj);
					SetPos(obj, x + 1.5f * f[0], y + 1.5f * f[1], z);
				}
				g_swap.phase = SwapPhase::Switch;
				g_swap.phaseMs = now;
			} else if (now - g_swap.phaseMs > 1500) {

				uint8_t* me = PlayerPed();
				uint8_t* arch = ArchOf(g_swap.hash);
				uint8_t* spawned = (me && arch) ? Gta6More::FindPedWithArchetype(arch, me) : nullptr;
				bool sane = false;
				if (spawned && Readable((uint64_t)spawned, 0xA0)) {
					float px, py, pz; GetPos(spawned, &px, &py, &pz);
					sane = px == px && py == py && pz == pz && (px != 0.f || py != 0.f);
				}
				if (spawned && sane) {
					g_swap.newHandle = *(uint32_t*)(spawned + 0x9C);
					Log("Gta6: model swap: new ped found by model (handle %08x) - placing, then taking control", g_swap.newHandle);
					SwapStatus("spawned: switching into %08x", g_swap.newHandle);
					float x, y, z;
					GetPos(me, &x, &y, &z);
					const float* f = (const float*)(me + 0x50);
					SetPos(spawned, x + 1.5f * f[0], y + 1.5f * f[1], z);
					g_swap.phase = SwapPhase::Switch;
					g_swap.phaseMs = now;
				} else if (now - g_swap.phaseMs > 4000) {
					SwapStatus("new ped %08x never appeared in the pool", g_swap.newHandle);
					SwapFail();
				}
			}
			return;
		}
		if (g_swap.phase == SwapPhase::Switch) {
			if (now - g_swap.phaseMs >= 250) SwapTakeControl();
			return;
		}
		if (g_swap.phase == SwapPhase::Cleanup) {
			if (now - g_swap.phaseMs < 1500) return;
			uint8_t* me = PlayerPed();
			uint8_t* old = ResolvePed(g_swap.beforeHandle);
			if (old && old == g_swap.beforePed && old != me) {
				Log("Gta6: model swap: deleting old ped %p (%08x)", old, g_swap.beforeHandle);
				bool q = Gta6More::DeleteEntity(old);
				SwapStatus("switched; old ped %s", q ? "removed" : "kept (delete refused)");
			}
			g_swap.phase = SwapPhase::Idle;
			return;
		}
		if (g_swap.phase == SwapPhase::Loading) {
			if (SwapModelLoaded()) {
				Log("Gta6: model swap: model %016llx loaded after %llu ms", (unsigned long long)g_swap.hash,
					(unsigned long long)(now - g_swap.phaseMs));
				if (kSwapTries[g_swap.attempt].kind == SK::LoadOnly) {
					SwapStatus("model loaded (%llu ms)", (unsigned long long)(now - g_swap.phaseMs));
					g_swap.phase = SwapPhase::Idle;
					return;
				}
				SwapCallCandidate();
			} else if (now - g_swap.phaseMs > 10000) {
				SwapStatus("load timed out (stream req %04x), candidate NOT called", g_swap.req);
				if (g_swap.req & 0x3FFF) Fn<StreamRelease_t>(kStreamRelease)(&g_swap.req);
				g_swap.phase = SwapPhase::Idle;
			}

		} else if (g_swap.phase == SwapPhase::Verify && now - g_swap.phaseMs > 1000) {
			uint8_t* ped = PlayerPed();
			uint64_t after = ModelHashOfEntity(ped);
			bool changed = after && after != g_swap.beforeHash;
			SwapStatus("%s: %s (ped %s)", kSwapTries[g_swap.attempt].name, changed ? "MODEL CHANGED" : "no change",
				ped != g_swap.beforePed ? "object changed" : "same object");
			Log("Gta6: model swap: before %016llx after %016llx ped %p -> %p", (unsigned long long)g_swap.beforeHash,
				(unsigned long long)after, g_swap.beforePed, ped);
			SK k = kSwapTries[g_swap.attempt].kind;
			bool control = k == SK::SpawnControl || k == SK::ControlModel || k == SK::ControlNearest;
			if (control && ped != g_swap.beforePed && g_swapRemoveOld.load()) { g_swap.phase = SwapPhase::Cleanup; g_swap.phaseMs = now; }
			else g_swap.phase = SwapPhase::Idle;

		}
	}

	void Run(const Action& a)
	{
		switch (a.op) {
		case Op::HealRepair: {
			uint8_t* ped = PlayerPed();
			Fn<Void_t>(kCheat2_HealRepair)();
			if (ped) Fn<Handle_t>(kHealthRestore)(*(uint32_t*)(ped + 0x9C));
			uint8_t* veh = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
			if (veh) Fn<Obj_t>(kVehicleFix)(veh);
			break;
		}
		case Op::SetWanted: {
			uint8_t* ped = PlayerPed();
			if (ped) Fn<SetWanted_t>(kSetPlayerWanted)(ped, (int)a.arg, 1, 1, 1);
			break;
		}
		case Op::SpawnModel:
			if (a.arg >= 0 && a.arg < kVehicleModelCount) {
				if (g_spawn.active && g_spawnIsPreview) {
					if (g_spawn.req & 0x3FFF) Fn<StreamRelease_t>(kStreamRelease)(&g_spawn.req);
					g_spawn.active = false;
					g_spawnIsPreview = false;
					g_previewModel = -1;
				}
				g_spawnModelIdx = (int)a.arg;
				g_previewSuppress = (int)a.arg;
				StartSpawn(kVehicleModels[a.arg].hash, kVehicleModels[a.arg].name);
			}
			break;
		case Op::GiveItem: {

			uint8_t* ped = PlayerPed();
			if (ped && a.arg >= 0 && a.arg < g_itemCount.load()) {
				GiveItemUnlocked(ped, g_items[a.arg], kGiveDefault, 1, 0xC0000001);
				NativeInvoker::Ref me = PlayerRef();
				NativeInvoker::Call r(0x9827464987FCF387ull); r.Arg(me).Arg(1).Run();
				NativeInvoker::Call w(0xAB6883F352096D4Dull); w.Arg(me).Arg((uint64_t)g_items[a.arg]).Arg(1).Arg(0).Arg(0).Arg(0).Arg(0).Run();
			}
			break;
		}
		case Op::GiveCash: {
			uint8_t* ped = PlayerPed();
			if (ped) GiveItem(ped, kCurrencyCash, (uint32_t)a.arg);
			break;
		}
		case Op::TeleportUp:      { uint8_t* p = PlayerPed(); if (p) Teleport(p, false); break; }
		case Op::TeleportForward: { uint8_t* p = PlayerPed(); if (p) Teleport(p, true); break; }
		case Op::ServiceCheck:    ServiceCheck(); break;

		case Op::TeleportNearestPed: {
			uint8_t* ped = PlayerPed();
			uint8_t* other = ped ? Gta6More::NearestPedObject(ped) : nullptr;
			if (!other) { Log("Gta6: teleport to nearest ped: none within 50 m"); break; }
			float x, y, z; GetPos(other, &x, &y, &z);
			Log("Gta6: teleport to nearest ped %p at %.1f %.1f %.1f", other, x, y, z);
			TeleportTo(x + 1.0f, y, z);
			break;
		}
		case Op::WarpNearestCar: {
			uint8_t* ped = PlayerPed();
			if (!ped) break;
			g_warpTry = {};
			g_warpTry.skip[g_warpTry.nSkip++] = *(uint8_t* volatile*)(g_base + kLocalPlayerVeh);
			StartWarpTry(ped);
			break;
		}
		case Op::NatWarpLast: {
			if (!g_lastVehRef.Valid()) { Log("Gta6: native warp: no last vehicle yet"); break; }
			NativeInvoker::Call w(0xEE3A097B6582F6EBull);
			w.Arg(PlayerRef()).Arg(g_lastVehRef).Arg(-1).Run();
			Log("Gta6: native warp last %016llx/%016llx", (unsigned long long)g_lastVehRef.lo, (unsigned long long)g_lastVehRef.hi);
			break;
		}
		case Op::NatFreezeSelf: {
			NativeInvoker::Call c(0x294E68AB82610485ull);
			c.Arg(PlayerRef()).Arg(a.arg != 0).Run();
			break;
		}
		case Op::NatFreezeVehicle:
		case Op::NatVehicleNoDamage: {
			NativeInvoker::Ref v = RefOf(*(uint8_t* volatile*)(g_base + kLocalPlayerVeh));
			if (!v.Valid()) { Log("Gta6: native: no vehicle"); break; }
			if (a.op == Op::NatFreezeVehicle) {
				if (a.arg) { NativeInvoker::Call z(0x91692E90E3664484ull); z.Arg(v).Arg(NativeInvoker::Vec3{ 0, 0, 0, 0 }).Run(); }
				NativeInvoker::Call c(0x294E68AB82610485ull); c.Arg(v).Arg(a.arg != 0).Run();
			}
			else {
				NativeInvoker::Call c(0x46F179E0F2F92ADDull);
				c.Arg(v).Arg(a.arg == 0).Run();
				NativeInvoker::Call i(0x3BD903475A3C78C9ull);
				i.Arg(v).Arg(a.arg != 0).Run();
			}
			break;
		}
		case Op::NatPoliceOff: {
			NativeInvoker::Call c(0x11DC91E6D75B42D3ull);
			c.Arg(a.arg ? 0 : 5).Run();
			if (a.arg) { uint8_t* p = PlayerPed(); if (p) Fn<SetWanted_t>(kSetPlayerWanted)(p, 0, 1, 1, 1); }
			break;
		}
		case Op::NatTimeScale: {
			NativeInvoker::Call c(0xE43A0FAFD2A6321Aull);
			c.Arg((float)a.arg / 100.0f).Run();
			break;
		}
		case Op::NatPedIdCheck: {
			NativeInvoker::Call a1(0x6471F11FF69D8A77ull); a1.Run();
			NativeInvoker::Ref r1 = a1.Get<NativeInvoker::Ref>(), r2 = PlayerRef();
			NativeInvoker::Call c(0x6C660BB25792A0F9ull); c.Arg(r2).Arg(true).Run();
			NativeInvoker::Vec3 p = c.Get<NativeInvoker::Vec3>();
			float x, y, z; uint8_t* me = PlayerPed(); if (me) GetPos(me, &x, &y, &z); else x = y = z = 0;
			Log("Gta6: native check: PLAYER_PED_ID %016llx/%016llx vs GET_PLAYER_PED %016llx/%016llx; coords %.1f %.1f %.1f (menu %.1f %.1f %.1f)",
				(unsigned long long)r1.lo, (unsigned long long)r1.hi, (unsigned long long)r2.lo, (unsigned long long)r2.hi, p.x, p.y, p.z, x, y, z);
			break;
		}
		case Op::NatRepair: {
			NativeInvoker::Ref v = RefOf(*(uint8_t* volatile*)(g_base + kLocalPlayerVeh));
			if (!v.Valid()) { Log("Gta6: native repair: no vehicle"); break; }
			NativeInvoker::Call c(0x562E51A9867EED7Dull); c.Arg(v).Run();
			Log("Gta6: native repair done");
			break;
		}
		case Op::NatFullHeal: {
			NativeInvoker::Call c(0x76405DE098A97F2Full); c.Arg(PlayerRef()).Arg(1.0f).Run();
			Log("Gta6: native full heal");
			break;
		}
		case Op::NatPlayerInvincible: {
			NativeInvoker::Call c(0x3CDC5451252F7504ull); c.Arg(PlayerRef()).Arg(a.arg != 0).Run();
			Log("Gta6: native player invincible %d", (int)(a.arg != 0));
			break;
		}
		case Op::NatClockHour: {
			NativeInvoker::Call c(0x04D21127C5AD3A60ull);
			c.Arg((int)a.arg).Arg(0).Arg(0).Arg(0).Run();
			Log("Gta6: native clock -> %02d:00", (int)a.arg);
			break;
		}
		case Op::NatPauseClock: {
			static int s_msPerMin = 0;
			if (a.arg) {
				NativeInvoker::Call g(0x9AFE13AD1B3472EDull); g.Run();
				int cur = g.Get<int>();
				if (cur > 0 && cur < 0x7FFFFFFF) s_msPerMin = cur;
				NativeInvoker::Call c(0xB7253097FB1124C7ull); c.Arg(0x7FFFFFFF).Run();
				Log("Gta6: native pause clock (was %d ms/min)", cur);
			} else {
				NativeInvoker::Call c(0xB7253097FB1124C7ull); c.Arg(s_msPerMin > 0 ? s_msPerMin : 2000).Run();
				Log("Gta6: native unpause clock -> %d ms/min", s_msPerMin > 0 ? s_msPerMin : 2000);
			}
			break;
		}
		case Op::NatVehCheck: {
			NativeInvoker::Ref me = PlayerRef();
			NativeInvoker::Call u(0x1BAF6545A8D34CFDull); u.Arg(me).Run();
			NativeInvoker::Ref v1 = u.Get<NativeInvoker::Ref>();
			NativeInvoker::Call l(0xE5D157829F6B52FEull); l.Arg(me).Arg(true).Run();
			NativeInvoker::Ref v2 = l.Get<NativeInvoker::Ref>();
			NativeInvoker::Call i(0x24A8C3D71998EF09ull); i.Arg(me).Arg(0).Run();
			NativeInvoker::Ref mem = RefOf(*(uint8_t* volatile*)(g_base + kLocalPlayerVeh));
			Log("Gta6: native veh check: using %016llx/%016llx last %016llx/%016llx inAny %d mem %016llx/%016llx",
				(unsigned long long)v1.lo, (unsigned long long)v1.hi, (unsigned long long)v2.lo, (unsigned long long)v2.hi,
				i.Get<int>() & 1, (unsigned long long)mem.lo, (unsigned long long)mem.hi);
			break;
		}
		case Op::NatSprint: {

			Log("Gta6: NatSprint is unused");
			break;
		}
		case Op::CustomToken:  CustomToken((int)(a.arg & 0xFFFF), ((a.arg >> 16) & 1) != 0); break;
		case Op::CustomPreset: CustomPresetNext(); break;
		case Op::CustomCommit: CustomCommit(); break;
		case Op::CarTokensLoad: LoadCarTokens(a.arg == 1); break;
		case Op::CarMaxUpgrade: StartMaxUpgrade(a.arg != 0); break;
		case Op::CarTokenApply: ApplyCarToken((int)(a.arg & 0xFFFF), ((a.arg >> 16) & 1) != 0); break;
		case Op::CarHashApply: ApplyCarHash((uint32_t)(a.arg & 0xFFFFFFFF), ((a.arg >> 32) & 1) != 0); break;
		case Op::VehFlip: {
			NativeInvoker::Ref car = CarRef();
			if (!car.Valid()) { Log("Gta6: flip: no car"); break; }

			NativeInvoker::Call hd(0x91D0AAF83DCF226Aull); hd.Arg(car);
			NativeInvoker::Vec3 r{0, 0, hd.Run() ? hd.Get<float>() : 0.0f, 0};
			NativeInvoker::Call c(0x0121BBE16337CEB2ull); c.Arg(car).Arg(r).Arg(2).Arg(true).Run();
			NativeInvoker::Call g(0xFE1F80AD8D9CCCDAull); g.Arg(car).Arg(1).Arg(0).Arg(0).Run();
			break;
		}
		case Op::VehSpin: {
			NativeInvoker::Ref car = CarRef();
			if (!car.Valid()) { Log("Gta6: spin: no car"); break; }
			NativeInvoker::Vec3 w{0, 0, 5.0f, 0};
			NativeInvoker::Call c(0x6C024422F1CAC1EAull); c.Arg(car).Arg(w).Run();
			break;
		}
		case Op::NatTest: {
			RunTestNow((int)(a.arg & 0xFFFF), ((a.arg >> 16) & 1) != 0);
			break;
		}
		case Op::NativeTest: {
			NativeInvoker::Call pid(0x2DFE46C8D8A0DAA1ull);
			pid.Arg(false);
			bool ran = pid.Run();
			NativeInvoker::Ref ped = pid.Get<NativeInvoker::Ref>();
			Log("Gta6: native PLAYER_PED_ID ran %d -> %016llx %016llx", ran, (unsigned long long)ped.lo, (unsigned long long)ped.hi);
			if (ran && ped.Valid()) {
				NativeInvoker::Call inv(0x3BD903475A3C78C9ull);
				inv.Arg(ped).Arg(a.arg != 0);
				Log("Gta6: native 3BD903475A3C78C9(ped, %d) ran %d", (int)(a.arg != 0), inv.Run());
			}
			break;
		}
		case Op::VehicleBoost:    VehiclePush(false); break;
		case Op::VehicleJump:     VehiclePush(true); break;
		case Op::SaveLocation:    { uint8_t* p = PlayerPed(); if (p) SaveLocation(p); break; }
		case Op::GotoLocation: {
			uint8_t* p = PlayerPed();
			if (p && a.arg >= 0 && a.arg < g_locationCount.load()) {
				const Location& l = g_locations[a.arg];
				TeleportTo(l.x, l.y, l.z - 0.5f);
				Log("Gta6: teleport to saved location %d", (int)a.arg + 1);
			}
			break;
		}
		case Op::GiveItemUnlocked: {
			uint8_t* ped = PlayerPed();
			int idx = (int)(a.arg & 0xFFFF), count = (int)(a.arg >> 16);
			if (ped && idx >= 0 && idx < g_itemCount.load()) GiveItemUnlocked(ped, g_items[idx], kGiveDefault, count ? count : 1);
			break;
		}
		case Op::GiveCashUnlocked: {
			uint8_t* ped = PlayerPed();
			if (ped) GiveDiagnostics(ped);
			break;
		}
		case Op::WantedUp:     Fn<Void_t>(kCheat3_WantedUp)(); break;
		case Op::WantedDown:   Fn<Void_t>(kCheat4_WantedDown)(); break;
		case Op::NextWeather:  Fn<Void_t>(kCheat6_Weather)(); break;
		case Op::SetHour:
			Fn<SetTime_t>(kClockSetTime)((int)a.arg, 0, 0);
			g_frozenH = (int)a.arg; g_frozenM = 0;
			break;
		case Op::SpawnVehicle:
			if (a.arg >= 0 && a.arg < kVehicleCount) StartSpawn(kCheatVehicles[a.arg], "cheat vehicle");
			break;
		case Op::SpawnByName: SpawnByNameNow((int)a.arg); break;
		case Op::ModelSwap:   StartModelSwap(a.arg); break;
		case Op::ListPedModels: BuildPedModelList(); break;
		case Op::Anim:        Gta6More::AnimRun(PlayerPed(), a.arg); break;
		}
		Log("Gta6: ran op %d arg %lld", (int)a.op, (long long)a.arg);
	}
}

bool Init(uint64_t ebootBase, uint64_t ebootEnd)
{
	g_base = ebootBase;
	ScriptHook::AddTick(ScriptTick);
	if (ebootEnd - ebootBase != kExpectedImageSize) {
		Log("Gta6: eboot size 0x%llx != expected 0x%llx - features off",
			(unsigned long long)(ebootEnd - ebootBase), (unsigned long long)kExpectedImageSize);
		g_reason = "unknown game version";
		return false;
	}
	uint64_t table = ebootBase + kCheatTable;
	if (!Readable(table, 16 * 8)) { g_reason = "cheat table unreadable"; Log("Gta6: cheat table unreadable"); return false; }
	const uint64_t* t = (const uint64_t*)table;
	bool ok = t[2] == ebootBase + kCheat2_HealRepair && t[3] == ebootBase + kCheat3_WantedUp &&
		t[4] == ebootBase + kCheat4_WantedDown && t[6] == ebootBase + kCheat6_Weather;
	Log("Gta6: cheat table [2]=%llx [3]=%llx [4]=%llx [6]=%llx -> %s",
		(unsigned long long)t[2], (unsigned long long)t[3], (unsigned long long)t[4], (unsigned long long)t[6],
		ok ? "version OK" : "MISMATCH, features off");
	if (!ok) { g_reason = "unknown game version"; return false; }
	CheckNp();
	Gta6More::Init(ebootBase);
	NativeInvoker::Init(ebootBase);
	g_gateOk = true;
	g_reason = nullptr;
	return true;
}

bool Ready() { return g_gateOk && !g_npSignedIn.load(); }

const char* LockReason()
{
	if (!g_gateOk) return g_reason ? g_reason : "not initialised";
	if (g_npSignedIn.load()) return "online (PSN reachable)";
	return nullptr;
}

void Queue(Op op, int64_t arg)
{
	if (!Ready()) return;
	uint32_t h = g_head.load();
	if (h - g_tail.load() >= 32) return;
	g_queue[h % 32] = { op, arg };
	g_head.store(h + 1);
}

void SetNeverWanted(bool on) { g_neverWanted.store(on); }
void SetGodMode(bool on) { g_godMode.store(on); }
bool GodMode() { return g_godMode.load(); }
void SetNoClip(bool on) { g_noclipOn.store(on); }
void SetInfiniteArmour(bool on) { g_infArmour.store(on); }
void SetSpawnInside(bool on) { g_spawnInside.store(on); }
void RadioCarAudio(float* gain, float* pan, float* muffle, float* dist, bool* inCar)
{
	*gain = g_radGain.load(); *pan = g_radPan.load(); *muffle = g_radMuffle.load(); *dist = g_radDist.load(); *inCar = g_radInCar.load();
}

uint8_t* FunPed() { return PlayerPed(); }
uint8_t* FunCar() { uint8_t* p = PlayerPed(); return p ? CurrentVehicle(p) : nullptr; }
void FunPos(uint8_t* e, float* x, float* y, float* z) { if (e) GetPos(e, x, y, z); else { *x = *y = *z = 0; } }
void FunSetPos(uint8_t* e, float x, float y, float z) { if (e) SetPos(e, x, y, z); }
void FunNoFall(bool on) { g_funNoFall.store(on); }
void TpNoFall(bool on) { g_tpNoFall.store(on); }
void FunSetVel(uint8_t* e, float vx, float vy, float vz) { if (e) SetVelocity(e, vx, vy, vz); }
void FunFwd(uint8_t* e, float* fx, float* fy, float* fz)
{
	const float* f = e ? (const float*)(e + 0x50) : nullptr;
	*fx = f ? f[0] : 0; *fy = f ? f[1] : 1; *fz = f ? f[2] : 0;
}
void FunRef(uint8_t* e, uint64_t* lo, uint64_t* hi) { NativeInvoker::Ref r = RefOf(e); *lo = r.lo; *hi = r.hi; }
uint8_t* FunResolveCar(uint32_t h) { return ResolveVehicle(h); }
uint8_t* FunResolvePed(uint32_t h) { return ResolvePed(h); }
uint32_t FunHandle(uint8_t* e) { return e ? *(uint32_t*)(e + 0x9C) : 0; }
int FunCarModelCount() { return kVehicleModelCount; }
int FunNearby(int type, float x, float y, float z, float r, uint8_t** out, int cap)
{
	uint64_t off = type == 2 ? 0xE799510 : 0xE799518;
	uint8_t* pool = *(uint8_t* volatile*)(g_base + off);
	if (!pool || !Readable((uint64_t)pool, 0x30)) return 0;
	uint8_t* base = *(uint8_t**)pool;
	uint32_t stride = *(uint32_t*)(pool + 8), poolCap = *(uint32_t*)(pool + 0xC);
	uint32_t* gens = *(uint32_t**)(pool + 0x20);
	if (!base || !stride || !poolCap || poolCap > 20000 || !gens) return 0;
	if (!Readable((uint64_t)base, (uint64_t)stride * poolCap) || !Readable((uint64_t)gens, 4ull * poolCap)) return 0;
	uint8_t* me = PlayerPed();
	uint8_t* myCar = me ? CurrentVehicle(me) : nullptr;
	int n = 0;
	for (uint32_t slot = 0; slot < poolCap && n < cap; slot++) {
		uint8_t* obj = base + (uint64_t)slot * stride;
		uint32_t want = ((gens[slot] * 32) & 0xFFC00000) | slot | ((uint32_t)(type & 0x1F) << 17);
		if (*(uint32_t*)(obj + 0x9C) != want || obj[0x30] != (uint8_t)type) continue;
		if (obj == me || obj == myCar) continue;
		float ex, ey, ez;
		GetPos(obj, &ex, &ey, &ez);
		float dx = ex - x, dy = ey - y, dz = ez - z;
		if (dx * dx + dy * dy + dz * dz > r * r) continue;
		out[n++] = obj;
	}
	return n;
}

static bool FunModelRisky(const char* n)
{
	static const char* const kBad[] = { "_dmg", "_frag", "crusher", "crane", "digger", "bulldozer", "forklift",
		"telehandler", "dump", "tiptruck", "rubble", "mobilityscooter", "wheelchair", "airtug", "airbus", "crawler",
		"tractor", "furrow", "lazer", "jet", "shamal", "nimbus", "mammatus", "duster", "buzzard", "cargobob",
		"maverick", "polmav", "supervolito", "valkyrie", "annihilator", "swift", "volatus", "mallard", "rhino",
		"apc", "hauler", "packer", "phantom", "reclaimer" };
	char low[48]; int i = 0;
	for (; n[i] && i < 47; i++) low[i] = (n[i] >= 'A' && n[i] <= 'Z') ? n[i] + 32 : n[i];
	low[i] = 0;
	for (const char* b : kBad) if (strstr(low, b)) return true;
	return false;
}
bool FunSpawnCar(int m, float px, float py, float pz, float vx, float vy, float vz)
{
	if (g_funReq.load() || g_fun.armed) return false;
	for (int k = 0; k < kVehicleModelCount && m >= 0 && m < kVehicleModelCount && FunModelRisky(kVehicleModels[m].name); k++)
		m = m + 1 >= kVehicleModelCount ? 2 : m + 1;
	g_funModel = m;
	g_funP[0] = px; g_funP[1] = py; g_funP[2] = pz;
	g_funV[0] = vx; g_funV[1] = vy; g_funV[2] = vz;
	g_funReq.store(true);
	return true;
}
float SpeedMph() { return g_speedMph.load(); }
float EngineRpm() { return g_rpm.load(); }
int Gear() { return g_gear.load(); }
uint32_t Warnings() { return g_warn.load(); }
uint32_t WarningLights(uint64_t msInCar)
{
	uint32_t m = g_lights.load();
	if (msInCar < 6000) m |= 1u << 6;
	float f = g_fuel.load();
	if (f >= 0 && f < 0.15f) m |= 1u << 10;
	return m;
}
bool InVehicle() { return g_inVehicle.load(); }
float EngineHealth01() { return g_engineHealth.load(); }
float Fuel01() { return NowMs() - g_realMs.load() < 500 ? g_fuel.load() : -1.0f; }
bool EngineOn() { return NowMs() - g_realMs.load() > 500 || g_engineOn.load(); }
double OdometerMiles() { return g_odoMiles.load(); }
double TripMiles() { return g_tripMiles.load(); }
void PreviewHover(int idx)
{
	g_previewWant.store(idx >= 0 && idx < kVehicleModelCount ? idx : -1);
	g_previewSeenMs.store(NowMs());
}
void SetInfiniteStamina(bool on) { g_infStamina.store(on); }
int TestCount() { return kTestCount; }
const char* TestName(int i) { return i >= 0 && i < kTestCount ? kTests[i].name : ""; }
bool TestIsToggle(int i)
{
	if (i < 0 || i >= kTestCount) return false;
	TK k = kTests[i].kind;
	return k == TK::PedBool || k == TK::PedFlag || k == TK::VehBool || k == TK::PedVisible || k == TK::PedOutline ||
		k == TK::PedAmmo || k == TK::Density || k == TK::VehCollision || k == TK::VehVisible;
}
int CustomTokenCount() { return kTokenCount; }
const char* CustomTokenName(int i) { return i >= 0 && i < kTokenCount ? kTokens[i].name : ""; }
void SetFreeShopping(bool on) { g_freeShop.store(on); }
void SetKeepCash(bool on) { g_keepCash.store(on); }
int FreeShopPrices() { return g_freeShopShown.load(); }
int CarTokenCount() { return g_carTokenCount.load(); }
void SetCarOptionsActive() { g_carOptsActiveMs.store(NowMs()); }
int CarSlotOptions(uint32_t slot, uint32_t* out, int cap)
{
	int n = 0, na = s_allCount.load();
	if (!s_allOpts || !g_carTokenCount.load()) return 0;
	for (int i = 0; i < na && n < cap; i++) if (s_allOpts[i].cat == slot) out[n++] = s_allOpts[i].hash;
	return n;
}
uint32_t CarAppliedInSlot(uint32_t slot)
{
	int n = g_appliedRawN.load();
	for (int i = 0; i < n && i < 128; i++) if (g_appliedRaw[i].slot == slot) return g_appliedRaw[i].hash;
	return 0;
}
int CarGroupCount() { return g_carGroupCount.load(); }
const char* CarGroupName(int g) { return g >= 0 && g < g_carGroupCount.load() ? g_carGroups[g].name : ""; }
int CarGroupFirst(int g) { return g >= 0 && g < g_carGroupCount.load() ? g_carGroups[g].first : 0; }
int CarGroupSize(int g) { return g >= 0 && g < g_carGroupCount.load() ? g_carGroups[g].count : 0; }

const char* CarTokenName(int i)
{
	static char buf[64];
	if (i < 0 || i >= g_carTokenCount.load()) return "";
	if (g_carOptLabel && g_carOptLabel[i][0]) return g_carOptLabel[i];
	const char* nm = TokenNameOf(g_carOpts[i].hash);
	if (nm) return nm;
	snprintf(buf, sizeof(buf), "Option %08X (group %04X)", g_carOpts[i].hash, g_carOpts[i].cat >> 16);
	return buf;
}
bool CarTokenApplied(int i) { return i >= 0 && i < g_carTokenCount.load() && g_carApplied[i]; }
const char* CarStatusLine() { return g_carStatus; }
void RunTest(int i, bool on) { Queue(Op::NatTest, (int64_t)(i & 0xFFFF) | ((int64_t)(on ? 1 : 0) << 16)); }
void SetSeat(int seat) { g_seat.store(seat); }
void SetTimeScale(int percent) { g_timeScale.store(percent < 1 ? 1 : (percent > 100 ? 100 : percent)); }
void SetEmptyCity(bool on) { g_emptyCity.store(on); }
void SetTest(Test t, bool on) { if ((int)t < (int)Test::Count) g_tests[(int)t].store(on); }

void SetSuperJump(bool on) { g_superJump.store(on); }
void SetVehicleGod(bool on) { g_vehGod.store(on); }
void SetInfiniteClip(bool on) { g_infClip.store(on); }
void SetInfiniteAmmo(bool on) { g_infAmmo.store(on); }
void SetWantedLock(int level) { g_wantedLock.store(level); }
void SetEntityVelocity(uint8_t* ent, float vx, float vy, float vz) { SetVelocity(ent, vx, vy, vz); }
void TeleportDirect(float x, float y, float z)
{
	if (g_gateOk && PlayerPed()) { Lab::TeleportSafe(x, y, z); return; }
	g_tpX = x; g_tpY = y; g_tpZ = z; g_tpReq.store(true);
}
void TeleportTo(float x, float y, float z) { if (!Lab2::TeleportCamStart(x, y, z)) TeleportDirect(x, y, z); }
void SetFlagGroup(FlagGroup g, bool on) { g_groupReqOn.store(on); g_groupReq.store((int)g); }
void SetConfigFlag(int id, bool on) { if (id >= 0 && id < 1116) { g_flagReqOn.store(on); g_flagReq.store(id); } }
bool GetConfigFlag(int id)
{
	uint8_t* ped = PlayerPed();
	if (!ped || id < 0 || id >= 1116) return false;
	uint8_t* f = Fn<PedFlags_t>(kPedFlags)(*(uint32_t*)(ped + 0x9C));
	return f && ((*(uint32_t*)(f + 0x10 + 4 * (id >> 5)) >> (id & 31)) & 1);
}

int LocationCount() { return g_locationCount.load(); }
void LocationText(int i, char* out, int cap)
{
	if (i < 0 || i >= g_locationCount.load()) { out[0] = 0; return; }
	snprintf(out, cap, "%d: %.0f, %.0f, %.0f", i + 1, g_locations[i].x, g_locations[i].y, g_locations[i].z);
}

int ItemCount() { return g_itemCount.load(); }
uint32_t ItemHash(int index) { return index >= 0 && index < g_itemCount.load() ? g_items[index] : 0; }
uint32_t LastGiveResult() { return g_lastGive.load(); }

const char* ItemName(uint32_t hash)
{
	for (int i = 0; i < kItemNameCount; i++) if (kItemNames[i].hash == hash) return kItemNames[i].name;
	return nullptr;
}

void SetFreezeTime(bool on)
{
	g_freezeArmed = false;
	g_freezeTime.store(on);
}

namespace {

	uint32_t g_giveRing[128];
	std::atomic<uint32_t> g_giveHead{0}, g_giveTail{0};
	uint64_t g_lastGiveMs = 0;

	std::atomic<bool> g_garageReq{false}, g_garageDone{false};
	uint64_t g_garageModel = 0;
	uint32_t g_garageParts[128];
	int g_garagePartN = 0;

	std::atomic<uint64_t> g_spawnHashReq{0};

	std::atomic<int> g_hBrake{100}, g_hSteer{100}, g_hRide{0};
	std::atomic<bool> g_hDrift{false};
	uint64_t g_hNextMs = 0;
	char g_hStatus[64] = "";
	struct HField { uint32_t type; uint16_t arrOff, stride, field; bool perWheel; };
	const HField kHFields[5] = {
		{ 0x0A6B25B0u, 0, 0, 0xB4, false },
		{ 0x0A6B25B0u, 0, 0, 0x08, false },
		{ 0x0A6B25F0u, 0x08, 0xF0, 0x9C, true },
		{ 0x0A6B25B0u, 0x1F8, 0x34, 0x24, true },
		{ 0x0A6B25B0u, 0x1F8, 0x34, 0x28, true },
	};
	struct HSaved { float* p[4]; float stock[4]; int n; };
	HSaved g_hSaved[5];
	uint8_t* g_hVeh = nullptr;
	uint32_t g_hVehId = 0;

	uint8_t* HandlingObject(uint8_t* veh, uint32_t type)
	{
		Fn<Obj_t>(kLock)((uint8_t*)(g_base + kScriptLock));
		uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(0x65A6C0)(*(uint32_t*)(veh + 0x9C));
		Fn<Obj_t>(kUnlock)((uint8_t*)(g_base + kScriptLock));
		if (!comp || !Readable((uint64_t)comp, 0x30)) return nullptr;
		uint8_t** arr = *(uint8_t***)(comp + 0x28);
		uint32_t n = *(uint32_t*)(comp + 0x24);
		if (!arr || n > 64 || !Readable((uint64_t)arr, 8ull * n)) return nullptr;
		for (uint32_t i = 0; i < n; i++)
			if (arr[i] && Readable((uint64_t)arr[i], 4) && *(uint32_t*)arr[i] == type) return arr[i];
		return nullptr;
	}
	int HandlingPtrs(uint8_t* veh, const HField& f, float** out)
	{
		uint8_t* o = HandlingObject(veh, f.type);
		if (!o) return 0;
		if (!f.perWheel) {
			if (!Readable((uint64_t)o + f.field, 4)) return 0;
			out[0] = (float*)(o + f.field);
			return 1;
		}
		if (!Readable((uint64_t)o + f.arrOff, 10)) return 0;
		uint8_t* a = *(uint8_t**)(o + f.arrOff);
		uint16_t n = *(uint16_t*)(o + f.arrOff + 8);
		if (n > 4) n = 4;
		if (!a || !Readable((uint64_t)a, (uint64_t)f.stride * n)) return 0;
		for (int i = 0; i < n; i++) out[i] = (float*)(a + (uint64_t)f.stride * i + f.field);
		return n;
	}
	bool HVehAlive() { return g_hVeh && Readable((uint64_t)g_hVeh, 0xA0) && g_hVeh[0x30] == 2 && *(uint32_t*)(g_hVeh + 0x9C) == g_hVehId; }
	void HandlingRestore()
	{
		if (HVehAlive())
			for (int k = 0; k < 5; k++)
				for (int i = 0; i < g_hSaved[k].n; i++) if (Readable((uint64_t)g_hSaved[k].p[i], 4)) *g_hSaved[k].p[i] = g_hSaved[k].stock[i];
		for (int k = 0; k < 5; k++) g_hSaved[k].n = 0;
		g_hVeh = nullptr; g_hVehId = 0;
	}
	void StepHandling(uint8_t* ped, uint64_t now)
	{
		if (now < g_hNextMs) return;
		g_hNextMs = now + 500;
		bool active = g_hBrake.load() != 100 || g_hSteer.load() != 100 || g_hRide.load() != 0 || g_hDrift.load();
		uint8_t* veh = ped ? CurrentVehicle(ped) : nullptr;
		if (!active || !veh || veh != g_hVeh || *(uint32_t*)(veh + 0x9C) != g_hVehId) {
			if (g_hVeh) { HandlingRestore(); snprintf(g_hStatus, sizeof(g_hStatus), "handling back to stock"); Log("[lab] handling restored"); }
			if (!active || !veh) return;

			g_hVeh = veh; g_hVehId = *(uint32_t*)(veh + 0x9C);
			int found = 0;
			for (int k = 0; k < 5; k++) {
				float* p[4];
				int n = HandlingPtrs(veh, kHFields[k], p);
				g_hSaved[k].n = n;
				for (int i = 0; i < n; i++) { g_hSaved[k].p[i] = p[i]; g_hSaved[k].stock[i] = *p[i]; }
				found += n;
			}
			Log("[lab] handling: car %p, %d values found (brake %d, steer %d, ride %d, grip %d)", veh, found,
				g_hSaved[0].n, g_hSaved[1].n, g_hSaved[2].n, g_hSaved[3].n);
			snprintf(g_hStatus, sizeof(g_hStatus), found ? "handling: %d values on this car" : "handling: not found on this car", found);
		}
		float mul[5] = { g_hBrake.load() / 100.0f, g_hSteer.load() / 100.0f, g_hRide.load() / 100.0f,
			g_hDrift.load() ? 0.6f : 1.0f, g_hDrift.load() ? 0.4f : 1.0f };
		for (int k = 0; k < 5; k++)
			for (int i = 0; i < g_hSaved[k].n; i++) {
				float v = k == 2 ? g_hSaved[k].stock[i] + mul[k] : g_hSaved[k].stock[i] * mul[k];
				if (*g_hSaved[k].p[i] != v) *g_hSaved[k].p[i] = v;
			}
	}

	void StepLab2Engine(uint8_t* ped, uint64_t now)
	{

		if (g_giveTail.load() != g_giveHead.load() && now - g_lastGiveMs >= 150) {
			g_lastGiveMs = now;
			uint32_t t = g_giveTail.load();
			uint32_t h = g_giveRing[t & 127];
			g_giveTail.store(t + 1);
			GiveItemUnlocked(ped, h, kGiveDefault, 1, 0xC0000001);
		}
		if (g_garageReq.exchange(false)) {
			uint8_t* veh = CurrentVehicle(ped);
			g_garageModel = 0; g_garagePartN = 0;
			if (veh) {
				g_garageModel = ModelHashOfEntity(veh);
				ReadApplied(veh, true);
				int n = g_appliedRawN.load();
				for (int i = 0; i < n && i < 128; i++) g_garageParts[g_garagePartN++] = g_appliedRaw[i].hash;
			}
			Log("[lab] garage read: car %p model %016llx, %d parts", veh, (unsigned long long)g_garageModel, g_garagePartN);
			g_garageDone.store(true);
		}
		uint64_t sh = g_spawnHashReq.exchange(0);
		if (sh) {
			if (g_spawn.active) Log("[lab] spawn by hash: a spawn is already running");
			else { g_spawnModelIdx = -1; g_spawnIsPreview = false; g_seatNextSpawn = true; StartSpawn(sh, "garage car"); if (!g_spawn.active) g_seatNextSpawn = false; }
		}
		StepHandling(ped, now);
	}
}

void RequestGiveHash(uint32_t hash)
{
	uint32_t h = g_giveHead.load();
	if (h - g_giveTail.load() >= 128) return;
	g_giveRing[h & 127] = hash;
	g_giveHead.store(h + 1);
}
int PendingGives() { return (int)(g_giveHead.load() - g_giveTail.load()); }
void RequestGarageRead() { g_garageDone.store(false); g_garageReq.store(true); }
bool GarageReadDone(uint64_t* model, uint32_t* parts, int cap, int* n)
{
	if (!g_garageDone.exchange(false)) return false;
	*model = g_garageModel;
	int k = g_garagePartN < cap ? g_garagePartN : cap;
	for (int i = 0; i < k; i++) parts[i] = g_garageParts[i];
	*n = k;
	return true;
}
void RequestSpawnHash(uint64_t model) { g_spawnHashReq.store(model); }
void SetHandling(int brakePct, int steerPct, int rideCm, bool drift)
{
	g_hBrake.store(brakePct); g_hSteer.store(steerPct); g_hRide.store(rideCm); g_hDrift.store(drift);
}
const char* HandlingStatus() { return g_hStatus; }

void OnGameThread()
{
	if (!g_gateOk) return;
	Movies::Step();
	uint64_t now = NowMs();
	if (now - g_lastNpCheckMs > 5000) { g_lastNpCheckMs = now; CheckNp(); }
	if (g_npSignedIn.load()) { g_tail.store(g_head.load()); return; }

	uint8_t* ped = PlayerPed();
	int* clock = (int*)(g_base + kGameClock);
	g_status.ped = (uint64_t)ped;
	g_status.handle = ped ? *(uint32_t*)(ped + 0x9C) : 0;
	g_status.wanted = ReadWanted(ped);
	g_status.hour = clock[4];
	g_status.minute = clock[5];

	if (!ped) return;

	static bool s_scriptHookTried = false;
	if (!s_scriptHookTried) { s_scriptHookTried = true; ScriptHook::Install(); }

	LoadItems();
	if (!g_locationsLoaded) LoadLocations();
	StepGod(ped, now);
	StepLife(ped);
	if (g_infArmour.load() && now - g_lastArmourMs > 2000) { g_lastArmourMs = now; Fn<Void_t>(kCheat2_HealRepair)(); }
	StepSeat(ped, now);
	StepPreview(now);
	StepSpeed(now);
	StepRadioSpatial();
	StepLastVehicle();
	StepFreeShop();
	if (g_keepCash.load() && now - g_keepCashMs > 2000) {
		g_keepCashMs = now;
		if (Gta6More::OnHandCash() < 19999) Gta6More::RequestSetCash(false, 19999, false);
	}
	if (g_infStamina.load() && now - g_lastStaminaMs > 500) {
		g_lastStaminaMs = now;
		NativeInvoker::Call c(0x76405DE098A97F2Full); c.Arg(PlayerRef()).Arg(1.0f).Run();
	}
	if (g_densityZero.load())
		for (uint64_t h : kDensityNatives) { NativeInvoker::Call c(h); c.Arg(0.0f).Run(); }
	StepWorld();
	StepTests(ped);
	StepExtras(ped);
	int fr = g_flagReq.exchange(-1);
	if (fr >= 0) { Fn<void (*)(uint8_t*, uint32_t, bool)>(kSetConfigFlag)(ped, (uint32_t)fr, g_flagReqOn.load()); Log("Gta6: config flag %d -> %d", fr, (int)g_flagReqOn.load()); }
	Gta6More::Tick(ped, now);
	if (!Lab::UsingScriptHook()) Lab::Step();
	StepLab2Engine(ped, now);

	while (g_tail.load() != g_head.load()) {
		uint32_t t = g_tail.load();
		Run(g_queue[t % 32]);
		g_tail.store(t + 1);
	}

	if (g_neverWanted.load() && g_status.wanted > 0 && now - g_lastWantedFixMs > 1000) {
		g_lastWantedFixMs = now;
		Fn<SetWanted_t>(kSetPlayerWanted)(ped, 0, 1, 1, 1);
	}
	StepSpawn(now);
	StepModelSwap(now);
	StepCarOptions(now);
	if (g_freezeTime.load()) {
		if (!g_freezeArmed) { g_frozenH = clock[4]; g_frozenM = clock[5]; g_freezeArmed = true; }
		Fn<SetTime_t>(kClockSetTime)(g_frozenH, g_frozenM, 0);
	}
}

Status GetStatus() { return g_status; }

uint64_t ModelHash(const char* name) { return Mm3Lower(name); }

void SpawnByName(const char* name)
{
	uint32_t slot = g_nameNext.fetch_add(1) & 3;
	snprintf(g_nameSlots[slot], sizeof(g_nameSlots[slot]), "%s", name ? name : "");
	Log("Gta6: spawn by name requested: '%s'", g_nameSlots[slot]);
	Queue(Op::SpawnByName, slot);
}

int ModelSwapCount() { return kSwapTryCount; }
const char* ModelSwapName(int i) { return i >= 0 && i < kSwapTryCount ? kSwapTries[i].name : ""; }
const char* ModelSwapStatus() { return g_swapStatus; }
bool ModelSwapBusy() { return g_swap.phase != SwapPhase::Idle; }
static char s_swapName[48];
void SetModelSwapName(const char* name) { snprintf(s_swapName, sizeof(s_swapName), "%s", name ? name : ""); }
void ModelSwapRun(int i, int source)
{
	if (i < 0 || i >= kSwapTryCount) return;
	uint32_t slot = g_swapNameNext.fetch_add(1) & 3;
	snprintf(g_swapNameSlots[slot], sizeof(g_swapNameSlots[slot]), "%s", s_swapName);
	Log("Gta6: model swap queued: attempt %d '%s', source %s '%s'", i, kSwapTries[i].name,
		source == 1 ? "typed" : "nearest ped", source == 1 ? s_swapName : "");
	Queue(Op::ModelSwap, (int64_t)(i & 0xFF) | ((int64_t)(source & 0xFF) << 8) | ((int64_t)slot << 16));
}

}

namespace Gta6 {
void RequestPedModelList() { Queue(Op::ListPedModels, 0); }
int PedModelCount() { return g_pedModelCount.load(); }
uint64_t PedModelHash(int i) { return i >= 0 && i < g_pedModelCount.load() ? g_pedModels[i] : 0; }
void SpawnPedNpc(uint64_t hash)
{
	if (!hash) return;
	uint32_t slot = g_swapNameNext.fetch_add(1) & 3;
	g_swapHashSlots[slot] = hash;
	Log("Gta6: spawn NPC queued, model %016llx", (unsigned long long)hash);
	Queue(Op::ModelSwap, (int64_t)(kSwapSpawnIndex & 0xFF) | ((int64_t)2 << 8) | ((int64_t)slot << 16) | ((int64_t)1 << 24));
}

void ModelSwapRunHash(int attempt, uint64_t hash)
{
	if (attempt < 0 || attempt >= kSwapTryCount) return;
	if (!hash && kSwapTries[attempt].kind != SK::ControlNearest) return;
	uint32_t slot = g_swapNameNext.fetch_add(1) & 3;
	g_swapHashSlots[slot] = hash;
	Log("Gta6: model swap queued: attempt %d '%s', list ped %016llx", attempt, kSwapTries[attempt].name, (unsigned long long)hash);
	Queue(Op::ModelSwap, (int64_t)(attempt & 0xFF) | ((int64_t)2 << 8) | ((int64_t)slot << 16));
}
}

namespace Gta6 {
void SetModelSwapNoLoad(bool on) { g_swapNoLoad.store(on); }
int ModelSwapSpawnMethod() { return kSwapSpawnIndex; }
void SetModelSwapRemoveOld(bool on) { g_swapRemoveOld.store(on); }
void SetModelSwapArchClone(bool on) { g_swapArchClone.store(on); }
}

namespace Gta6 {
void SetModelSwapEngineAlways(bool on) { g_swapEngineAlways.store(on); }
}

namespace Gta6 { uint32_t LifeState() { return g_lastLife; } }
