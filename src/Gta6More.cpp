#include "Gta6More.h"
#include "Vehicles.h"
#include "Locations.h"
#include "Missions.h"
#include "VIPatches.h"
#include "Gta6.h"
#include "Log.h"
#include "NativeInvoker.h"
#include <kernel.h>
#include <atomic>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

namespace Gta6More {

namespace {

	const uint64_t kLock            = 0x1050;
	const uint64_t kUnlock          = 0x1000;
	const uint64_t kTextLock = 0xE76B330;
	const uint64_t kTextFind = 0x1F6B340;
	const uint64_t kArchMap = 0xE561800;
	const uint64_t kArchArray = 0xE758058;
	const uint64_t kArchStride = 0xE758060;
	const uint64_t kArchValid = 0xE758078;
	const uint64_t kWeatherCount = 0xD796A00;
	const uint64_t kWeatherTypes = 0xD796A38;
	const uint64_t kWeatherSetNow = 0x14F2790;
	const uint64_t kGetInventory = 0x1ADFF60;
	const uint64_t kCurrencyAmount = 0x1ADDB30;
	const uint64_t kLocationDb = 0xDCEDB10;
	const uint64_t kIterKey = 0xDCDB6B8;
	const uint64_t kDefaultItemHash = 0x9C7A2E8;
	const uint64_t kIterBegin = 0x20D4040;
	const uint64_t kIterVisit = 0x56B3EB0;
	const uint64_t kIterEnd = 0x20D4430;
	const uint64_t kVisitAdapter = 0x56B4B80;
	const uint64_t kFunctorManager = 0x836050;
	const uint64_t kFunctorNop      = 0x12D0;
	const uint64_t kOutfitSet = 0x5C76B80;
	const uint64_t kOutfitRequest = 0x29A9580;
	const uint64_t kOutfitPending = 0x37764F0;
	const uint64_t kOutfitApply = 0x29AC4B0;
	const uint64_t kOutfitSlots = 0xB106568;
	const uint64_t kOutfitLock = 0xB0F8B50;
	const uint64_t kOutfitInvalid = 0xC31DDF0;
	const uint64_t kWardrobe = 0xE55FE08;
	const uint64_t kCharacter = 0xDCECDE8;
	const uint64_t kVehExtras = 0x747AA0;
	const uint64_t kLocalPlayerVeh = 0xDCEBCE0;
	const uint64_t kScriptLock = 0xE6B6F10;

	const uint64_t kExplode = 0x82538D0;
	const uint64_t kPedClone = 0x53A8D20;
	const uint64_t kFunctorCopy = 0x47CB90;

	const uint32_t kCash = 0x7C407083, kOnHand = 0x96F2DE61, kAnyLocation = 0xA1212100;

	uint64_t s_base = 0;
	template <typename T> T Fn(uint64_t a) { return (T)(s_base + a); }
	void* At(uint64_t a) { return (void*)(s_base + a); }

	bool Readable(const void* p, uint64_t len)
	{
		SceKernelVirtualQueryInfo info;
		if (!p || sceKernelVirtualQuery(p, 0, &info, sizeof(info)) < 0) return false;
		return info.isCommitted && (info.protection & SCE_KERNEL_PROT_CPU_READ) &&
			(uint64_t)info.start <= (uint64_t)p && (uint64_t)info.end >= (uint64_t)p + len;
	}

	bool ReadableAny(const void* p, uint64_t len)
	{
		SceKernelVirtualQueryInfo info;
		if (!p || sceKernelVirtualQuery(p, 0, &info, sizeof(info)) < 0) return false;
		return (info.protection & SCE_KERNEL_PROT_CPU_READ) &&
			(uint64_t)info.start <= (uint64_t)p && (uint64_t)info.end >= (uint64_t)p + len;
	}

	uint32_t Joaat(const char* s)
	{
		uint32_t h = 0;
		for (; *s; s++) {
			char c = *s;
			if (c >= 'A' && c <= 'Z') c += 32;
			h += (uint8_t)c; h += h << 10; h ^= h >> 6;
		}
		h += h << 3; h ^= h >> 11; h += h << 15;
		return h;
	}

	char s_result[64] = "";
	void Result(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
	void Result(const char* fmt, ...)
	{
		va_list a; va_start(a, fmt); vsnprintf(s_result, sizeof(s_result), fmt, a); va_end(a);
		Log("More: %s", s_result);
	}

	bool LabelText(uint32_t hash, char* dst, size_t cap)
	{
		dst[0] = 0;
		if (!hash) return false;
		Fn<void (*)(void*)>(kLock)(At(kTextLock));
		uint64_t key = 0xFFFFFFFF00000000ull;
		uint8_t* e = Fn<uint8_t* (*)(uint64_t*, uint32_t, int, int)>(kTextFind)(&key, hash, 0, 0);
		if (e) {
			alignas(16) uint8_t out[0x20] = {};
			typedef bool (*Get_t)(void*, int, void*);
			Get_t get = *(Get_t*)(*(uint8_t**)e + 0x10);
			if (get(e, 0, out)) {
				const char* s = *(const char**)(out + 0x18);
				size_t n = 0;
				for (; s && *s && n + 1 < cap; s++) {
					if (*s == '~') { s++; while (*s && *s != '~') s++; if (!*s) break; continue; }
					dst[n++] = *s;
				}
				dst[n] = 0;
			}
		}
		Fn<void (*)(void*)>(kUnlock)(At(kTextLock));
		return dst[0] != 0;
	}

	char s_vehLabel[kVehicleModelCount][40];
	bool s_vehMissing[kVehicleModelCount];
	bool s_vehLabelsDone = false;
	uint64_t s_lastLabelTryMs = 0;

	uint8_t* Archetype(uint64_t hash)
	{
		uint8_t* map = (uint8_t*)At(kArchMap);
		uint32_t buckets = *(volatile uint32_t*)(map + 4);
		if (!buckets) return nullptr;
		uint8_t* b = map + 8 + (hash % buckets) * 0x58;
		uint32_t n = *(uint32_t*)(b + 4);
		uint64_t* keys = *(uint64_t**)(b + 8);
		uint32_t* vals = *(uint32_t**)(b + 0x18);
		uint32_t v = 0xFFFFFFFF;
		if (n && Readable(keys, 8ull * n) && Readable(vals, 4ull * n))
			for (uint32_t i = 0; i < n; i++) if (keys[i] == hash) { v = vals[i]; break; }
		if (v == 0xFFFFFFFF) {
			uint8_t* arr2 = *(uint8_t**)(b + 0x48);
			uint16_t cnt = *(uint16_t*)(b + 0x50);
			if (arr2 && cnt && Readable(arr2, 16ull * cnt))
				for (uint32_t i = 0; i < cnt; i++) if (*(uint64_t*)(arr2 + 16 * i) == hash) { v = *(uint32_t*)(arr2 + 16 * i + 8); break; }
		}
		if (v == 0xFFFFFFFF) return nullptr;
		uint32_t slot = v & 0x3FFFFF;
		uint8_t* valid = *(uint8_t**)At(kArchValid);
		uint8_t* arr = *(uint8_t**)At(kArchArray);
		uint32_t stride = *(uint32_t*)At(kArchStride);
		if (!valid || !arr || !Readable(valid + (slot >> 3), 1) || !(valid[slot >> 3] & (1 << (slot & 7)))) return nullptr;
		uint8_t* arch = *(uint8_t**)(arr + (uint64_t)slot * stride);
		return Readable(arch, 0x200) ? arch : nullptr;
	}

	void ResolveVehicleLabels()
	{
		int named = 0, hexOnly = 0, missing = 0;
		for (int i = 0; i < kVehicleModelCount; i++) {
			s_vehLabel[i][0] = 0;
			s_vehMissing[i] = false;
			uint8_t* arch = Archetype(kVehicleModels[i].hash);
			if (!arch || (*(uint32_t*)(arch + 153) & 7) != 5) {
				missing++;
				s_vehMissing[i] = true;
				if (missing <= 4) Log("More: vehicle %s (%016llx) not registered as a vehicle archetype", kVehicleModels[i].name,
					(unsigned long long)kVehicleModels[i].hash);
				continue;
			}
			uint32_t label = *(uint32_t*)(arch + 288);
			if (LabelText(label, s_vehLabel[i], sizeof(s_vehLabel[i]))) named++;
			else { snprintf(s_vehLabel[i], sizeof(s_vehLabel[i]), "0x%08X", label); hexOnly++; }
		}
		Log("More: vehicle labels resolved %d/%d (%d label hash only, %d not registered; e.g. %s -> '%s')", named,
			kVehicleModelCount, hexOnly, missing, kVehicleModels[2].name, s_vehLabel[2]);
		s_vehLabelsDone = named > 0;
	}

	const char* kWeatherNames[] = { "sunny", "clear", "extrasunny", "clouds", "cloudy", "overcast", "rain", "drizzle",
		"clearing", "thunder", "thunderstorm", "storm", "smog", "foggy", "fog", "misty", "haze", "hail", "hurricane",
		"tropical_storm", "snow", "snowlight", "blizzard", "xmas", "halloween", "neutral", "humid", "heatwave",
		"sandstorm", "windy", "lightning", "sunset", "sunrise", "night", "rainbow" };
	const int kWeatherNameCount = sizeof(kWeatherNames) / sizeof(kWeatherNames[0]);
	uint32_t s_weatherNameHash[kWeatherNameCount];
	uint32_t s_weather[256];
	std::atomic<int> s_weatherCount{0};

	void LoadWeather()
	{
		if (s_weatherCount.load()) return;
		uint32_t n = *(volatile uint32_t*)At(kWeatherCount);
		uint8_t* types = *(uint8_t**)At(kWeatherTypes);
		if (!n || n > 256 || !Readable(types, 0x38ull * n)) return;
		for (uint32_t i = 0; i < n; i++) s_weather[i] = *(uint32_t*)(types + 0x38 * i);
		s_weatherCount.store((int)n);
		Log("More: %u weather types", n);
	}

	void SetWeather(int idx)
	{
		uint8_t* b = (uint8_t*)s_base;
		*(uint32_t*)(b + 0xD796D40) = 0; *(uint8_t*)(b + 0xD796D46) = 0; *(uint32_t*)(b + 0xD796D48) = 0;
		*(uint64_t*)(b + 0xD796D68) = ~0ull; *(uint32_t*)(b + 0xD796D78) = 0; *(uint64_t*)(b + 0xD796D70) = 0;
		Fn<void (*)(int, int)>(kWeatherSetNow)(idx, 0);
		*(uint32_t*)(b + 0xD796D10) = idx;
		*(uint32_t*)(b + 0xD796D14) = idx;
		*(uint32_t*)(b + 0xD796D4C) = idx;
		*(uint32_t*)(b + 0xD796D3C) = 0; *(uint32_t*)(b + 0xD796D30) = 0xFFFFFFFF; *(uint64_t*)(b + 0xD796D34) = 0;
		*(uint16_t*)(b + 0xD796D44) = 256; *(uint8_t*)(b + 0xD796D2C) = 0;
		Result("weather %d (%08x)", idx, s_weather[idx]);
	}

	std::atomic<int64_t> s_cash{-1}, s_stash{-1};
	uint64_t s_lastCashMs = 0;
	uint8_t* s_hit = nullptr;
	uint32_t s_want = 0;

	uint8_t* Inventory(uint8_t* ped)
	{
		uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(kGetInventory)(*(uint32_t*)(ped + 0x9C));
		return comp ? *(uint8_t**)(comp + 0x18) : nullptr;
	}

	int StackVisitor(void**, uint8_t* group, uint32_t loc)
	{
		uint8_t** items = *(uint8_t***)(group + 8);
		uint16_t n = *(uint16_t*)(group + 0x10);
		for (int i = 0; i < n && !s_hit; i++) {
			uint8_t* it = items[i];
			uint8_t* def = *(uint8_t**)(it + 0x38);
			uint32_t h = def ? *(uint32_t*)(def + 8) : *(uint32_t*)At(kDefaultItemHash);
			if (h == s_want && (loc == kAnyLocation || *(uint32_t*)(it + 0x40) == loc)) s_hit = it;
		}
		return 1;
	}

	uint8_t* LocationEntry(uint32_t location)
	{
		uint8_t* db = *(uint8_t**)At(kLocationDb);
		if (!db) return nullptr;
		uint8_t* e = *(uint8_t**)(db + 0xB0);
		uint16_t n = *(uint16_t*)(db + 0xB8);
		if (!e || !Readable(e, 32ull * n)) return nullptr;
		for (uint16_t i = 0; i < n; i++) if (*(uint32_t*)(e + 32 * i) == location) return e + 32 * i;
		return nullptr;
	}

	uint8_t* FindStack(uint8_t* inv, uint32_t item, uint32_t location)
	{
		uint8_t* E = LocationEntry(location);
		if (!E) return nullptr;
		alignas(32) uint8_t it[0x80] = {}, inner[0x80] = {}, outer[0x80] = {};
		uint32_t k = *(uint32_t*)At(kIterKey);
		s_want = item; s_hit = nullptr;
		*(void**)(inner + 0x50) = (void*)StackVisitor;
		*(void**)(inner + 0x58) = At(kFunctorManager);
		*(void**)(inner + 0x60) = At(kFunctorNop);
		void** oc = (void**)(((uintptr_t)outer + 0xF) & ~0xFull);
		oc[0] = inv; oc[1] = inner;
		*(void**)(outer + 0x50) = At(kVisitAdapter);
		*(void**)(outer + 0x58) = At(kFunctorManager);
		*(void**)(outer + 0x60) = At(kFunctorNop);
		Fn<void (*)(void*, void*, void*, int)>(kIterBegin)(it, inv, &k, 0);
		Fn<void (*)(void*, void*, void*)>(kIterVisit)(it, E + 8, outer);
		Fn<void (*)(void*)>(kIterEnd)(it);
		return s_hit;
	}

	void ReadCash(uint8_t* ped)
	{
		uint8_t* inv = Inventory(ped);
		if (inv) { s_cash.store(Fn<int64_t (*)()>(0x3BA94C0)()); s_stash.store(Fn<int64_t (*)()>(0x3BA9500)()); }
	}

	void AddCash(uint8_t* ped, int64_t amount)
	{
		uint8_t* inv = Inventory(ped);
		if (!inv) { Result("cash: no inventory"); return; }
		uint8_t* entryHand = LocationEntry(kOnHand);
		uint8_t* entryAny = LocationEntry(kAnyLocation);
		uint8_t* stack = FindStack(inv, kCash, kOnHand);
		if (!stack) stack = FindStack(inv, kCash, kAnyLocation);
		Log("More: cash: inv %p, location entries hand %p any %p, reads %lld, stack %p", inv, entryHand, entryAny,
			(long long)s_cash.load(), stack);
		if (!stack) { Result("cash: no cash stack found"); return; }
		int64_t before = *(int64_t*)(stack + 0x18);
		*(int64_t*)(stack + 0x18) = before + amount;
		ReadCash(ped);
		Result("cash %lld -> %lld (reads %lld)", (long long)before, (long long)(before + amount), (long long)s_cash.load());
	}

	struct Outfit { uint32_t set, outfit, variant; };
	Outfit s_outfits[1024];
	std::atomic<int> s_outfitCount{0};
	uint32_t s_outfitHandle = 0;
	bool s_outfitPending = false;
	uint64_t s_outfitStartMs = 0;

	char s_outfitName[1024][40];
	int s_outfitOther = 0;
	const uint64_t kJasonModel = 0xFBF1DAE41545B75Dull, kLuciaModel = 0x6B13B6B43F959856ull;

	void ListOutfits(uint8_t* ped)
	{
		uint8_t* chr = *(uint8_t**)At(kCharacter);
		uint8_t* l1 = *(uint8_t**)At(kWardrobe);
		uint16_t n1 = *(uint16_t*)At(kWardrobe + 8);
		if (!chr || !l1 || !Readable(l1, 56ull * n1)) { Result("outfits: wardrobe not readable"); return; }
		uint32_t who = *(uint32_t*)(chr + 0x40);

		uint8_t* arch = ped && Readable(ped, 0x28) ? *(uint8_t**)(ped + 0x20) : nullptr;
		uint64_t model = arch && Readable(arch, 0x68) ? *(uint64_t*)(arch + 0x60) : 0;
		const uint32_t jason = Joaat("player_jason"), lucia = Joaat("player_lucia");
		uint32_t want = model == kJasonModel ? jason : model == kLuciaModel ? lucia : 0;
		int count = 0, perGroup = 0; uint32_t lastGroup = 0;
		s_outfitOther = 0;
		for (uint16_t i = 0; i < n1; i++) {
			uint8_t* c = l1 + 56 * i;
			if (*(uint32_t*)c != who) continue;
			uint8_t* sets = *(uint8_t**)(c + 0x10); uint16_t ns = *(uint16_t*)(c + 0x18);
			for (uint16_t s = 0; sets && s < ns && Readable(sets + 32 * s, 32); s++) {
				uint8_t* outs = *(uint8_t**)(sets + 32 * s + 0x10); uint16_t no = *(uint16_t*)(sets + 32 * s + 0x18);
				for (uint16_t o = 0; outs && o < no && Readable(outs + 32 * o, 32); o++) {
					uint32_t group = *(uint32_t*)(outs + 32 * o);
					uint8_t* vars = *(uint8_t**)(outs + 32 * o + 0x10); uint16_t nv = *(uint16_t*)(outs + 32 * o + 0x18);
					for (uint16_t v = 0; vars && v < nv && Readable(vars + 40 * v, 40) && count < 1024; v++) {
						if (!*(uint16_t*)(vars + 40 * v + 0x18)) continue;
						if (want && group != want) { s_outfitOther++; continue; }
						if (group != lastGroup) { lastGroup = group; perGroup = 0; }
						perGroup++;
						uint32_t var = *(uint32_t*)(vars + 40 * v);
						s_outfits[count] = { *(uint32_t*)(sets + 32 * s), group, var };
						char lab[40];
						const char* who2 = group == jason ? "Jason" : group == lucia ? "Lucia" : "Look";
						if (LabelText(var, lab, sizeof(lab))) snprintf(s_outfitName[count], sizeof(s_outfitName[count]), "%s: %s", who2, lab);
						else snprintf(s_outfitName[count], sizeof(s_outfitName[count]), "%s outfit %d", who2, perGroup);
						if (count < 3) {
							const uint32_t* r = (const uint32_t*)(vars + 40 * v);
							Log("More: outfit var rec %d: %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x", count,
								r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8], r[9]);
						}
						count++;
					}
				}
			}
		}
		s_outfitCount.store(count);
		Result("outfits: %d for %s (%d of the other character hidden)", count,
			want == jason ? "Jason" : want == lucia ? "Lucia" : "this ped", s_outfitOther);
		for (int i = 0; i < count && i < 6; i++) Log("More: outfit %d: set %08x outfit %08x variant %08x '%s'", i, s_outfits[i].set, s_outfits[i].outfit, s_outfits[i].variant, s_outfitName[i]);
	}

	struct F32 { uint64_t a, b, c, d; };
	const F32 kNoFunctor = { 0, 0, 0, 0 };

	const uint64_t kFunctorCopy4 = 0x496E40;
	const uint64_t kComp7 = 0x585520;
	const uint64_t kPieceTable = 0xE55FC38;
	const uint64_t kPieceTableCount = 0xE55FC40;
	const uint64_t kRemoveCategory = 0x29AC110;
	const uint64_t kEcsComp32 = 0x8DB50;
	const uint64_t kAppearancePost = 0x256FF10;

	uint32_t s_outfitTarget = 0;
	std::atomic<uint32_t> s_cbHandle{0};
	std::atomic<int> s_cbWhich{0};
	uint32_t s_cbCtxA = 0, s_cbCtxB = 0;

	void OnOutfitStreamA(void* p)
	{
		s_cbHandle.store(p && Readable(p, 4) ? *(uint32_t*)p : 0xFFFFFFFEu);
		s_cbWhich.store(1);
	}
	void OnOutfitStreamB(void* p)
	{
		s_cbHandle.store(p && Readable(p, 4) ? *(uint32_t*)p : 0xFFFFFFFEu);
		s_cbWhich.store(2);
	}

	uint8_t* PoolObject(int type, uint32_t i);
	uint8_t* PedByHandle(uint32_t h)
	{
		if (((h >> 17) & 0x1F) != 3) return nullptr;
		uint8_t* e = PoolObject(3, h & 0x1FFFF);
		return e && Readable(e, 0xA0) && *(uint32_t*)(e + 0x9C) == h ? e : nullptr;
	}

	uint8_t* OutfitSlot(uint32_t h) { return (uint8_t*)At(kOutfitSlots + 8 + (uint64_t)(h & 0xFFFF) * 0x80); }
	bool OutfitSlotOk(uint32_t h)
	{
		return (h & 0xFFFF) < *(uint32_t*)At(kOutfitSlots + 4) && *(uint16_t*)(OutfitSlot(h) + 0x78) == (h >> 16);
	}
	void ReleaseOutfit(uint32_t h) { Log("More: outfit %08x release", h); Fn<void (*)(uint32_t)>(0x29ABD90)(h); }

	const uint64_t kNewRequest = 0x29A9870;
	const uint64_t kAddPiece = 0x5C349E0;
	const uint64_t kPieceDb = 0xE55FB00;
	const uint64_t kPieceFind = 0x42DEB0;
	const uint64_t kLookRules = 0x5C489D0;
	bool s_outfitRules = false;

	struct Piece { uint32_t key, arg; };
	Piece s_addPieces[64];
	int s_addCount = 0;

	bool PersistentCategory(uint32_t cat, bool* known);

	uint32_t PieceCategory(uint32_t key)
	{
		uint8_t* rec = Fn<uint8_t* (*)(uint64_t, uint32_t)>(kPieceFind)(*(uint64_t*)At(kPieceDb), key);
		return rec && Readable(rec, 0x1C) ? *(uint32_t*)(rec + 0x18) : 0;
	}

	uint8_t* s_undoPlayer = nullptr; bool s_undoSkip = false;
	void L3UndoCapture(uint8_t* target);
	bool PrepareOutfit(uint32_t h, uint8_t* src, int mode, uint8_t* target, const uint32_t* drop = nullptr, int nDrop = 0,
		const Piece* add = nullptr, int nAdd = 0)
	{
		if (!src || !target || !Readable(src, 0xA0) || !Readable(target, 0xA0)) { ReleaseOutfit(h); Result("outfit: ped not valid"); return false; }
		L3UndoCapture(target);
		Fn<void (*)(void*)>(kLock)(At(kOutfitLock));
		bool open = OutfitSlotOk(h) && !OutfitSlot(h)[0x7C];
		if (open) OutfitSlot(h)[0x7B] = 1;
		Fn<void (*)(void*)>(kUnlock)(At(kOutfitLock));
		if (!open) { ReleaseOutfit(h); Result("outfit: slot not usable"); return false; }
		uint32_t th = *(uint32_t*)(target + 0x9C);
		Log("More: outfit %08x: clear flag 1041 on %08x", h, th);
		Fn<void (*)(void*, uint32_t, bool)>(0x1FD29E0)(target, 1041, false);
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		Log("More: outfit %08x: capture ped %08x mode %d", h, *(uint32_t*)(src + 0x9C), mode);
		char cap = mode < 0 ? 1 : Fn<char (*)(void*, uint32_t, int)>(0x29AC4B0)(src, h, mode);
		int dropped = 0;
		for (int i = 0; cap && i < nDrop; i++) {
			uint32_t hh = h;
			Log("More: outfit %08x: remove category %08x", h, drop[i]);
			if (Fn<char (*)(uint32_t*, uint32_t, void*)>(kRemoveCategory)(&hh, drop[i], nullptr)) dropped++;
		}

		int added = 0;
		for (int i = 0; cap && i < nAdd; i++) {
			bool known = false;
			uint32_t cat = PieceCategory(add[i].key);
			if (cat && PersistentCategory(cat, &known)) {
				uint32_t hh = h;
				char r = Fn<char (*)(uint32_t*, uint32_t, void*)>(kRemoveCategory)(&hh, cat, nullptr);
				Log("More: outfit %08x: outfit has body category %08x, removed mine -> %d", h, cat, (int)r);
			}
		}
		for (int i = 0; cap && i < nAdd; i++) {
			uint32_t p[2] = { add[i].key, add[i].arg };
			char r = Fn<char (*)(const uint32_t*, uint32_t, uint8_t, uint8_t)>(kAddPiece)(p, h, 0, 0);
			Log("More: outfit %08x: add piece %08x/%08x (category %08x) -> %d", h, p[0], p[1], PieceCategory(p[0]), (int)r);
			if (r) added++;
		}
		if (cap && nAdd && s_outfitRules) {
			Log("More: outfit %08x: rules pass 0x5C489D0", h);
			Fn<void (*)(uint32_t, void*, void*, uint64_t, void*, uint64_t)>(kLookRules)(h, target, nullptr, 0, nullptr, 0);
		}
		uint32_t ok = 0;
		if (cap && (!nDrop || dropped) && (!nAdd || added)) {
			s_cbWhich.store(0); s_cbHandle.store(0);
			s_cbCtxA = h; s_cbCtxB = h;
			F32 onA = { (uint64_t)&s_cbCtxA, (uint64_t)&OnOutfitStreamA, s_base + kFunctorCopy4, s_base + kFunctorNop };
			F32 onB = { (uint64_t)&s_cbCtxB, (uint64_t)&OnOutfitStreamB, s_base + kFunctorCopy4, s_base + kFunctorNop };
			Log("More: outfit %08x: finalize + stream (type 1, load functor), %d/%d outfit pieces added", h, added, nAdd);
			ok = Fn<uint32_t (*)(uint32_t, uint32_t, F32, F32)>(0x5C48470)(h, 1, onA, onB) & 0xFF;
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		if (!cap) { ReleaseOutfit(h); Result("outfit: could not read that ped's look"); return false; }
		if (nDrop && !dropped) { ReleaseOutfit(h); Result("outfit: that piece is not in the look (read the list again)"); return false; }
		if (nAdd && !added) { ReleaseOutfit(h); Result("outfit: no outfit piece was accepted"); return false; }
		uint8_t* S = OutfitSlot(h);
		Log("More: outfit %08x finalize %u, S+0 %llx S+8 %08x, callback %d", h, ok, (unsigned long long)*(uint64_t*)S, *(uint32_t*)(S + 8), s_cbWhich.load());
		if (!ok) { ReleaseOutfit(h); Result("outfit: finalize failed"); return false; }
		s_outfitHandle = h; s_outfitTarget = th; s_outfitPending = true; s_outfitStartMs = sceKernelGetProcessTime() / 1000;
		return true;
	}

	void StartOutfit(uint8_t* ped, int idx)
	{
		if (idx < 0 || idx >= s_outfitCount.load()) return;
		if (s_outfitPending) { Result("outfit: wait, the last one is still loading"); return; }
		Log("More: outfit request %d '%s' (%08x/%08x)", idx, s_outfitName[idx], s_outfits[idx].outfit, s_outfits[idx].variant);
		uint32_t set = s_outfits[idx].set ? s_outfits[idx].set : Fn<uint32_t (*)()>(kOutfitSet)();

		uint32_t srcH = 0;
		s_addCount = 0;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		Fn<void (*)(uint32_t*, uint32_t, uint32_t, uint32_t)>(kOutfitRequest)(&srcH, s_outfits[idx].outfit, s_outfits[idx].variant, set);
		if (srcH != *(uint32_t*)At(kOutfitInvalid)) {
			Fn<void (*)(void*)>(kLock)(At(kOutfitLock));
			if (OutfitSlotOk(srcH)) {
				uint8_t* S = OutfitSlot(srcH);
				uint32_t n = *(uint32_t*)(S + 0x4C);
				const Piece* list = *(const Piece**)(S + 0x50);
				if (list && n && n <= 64 && Readable(list, 8ull * n))
					for (uint32_t i = 0; i < n; i++) s_addPieces[s_addCount++] = list[i];
			}
			Fn<void (*)(void*)>(kUnlock)(At(kOutfitLock));
			ReleaseOutfit(srcH);
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		if (srcH == *(uint32_t*)At(kOutfitInvalid)) { Result("outfit %d: request refused", idx); return; }
		for (int i = 0; i < s_addCount; i++) Log("More: outfit %d piece %d: %08x/%08x", idx, i, s_addPieces[i].key, s_addPieces[i].arg);
		if (!s_addCount) { Result("outfit %d: no pieces in that outfit", idx); return; }

		uint32_t h = 0; uint8_t reused = 0;
		Fn<void (*)(uint32_t*, uint8_t*, uint8_t)>(kNewRequest)(&h, &reused, 2);
		if (h == *(uint32_t*)At(kOutfitInvalid)) { Result("outfit: no free slot"); return; }
		Log("More: outfit %d: body request %08x reused %u", idx, h, reused);
		PrepareOutfit(h, ped, 0, ped, nullptr, 0, s_addPieces, s_addCount);
	}

	const uint64_t kCatalogueIdx = 0x5C39030;
	const uint64_t kDefaultVar = 0x8B047B0;
	const uint64_t kBaseLayer = 0x5C4C4A0;
	const uint32_t kVariantBase   = 0x44E21C90;
	const uint32_t kCharJason     = 0x072B3FF4;
	const uint32_t kCharLucia     = 0xD058819F;

	struct PieceInfo { uint32_t key, category, parent; int variants; };

	uint8_t* PieceTable(uint8_t* ped)
	{
		uint8_t* db = *(uint8_t**)At(kPieceDb);
		if (!db || !Readable(db, 0x60)) return nullptr;
		uint32_t idx = 0;
		uint8_t* arch = ped && Readable(ped + 0x20, 8) ? *(uint8_t**)(ped + 0x20) : nullptr;
		if (arch && Readable(arch + 0x60, 8))
			idx = Fn<uint8_t (*)(uint64_t)>(kCatalogueIdx)(*(uint64_t*)(arch + 0x60)) & 1;
		uint8_t* t = db + 48 * idx;
		return t[0x28] == 1 ? t : nullptr;
	}

	uint8_t* PieceRecord(uint8_t* table, uint32_t key)
	{
		return key && table ? Fn<uint8_t* (*)(void*, uint32_t)>(kPieceFind)(table, key) : nullptr;
	}

	int Variants(uint8_t* table, uint32_t piece, uint32_t* out, int max)
	{
		int n = 0;
		uint8_t* rec = PieceRecord(table, piece);
		for (int depth = 0; rec && depth < 16; depth++) {
			int cnt = *(int*)(rec + 0x0C);
			uint8_t* v = *(uint8_t**)(rec + 0x10);
			if (cnt > 0 && cnt < 4096 && v && Readable(v, 184ull * cnt))
				for (int i = 0; i < cnt; i++) {
					uint32_t id = *(uint32_t*)(v + 184 * i);
					bool dup = false;
					for (int j = 0; j < n && !dup; j++) dup = out && out[j] == id;
					if (dup) continue;
					if (out && n < max) out[n] = id;
					n++;
				}
			rec = PieceRecord(table, *(uint32_t*)(rec + 4));
		}
		return n;
	}

	int TextureCount(uint8_t* ped, uint32_t piece)
	{
		uint32_t ids[256];
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		int n = Variants(PieceTable(ped), piece, ids, 256);
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		return n;
	}

	bool HasVariant(uint8_t* table, uint32_t piece, uint32_t variant)
	{
		uint32_t ids[256];
		int n = Variants(table, piece, ids, 256);
		for (int i = 0; i < n && i < 256; i++) if (ids[i] == variant) return true;
		return false;
	}

	int ListPiecesForCategory(uint8_t* ped, uint32_t category, PieceInfo* out, int max)
	{
		int n = 0;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		uint8_t* t = PieceTable(ped);
		uint32_t count = t ? *(uint32_t*)(t + 0x0C) : 0;
		uint8_t* recs = t ? *(uint8_t**)(t + 0x10) : nullptr;
		if (recs && count && count < 200000 && Readable(recs, 88ull * count))
			for (uint32_t i = 0; i < count; i++) {
				uint8_t* r = recs + 88ull * i;
				uint32_t key = *(uint32_t*)r;
				if (!key || *(uint32_t*)(r + 0x18) != category) continue;
				int vars = Variants(t, key, nullptr, 0);
				if (!vars) continue;
				if (out && n < max) out[n] = { key, category, *(uint32_t*)(r + 4), vars };
				n++;
			}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		Log("More: pieces in category %08x: %d (table %p, %u records)", category, n, t, count);
		return n;
	}

	bool WearsCategory(uint8_t* ped, uint32_t category)
	{
		uint8_t* c7 = Fn<uint8_t* (*)(uint32_t)>(0x585520)(*(uint32_t*)(ped + 0x9C));
		if (!c7 || !Readable(c7 + 0x160, 0x10)) return false;
		uint32_t n = *(uint32_t*)(c7 + 0x160);
		for (uint32_t i = 0; i < n && i < 256; i++) {
			uint8_t* blk = *(uint8_t**)(c7 + 0x168 + 8 * (i / 3));
			uint8_t* rec = blk && Readable(blk + 40 * (i % 3), 8) ? *(uint8_t**)(blk + 40 * (i % 3)) : nullptr;
			if (rec && Readable(rec + 0x50, 8) && *(uint32_t*)(rec + 0x54) == category) return true;
		}
		return false;
	}

	bool SetPieces(uint8_t* ped, const Piece* in, int nIn)
	{
		if (s_outfitPending) { Result("piece: wait, the last change is still loading"); return false; }
		static Piece add[32]; static uint32_t drop[32];
		int nAdd = 0, nDrop = 0;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		uint8_t* t = PieceTable(ped);
		for (int i = 0; i < nIn && nAdd < 32; i++) {
			Piece p = in[i];
			if (!p.arg) p.arg = Fn<uint32_t (*)(uint32_t)>(kDefaultVar)(p.key);
			uint8_t* rec = PieceRecord(t, p.key);
			if (!rec || !HasVariant(t, p.key, p.arg)) { Log("More: piece %08x/%08x not in catalogue, skipped", p.key, p.arg); continue; }
			uint32_t cat = *(uint32_t*)(rec + 0x18);
			bool have = false;
			for (int j = 0; j < nDrop; j++) have |= drop[j] == cat;
			if (!have && WearsCategory(ped, cat)) drop[nDrop++] = cat;
			add[nAdd++] = p;
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		if (!nAdd) { Result("piece: nothing valid to add"); return false; }
		uint32_t h = 0; uint8_t reused = 0;
		Fn<void (*)(uint32_t*, uint8_t*, uint8_t)>(kNewRequest)(&h, &reused, 2);
		if (h == *(uint32_t*)At(kOutfitInvalid)) { Result("piece: no free slot"); return false; }
		Log("More: set %d pieces (%d categories removed first) req %08x", nAdd, nDrop, h);

		return PrepareOutfit(h, ped, 2, ped, nDrop ? drop : nullptr, nDrop, add, nAdd);
	}

	bool SetPiece(uint8_t* ped, uint32_t category, uint32_t piece, uint32_t variant)
	{
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		uint8_t* rec = PieceRecord(PieceTable(ped), piece);
		uint32_t cat = rec ? *(uint32_t*)(rec + 0x18) : 0;
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		if (!cat || (category && cat != category)) { Result("piece %08x: not in category %08x", piece, category); return false; }
		Piece p = { piece, variant };
		return SetPieces(ped, &p, 1);
	}

	bool RemoveCategory(uint8_t* ped, uint32_t category)
	{
		if (s_outfitPending) { Result("piece: wait, the last change is still loading"); return false; }
		if (!WearsCategory(ped, category)) { Result("nothing worn in %08x", category); return false; }
		uint32_t h = 0; uint8_t reused = 0;
		Fn<void (*)(uint32_t*, uint8_t*, uint8_t)>(kNewRequest)(&h, &reused, 2);
		if (h == *(uint32_t*)At(kOutfitInvalid)) { Result("piece: no free slot"); return false; }
		Log("More: remove category %08x req %08x", category, h);
		return PrepareOutfit(h, ped, 2, ped, &category, 1);
	}

	void DumpPieceRecord(uint8_t* ped, uint32_t piece)
	{
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		uint8_t* t = PieceTable(ped);
		uint8_t* r = PieceRecord(t, piece);
		if (r && Readable(r, 88)) {
			const uint32_t* d = (const uint32_t*)r;
			Log("More: rec %08x: %08x %08x %08x %08x | %08x %08x %08x %08x | %08x %08x %08x %08x | %08x %08x %08x %08x | %08x %08x %08x %08x | %08x %08x",
				piece, d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7], d[8], d[9], d[10], d[11], d[12], d[13], d[14], d[15], d[16], d[17], d[18], d[19], d[20], d[21]);
			uint32_t ids[32]; int n = Variants(t, piece, ids, 32);
			for (int i = 0; i < n && i < 32; i++) Log("More: rec %08x variant %d: %08x", piece, i, ids[i]);
		} else Log("More: rec %08x: not found (table %p)", piece, t);
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
	}

	struct ClothCat { uint32_t hash; int count; char name[40]; };
	ClothCat s_clothCats[160]; std::atomic<int> s_clothCatCount{-1};
	PieceInfo s_clothPieces[400]; std::atomic<int> s_clothPieceCount{-1};
	uint32_t s_clothCat = 0;
	char s_clothPieceName[400][48];
	std::atomic<bool> s_reqClothCats{false};
	std::atomic<int> s_reqClothList{-1}, s_reqClothSet{-1}, s_reqClothRemove{-1};
	std::atomic<int> s_clothVariant{0};
	int s_clothLastPiece = -1;
	const char* ClothingPieceName(uint32_t h);
	bool CategoryName(uint32_t cat, char* out, size_t cap);
	bool PersistentCategory(uint32_t cat, bool* known);
	void ClothScanCats(uint8_t* ped)
	{
		int n = 0;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		uint8_t* t = PieceTable(ped);
		uint32_t count = t ? *(uint32_t*)(t + 0x0C) : 0;
		uint8_t* recs = t ? *(uint8_t**)(t + 0x10) : nullptr;
		if (recs && count && count < 200000 && Readable(recs, 88ull * count))
			for (uint32_t i = 0; i < count; i++) {
				uint32_t cat = *(uint32_t*)(recs + 88ull * i + 0x18);
				if (!cat) continue;
				int k = 0;
				for (; k < n; k++) if (s_clothCats[k].hash == cat) { s_clothCats[k].count++; break; }
				if (k == n && n < 160) { s_clothCats[n].hash = cat; s_clothCats[n].count = 1; n++; }
			}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));

		int m = 0;
		for (int i = 0; i < n; i++) {
			bool known = false;
			if (PersistentCategory(s_clothCats[i].hash, &known)) continue;
			ClothCat c = s_clothCats[i];
			if (!CategoryName(c.hash, c.name, sizeof(c.name))) snprintf(c.name, sizeof(c.name), "Category %08X", c.hash);
			{ size_t L = strlen(c.name); if (L && c.name[L - 1] == '?') c.name[L - 1] = 0; if (c.name[0] >= 'a' && c.name[0] <= 'z') c.name[0] -= 32; }
			s_clothCats[m++] = c;
		}

		for (int i = 1; i < m; i++) for (int j = i; j > 0; j--) {
			ClothCat& a = s_clothCats[j - 1]; ClothCat& b = s_clothCats[j];
			bool au = !strncmp(a.name, "Category ", 9), bu = !strncmp(b.name, "Category ", 9);
			if (au > bu || (au == bu && strcmp(a.name, b.name) > 0)) { ClothCat t2 = a; a = b; b = t2; } else break;
		}
		s_clothCatCount.store(m);
		Log("More: clothing: %d categories (%d incl. body) in table %p (%u records)", m, n, t, count);
	}
	void ClothList(uint8_t* ped, int ci)
	{
		if (ci < 0 || ci >= s_clothCatCount.load()) return;
		s_clothCat = s_clothCats[ci].hash;
		int n = ListPiecesForCategory(ped, s_clothCat, s_clothPieces, 400);
		if (n > 400) n = 400;
		for (int i = 0; i < n; i++) {
			const char* pn = ClothingPieceName(s_clothPieces[i].key);
			if (pn) snprintf(s_clothPieceName[i], sizeof(s_clothPieceName[i]), "%s%s", pn, s_clothPieces[i].variants > 1 ? " +" : "");
			else snprintf(s_clothPieceName[i], sizeof(s_clothPieceName[i]), "%s %d%s", s_clothCats[ci].name, i + 1, s_clothPieces[i].variants > 1 ? " +" : "");
		}
		s_clothLastPiece = -1;
		s_clothPieceCount.store(n);
	}
	void ClothSet(uint8_t* ped, int pi, int variantIdx)
	{
		if (pi < 0 || pi >= s_clothPieceCount.load()) return;
		uint32_t ids[256];
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		int nv = Variants(PieceTable(ped), s_clothPieces[pi].key, ids, 256);
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		uint32_t var = 0;
		if (nv > 0) { if (variantIdx < 0) variantIdx = 0; var = ids[variantIdx % (nv < 256 ? nv : 256)]; }
		s_clothLastPiece = pi;
		Log("More: clothing: set piece %08x variant %d/%d (%08x) in %08x", s_clothPieces[pi].key, variantIdx, nv, var, s_clothCat);
		SetPiece(ped, s_clothCat, s_clothPieces[pi].key, var);
	}

	uint8_t* NearestPed(uint8_t* ped);

	bool LookRequest(uint8_t* src, int mode, uint8_t* target, const uint32_t* drop, int nDrop, const char* what)
	{
		if (s_outfitPending) { Result("outfit: wait, the last one is still loading"); return false; }
		uint32_t h = 0; uint8_t reused = 0;
		Log("More: %s: new appearance request", what);
		Fn<void (*)(uint32_t*, uint8_t*, uint8_t)>(0x29A9870)(&h, &reused, 2);
		if (h == *(uint32_t*)At(kOutfitInvalid)) { Result("%s: no free slot", what); return false; }
		Log("More: %s: handle %08x reused %u", what, h, reused);
		return PrepareOutfit(h, src, mode, target, drop, nDrop);
	}

	void CopyNearestLook(uint8_t* ped)
	{
		uint8_t* src = NearestPed(ped);
		if (!src) { Result("no ped nearby"); return; }

		LookRequest(src, 1, ped, nullptr, 0, "copy outfit");
	}

	void StripPed(uint8_t* ped, bool nearest)
	{
		uint8_t* t = nearest ? NearestPed(ped) : ped;
		if (!t) { Result("no ped nearby"); return; }
		LookRequest(t, 0, t, nullptr, 0, nearest ? "strip nearest" : "strip me");
	}

	struct Worn { uint32_t cat, piece; uint8_t body; uint8_t pieces; };
	Worn s_worn[2][48];
	char s_wornName[2][48][48];
	std::atomic<int> s_wornCount[2];
	uint32_t s_wornPed[2] = { 0, 0 };

	bool PersistentCategory(uint32_t cat, bool* known)
	{
		*known = false;
		uint8_t* t = *(uint8_t* volatile*)At(kPieceTable);
		uint16_t n = *(uint16_t*)At(kPieceTableCount);
		if (!t || !n || !Readable(t, 40ull * n)) return false;
		for (uint16_t i = 0; i < n; i++) if (*(uint32_t*)(t + 40 * i) == cat) { *known = true; return t[40 * i + 0x20] != 0; }
		return false;
	}

	const char* kCatKnown[][2] = {
		{ "heads", "head" }, { "bodyuppers", "body skin upper" }, { "bodylowers", "body skin lower" },
		{ "makeupbrows", "makeup brows" }, { "makeuplashes", "makeup lashes" },
	};
	const char* kCatPre[] = { "", "body", "makeup", "hair", "head", "face", "facial", "clothing", "clothes", "accessory",
		"accessories", "prop", "props", "jewelry", "jewellery", "tattoo", "upper", "lower", "outfit", "ped" };
	const char* kCatWord[] = { "upper", "lower", "head", "hair", "hat", "glasses", "eyewear", "mask", "ear", "earring",
		"neck", "necklace", "top", "shirt", "jacket", "coat", "torso", "leg", "pant", "pants", "trouser", "trousers",
		"short", "shorts", "skirt", "shoe", "feet", "foot", "boot", "sock", "glove", "hand", "watch", "wrist",
		"bracelet", "bag", "belt", "beard", "brow", "lash", "lashes", "eye", "teeth", "tooth", "lip", "nail", "face",
		"tattoo", "chain", "ring", "vest", "outer", "inner", "undershirt", "underwear", "bra", "full", "body", "bodies",
		"skin", "mouth", "nose", "blush", "lipstick", "eyeliner", "eyeshadow", "shadow", "stubble", "freckle", "mole",
		"scar", "hood", "helmet", "cap", "prop", "accessory", "accessories", "misc", "extra", "decal", "badge",
		"holster", "sleeve", "dress", "suit", "onepiece", "glass", "lens", "iris", "jewel", "piercing", "hip", "waist" };

	struct ClothRec { uint32_t hash, off; };
	const uint8_t* s_cnBlob = nullptr; bool s_cnTried = false;
	uint32_t s_cdPieces = 0, s_cdCats = 0, s_cnSize = 0;
	bool ClothLoad()
	{
		if (s_cnBlob || s_cnTried) return s_cnBlob != nullptr;
		s_cnTried = true;
		SceKernelStat st;
		const char* path = "/data/GTA6Menu/clothing.dat";
		int fd = sceKernelStat(path, &st) >= 0 && st.st_size > 12 ? sceKernelOpen(path, SCE_KERNEL_O_RDONLY, 0) : -1;
		uint8_t* b = fd >= 0 ? (uint8_t*)malloc((size_t)st.st_size + 1) : nullptr;
		int64_t got = b ? sceKernelRead(fd, b, (size_t)st.st_size) : -1;
		if (fd >= 0) sceKernelClose(fd);
		uint32_t np = got > 12 ? *(uint32_t*)(b + 4) : 0, nc = got > 12 ? *(uint32_t*)(b + 8) : 0;
		if (got <= 12 || memcmp(b, "CLN1", 4) || 12 + 8ull * (np + nc) > (uint64_t)got) { free(b); Log("[more] clothing.dat missing or bad"); return false; }
		b[got] = 0;
		s_cnBlob = b; s_cdPieces = np; s_cdCats = nc; s_cnSize = (uint32_t)got;
		Log("[more] clothing.dat: %u pieces, %u categories", np, nc);
		return true;
	}
	const char* ClothName(uint32_t off) { off &= 0x7FFFFFFF; uint32_t base = 12 + 8 * (s_cdPieces + s_cdCats); return base + off < s_cnSize ? (const char*)s_cnBlob + base + off : nullptr; }
	const char* ClothingPieceName(uint32_t h)
	{
		if (!ClothLoad()) return nullptr;
		const ClothRec* r = (const ClothRec*)(s_cnBlob + 12);
		for (uint32_t i = 0; i < s_cdPieces; i++) if (r[i].hash == h) return ClothName(r[i].off);
		return nullptr;
	}

	bool CategoryName(uint32_t cat, char* out, size_t cap)
	{
		if (ClothLoad()) {
			const ClothRec* r = (const ClothRec*)(s_cnBlob + 12) + s_cdPieces;
			for (uint32_t i = 0; i < s_cdCats; i++)
				if (r[i].hash == cat && ClothName(r[i].off)) {
					snprintf(out, cap, "%s%s", ClothName(r[i].off), (r[i].off >> 31) ? "" : "?");
					return true;
				}
		}
		for (auto& k : kCatKnown) if (Joaat(k[0]) == cat) { snprintf(out, cap, "%s", k[1]); return true; }
		char w[64];
		for (const char* p : kCatPre)
			for (const char* b : kCatWord)
				for (int s = 0; s < 3; s++) {
					snprintf(w, sizeof(w), "%s%s%s", p, b, s == 0 ? "" : s == 1 ? "s" : "es");
					if (Joaat(w) == cat) { snprintf(out, cap, "%s?", w); return true; }
				}
		return false;
	}

	void ReadWorn(uint8_t* ped, bool nearest)
	{
		int who = nearest ? 1 : 0;
		uint8_t* t = nearest ? NearestPed(ped) : ped;
		if (!t) { Result("no ped nearby"); return; }
		uint32_t handle = *(uint32_t*)(t + 0x9C);
		Log("More: pieces: read comp7 of %08x", handle);
		uint8_t* c = Fn<uint8_t* (*)(uint32_t)>(kComp7)(handle);
		if (!c || !Readable(c, 0x170)) { Result("pieces: this ped has no appearance data"); return; }
		uint32_t n = *(uint32_t*)(c + 0x160);
		if (n > 300) { Result("pieces: count %u looks wrong", n); return; }
		s_wornCount[who].store(0);
		int count = 0;
		for (uint32_t i = 0; i < n && count < 48; i++) {
			uint8_t** ap = (uint8_t**)(c + 0x168 + 8 * (i / 3));
			if (!Readable(ap, 8)) break;
			uint8_t* e = *ap ? *ap + 40 * (i % 3) : nullptr;
			if (!e || !Readable(e, 8)) continue;
			uint8_t* rec = *(uint8_t**)e;
			if (!rec || !Readable(rec, 0x58)) continue;
			uint32_t cat = *(uint32_t*)(rec + 0x54), piece = *(uint32_t*)(rec + 0x50);
			int k = 0;
			for (; k < count; k++) if (s_worn[who][k].cat == cat) break;
			if (k < count) { if (s_worn[who][k].pieces < 99) s_worn[who][k].pieces++; continue; }
			bool known = false;
			bool body = PersistentCategory(cat, &known);
			s_worn[who][count] = { cat, piece, (uint8_t)(body ? 1 : known ? 0 : 2), 1 };
			count++;
		}
		for (int k = 0; k < count; k++) {
			Worn& w = s_worn[who][k];
			char nm[32], num[8] = "";
			bool named = CategoryName(w.cat, nm, sizeof(nm));
			if (w.pieces > 1) snprintf(num, sizeof(num), " x%u", w.pieces);
			const char* pn = ClothingPieceName(w.piece);
			if (pn) snprintf(s_wornName[who][k], sizeof(s_wornName[who][k]), "%s%s: %s%s", w.body == 1 ? "[body] " : "",
				named ? nm : "piece", pn, num);
			else snprintf(s_wornName[who][k], sizeof(s_wornName[who][k]), "%s%s %08X%s", w.body == 1 ? "[body] " : "",
				named ? nm : "piece", w.cat, num);
			Log("More: pieces %s %d: category %08x piece %08x body %u n %u '%s'", nearest ? "nearest" : "me", k, w.cat, w.piece, w.body, w.pieces, s_wornName[who][k]);
		}
		s_wornPed[who] = handle;
		s_wornCount[who].store(count);
		Result("pieces: %d categories on %s (%u entries)", count, nearest ? "nearest ped" : "me", n);
	}

	void RemovePiece(uint8_t* ped, bool nearest, int idx)
	{
		int who = nearest ? 1 : 0;
		if (idx < 0 || idx >= s_wornCount[who].load()) return;
		uint8_t* t = nearest ? PedByHandle(s_wornPed[who]) : ped;
		if (!t || *(uint32_t*)(t + 0x9C) != s_wornPed[who]) { Result("pieces: ped changed, read the list again"); return; }
		uint32_t cat = s_worn[who][idx].cat;
		if (LookRequest(t, 2, t, &cat, 1, "remove piece")) Result("removing %s...", s_wornName[who][idx]);
	}

	bool s_outfitForce = false;

	uint32_t s_wornCheckPed = 0; uint64_t s_wornCheckAtMs = 0;
	void StepWornCheck(uint64_t now)
	{
		if (!s_wornCheckAtMs || now < s_wornCheckAtMs) return;
		s_wornCheckAtMs = 0;
		uint8_t* t = PedByHandle(s_wornCheckPed);
		if (!t) return;
		char keep[64]; memcpy(keep, s_result, sizeof(keep));
		ReadWorn(t, false);
		memcpy(s_result, keep, sizeof(keep));
		int n = s_wornCount[0].load();
		bool head = false, hair = false;
		char nm[48];
		for (int k = 0; k < n; k++) {
			if (s_worn[0][k].cat == 0x378AD10C) head = true;
			if (CategoryName(s_worn[0][k].cat, nm, sizeof(nm)) && strstr(nm, "hair")) hair = true;
		}
		Log("More: look check %08x: %d categories, head %s, hair %s", s_wornCheckPed, n, head ? "yes" : "NO", hair ? "yes" : "no/unknown");
	}

	void StepOutfit(uint8_t* ped, uint64_t now)
	{
		StepWornCheck(sceKernelGetProcessTime() / 1000);
		if (!s_outfitPending) return;
		uint32_t h = s_outfitHandle;
		int64_t ms = (int64_t)(sceKernelGetProcessTime() / 1000 - s_outfitStartMs);
		Fn<void (*)(void*)>(kLock)(At(kOutfitLock));
		bool slotReady = OutfitSlotOk(h) && OutfitSlot(h)[0x7C] && OutfitSlot(h)[0x7D];
		Fn<void (*)(void*)>(kUnlock)(At(kOutfitLock));
		int which = s_cbWhich.load();
		uint32_t cbh = s_cbHandle.load();
		bool cb = which && (cbh == h || cbh == 0xFFFFFFFEu);
		const char* why = cb ? (which == 1 ? "load callback" : "second callback") :
			(s_outfitForce && ms > 500) ? "forced 0.5 s" : (ms > 3000 && slotReady) ? "no callback after 3 s" : nullptr;
		if (!why) {
			if (ms > 8000) { ReleaseOutfit(h); Result("outfit: timed out (slot %s)", slotReady ? "ready" : "not ready"); s_outfitPending = false; }
			return;
		}
		s_outfitPending = false;
		uint8_t* target = PedByHandle(s_outfitTarget);
		if (!target) { ReleaseOutfit(h); Result("outfit: that ped is gone"); return; }
		Log("More: outfit %08x apply to %08x (%s, %lld ms, slot ready %d)", h, s_outfitTarget, why, (long long)ms, slotReady);
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		uint8_t applied = (uint8_t)Fn<uint32_t (*)(void*, uint32_t, F32, F32)>(0x5C38EE0)(target, h, kNoFunctor, kNoFunctor);
		if (applied) {
			uint8_t* pc = Fn<uint8_t* (*)(uint32_t)>(kEcsComp32)(s_outfitTarget);
			Log("More: outfit %08x post-apply refresh %p", h, pc);
			if (pc) Fn<void (*)(void*)>(kAppearancePost)(pc);
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		ReleaseOutfit(h);
		Result("outfit applied: %u (%s)", applied, why);
		s_wornCheckPed = s_outfitTarget; s_wornCheckAtMs = sceKernelGetProcessTime() / 1000 + 1000;
	}

	const int kLookMax = 64;
	struct LookSlot { char name[32]; uint64_t model; uint16_t n; uint16_t used; Piece p[kLookMax]; };
	const int kLookCount = 101;
	const char* kLooksFile() { return "/data/GTA6Menu/presets.txt"; }
	LookSlot* s_looks = nullptr;
	std::atomic<bool> s_looksLoaded{false};
	char s_lookStatus[64] = "";
	std::atomic<int> s_reqLook{-1};
	char s_lookName[32];
	enum { LK_Save = 1, LK_Load, LK_Rename, LK_Delete, LK_LoadSwapped };
	std::atomic<uint64_t> s_curModel{0};
	enum class LP : uint8_t { Idle, SwapWait, Settle, Apply, Applying };
	LP s_lookPhase = LP::Idle;
	int s_lookSlot = -1;
	uint64_t s_lookMs = 0;

	void LookStatus(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
	void LookStatus(const char* fmt, ...)
	{
		va_list ap; va_start(ap, fmt); vsnprintf(s_lookStatus, sizeof(s_lookStatus), fmt, ap); va_end(ap);
		Log("More: looks: %s", s_lookStatus);
	}
	uint64_t ModelOf(uint8_t* ped)
	{
		uint8_t* arch = ped && Readable(ped, 0x28) ? *(uint8_t**)(ped + 0x20) : nullptr;
		return arch && Readable(arch, 0x68) ? *(uint64_t*)(arch + 0x60) : 0;
	}
	void CleanName(char* d, size_t cap, const char* s)
	{
		size_t i = 0;
		for (; s && *s && i + 1 < cap; s++) { char c = *s; if (c == '|' || c == '\n' || c == '\r' || c == '\t') c = ' '; d[i++] = c; }
		while (i && d[i - 1] == ' ') i--;
		d[i] = 0;
	}
	uint32_t Hex(const char*& p, int maxDigits)
	{
		uint32_t v = 0; int n = 0;
		for (; n < maxDigits; p++, n++) {
			char c = *p; int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
			if (d < 0) break;
			v = v * 16 + d;
		}
		return v;
	}

	void LooksParseLine(char* line)
	{
		const char* p = line;
		int slot;
		if (*p == 'Q') { slot = kLookCount - 1; p++; }
		else { slot = 0; int n = 0; for (; *p >= '0' && *p <= '9' && n < 3; p++, n++) slot = slot * 10 + (*p - '0'); if (!n || slot >= kLookCount - 1) return; }
		if (*p++ != '|') return;
		uint64_t hi = Hex(p, 8), lo = Hex(p, 8);
		uint64_t model = (hi << 32) | lo;
		if (*p++ != '|') return;
		int cnt = 0; for (int n = 0; *p >= '0' && *p <= '9' && n < 3; p++, n++) cnt = cnt * 10 + (*p - '0');
		if (*p++ != '|' || cnt <= 0 || cnt > kLookMax) return;
		LookSlot tmp = {};
		for (int i = 0; i < cnt; i++) {
			uint32_t k = Hex(p, 8);
			if (*p++ != ':') return;
			uint32_t a = Hex(p, 8);
			if (!k) return;
			tmp.p[tmp.n++] = { k, a };
			if (i + 1 < cnt && *p++ != ',') return;
		}
		if (*p++ != '|') return;
		CleanName(tmp.name, sizeof(tmp.name), p);
		if (!tmp.name[0]) snprintf(tmp.name, sizeof(tmp.name), "Look %d", slot + 1);
		tmp.model = model; tmp.used = 1;
		s_looks[slot] = tmp;
	}
	void LooksLoad()
	{
		int fd = sceKernelOpen(kLooksFile(), SCE_KERNEL_O_RDONLY, 0);
		if (fd < 0) return;
		static char line[2048];
		char buf[512]; int len = 0, got = 0, slots = 0;
		bool skip = false;
		while ((got = sceKernelRead(fd, buf, sizeof(buf))) > 0)
			for (int i = 0; i < got; i++) {
				char c = buf[i];
				if (c == '\n') {
					line[len] = 0;
					if (!skip && len && line[0] != '#') { LooksParseLine(line); slots++; }
					len = 0; skip = false;
				} else if (c != '\r') { if (len < (int)sizeof(line) - 1) line[len++] = c; else skip = true; }
			}
		if (len && !skip) { line[len] = 0; if (line[0] != '#') { LooksParseLine(line); slots++; } }
		sceKernelClose(fd);
		Log("More: looks: %d lines read from %s", slots, kLooksFile());
	}
	bool LooksWrite(const char* path)
	{
		int fd = sceKernelOpen(path, SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0666);
		if (fd < 0) return false;
		static char line[2048];
		bool ok = true;
		int n = snprintf(line, sizeof(line), "# GTA6Menu look presets v1: slot|model|count|piece:variant,...|name\n");
		ok &= sceKernelWrite(fd, line, n) == n;
		for (int s = 0; s < kLookCount; s++) {
			const LookSlot& L = s_looks[s];
			if (!L.used || !L.n) continue;
			if (s == kLookCount - 1) n = snprintf(line, sizeof(line), "Q|%08X%08X|%u|", (uint32_t)(L.model >> 32), (uint32_t)L.model, L.n);
			else n = snprintf(line, sizeof(line), "%d|%08X%08X|%u|", s, (uint32_t)(L.model >> 32), (uint32_t)L.model, L.n);
			for (int i = 0; i < L.n; i++)
				n += snprintf(line + n, sizeof(line) - n, "%s%08X:%08X", i ? "," : "", L.p[i].key, L.p[i].arg);
			n += snprintf(line + n, sizeof(line) - n, "|%s\n", L.name);
			ok &= sceKernelWrite(fd, line, n) == n;
		}
		sceKernelClose(fd);
		return ok;
	}

	bool LooksSave()
	{
		const char* tmpPath = "/data/GTA6Menu/presets.txt.new";
		if (LooksWrite(tmpPath) && sceKernelRename(tmpPath, kLooksFile()) >= 0) return true;
		sceKernelUnlink(tmpPath);
		return LooksWrite(kLooksFile());
	}

	int CaptureLook(uint8_t* ped, Piece* out, int max)
	{
		uint32_t h = 0; uint8_t reused = 0;
		Fn<void (*)(uint32_t*, uint8_t*, uint8_t)>(kNewRequest)(&h, &reused, 2);
		if (h == *(uint32_t*)At(kOutfitInvalid)) return -1;
		Fn<void (*)(void*)>(kLock)(At(kOutfitLock));
		bool open = OutfitSlotOk(h) && !OutfitSlot(h)[0x7C];
		if (open) OutfitSlot(h)[0x7B] = 1;
		Fn<void (*)(void*)>(kUnlock)(At(kOutfitLock));
		if (!open) { ReleaseOutfit(h); return -1; }
		int n = -1;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		char cap = Fn<char (*)(void*, uint32_t, int)>(0x29AC4B0)(ped, h, 2);
		if (cap) {
			Fn<void (*)(void*)>(kLock)(At(kOutfitLock));
			if (OutfitSlotOk(h)) {
				uint8_t* S = OutfitSlot(h);
				uint32_t c = *(uint32_t*)(S + 0x4C);
				const Piece* list = *(const Piece**)(S + 0x50);
				n = 0;
				if (list && c && c <= 256 && Readable(list, 8ull * c))
					for (uint32_t i = 0; i < c && n < max; i++) if (list[i].key) out[n++] = list[i];
				if (c > (uint32_t)max) Log("More: looks: ped wears %u pieces, kept %d", c, max);
			}
			Fn<void (*)(void*)>(kUnlock)(At(kOutfitLock));
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		ReleaseOutfit(h);
		return n;
	}

	bool WearsPiece(uint8_t* ped, uint32_t key)
	{
		uint8_t* c7 = Fn<uint8_t* (*)(uint32_t)>(kComp7)(*(uint32_t*)(ped + 0x9C));
		if (!c7 || !Readable(c7 + 0x160, 0x10)) return false;
		uint32_t n = *(uint32_t*)(c7 + 0x160);
		for (uint32_t i = 0; i < n && i < 256; i++) {
			uint8_t* blk = *(uint8_t**)(c7 + 0x168 + 8 * (i / 3));
			uint8_t* rec = blk && Readable(blk + 40 * (i % 3), 8) ? *(uint8_t**)(blk + 40 * (i % 3)) : nullptr;
			if (rec && Readable(rec + 0x50, 8) && *(uint32_t*)(rec + 0x50) == key) return true;
		}
		return false;
	}

	bool ApplyLook(uint8_t* ped, const LookSlot& L)
	{
		if (s_outfitPending) { Result("look: wait, the last change is still loading"); return false; }
		static Piece add[kLookMax];
		int nAdd = 0, skipped = 0;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		for (int i = 0; i < L.n; i++) {
			bool known = false;
			uint32_t cat = PieceCategory(L.p[i].key);
			if (cat && PersistentCategory(cat, &known)) {

				bool all = true;
				for (int j = 0; j < L.n && all; j++) if (PieceCategory(L.p[j].key) == cat && !WearsPiece(ped, L.p[j].key)) all = false;
				if (all) { skipped++; continue; }
			}
			add[nAdd] = L.p[i];
			if (!add[nAdd].arg) add[nAdd].arg = Fn<uint32_t (*)(uint32_t)>(kDefaultVar)(add[nAdd].key);
			nAdd++;
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		Log("More: looks: apply '%s': %d pieces, %d body pieces already worn", L.name, nAdd, skipped);
		if (!nAdd) { Result("look: already wearing it"); return true; }
		uint32_t h = 0; uint8_t reused = 0;
		Fn<void (*)(uint32_t*, uint8_t*, uint8_t)>(kNewRequest)(&h, &reused, 2);
		if (h == *(uint32_t*)At(kOutfitInvalid)) { Result("look: no free slot"); return false; }
		return PrepareOutfit(h, ped, 0, ped, nullptr, 0, add, nAdd);
	}

	void LookRequestRun(uint8_t* ped, int req)
	{
		int op = req >> 8, slot = req & 0xFF;
		if (!s_looks || slot < 0 || slot >= kLookCount) return;
		LookSlot& L = s_looks[slot];
		if (op == LK_Save) {
			if (s_lookPhase != LP::Idle || s_outfitPending) { LookStatus("busy: wait until the last change is done"); return; }
			static Piece got[kLookMax];
			int n = CaptureLook(ped, got, kLookMax);
			uint64_t model = ModelOf(ped);
			if (n <= 0 || !model) { LookStatus("save failed: could not read your look (%d)", n); return; }
			L.used = 1; L.model = model; L.n = (uint16_t)n;
			memcpy(L.p, got, sizeof(Piece) * n);
			CleanName(L.name, sizeof(L.name), s_lookName);
			if (!L.name[0]) snprintf(L.name, sizeof(L.name), slot == kLookCount - 1 ? "Quick save" : "Look %d", slot + 1);
			bool ok = LooksSave();
			LookStatus("saved '%s' (%d pieces)%s", L.name, n, ok ? "" : " - FILE WRITE FAILED");
			for (int i = 0; i < n && i < 6; i++) Log("More: looks: saved piece %d: %08x/%08x cat %08x", i, got[i].key, got[i].arg, PieceCategory(got[i].key));
		} else if (op == LK_Rename) {
			if (!L.used) { LookStatus("slot %d is empty", slot + 1); return; }
			CleanName(L.name, sizeof(L.name), s_lookName);
			if (!L.name[0]) snprintf(L.name, sizeof(L.name), "Look %d", slot + 1);
			LookStatus("renamed to '%s'%s", L.name, LooksSave() ? "" : " - FILE WRITE FAILED");
		} else if (op == LK_Delete) {
			if (!L.used) { LookStatus("slot %d is already empty", slot + 1); return; }
			char old[32]; memcpy(old, L.name, sizeof(old));
			memset(&L, 0, sizeof(L));
			LookStatus("deleted '%s'%s", old, LooksSave() ? "" : " - FILE WRITE FAILED");
		} else if (op == LK_Load || op == LK_LoadSwapped) {

			if (!L.used || !L.n) { LookStatus("slot %d is empty", slot + 1); return; }
			if (s_lookPhase != LP::Idle || s_outfitPending || (op == LK_Load && Gta6::ModelSwapBusy())) { LookStatus("busy: wait until the last change is done"); return; }
			s_lookSlot = slot; s_lookMs = sceKernelGetProcessTime() / 1000;
			uint64_t cur = ModelOf(ped);
			if (op == LK_LoadSwapped) {
				Log("More: looks: load '%s': model %016llx -> %016llx", L.name, (unsigned long long)cur, (unsigned long long)L.model);
				s_lookPhase = LP::SwapWait;
				LookStatus("loading '%s': changing model...", L.name);
			} else if (L.model && cur != L.model) {
				LookStatus("'%s': your model changed meanwhile, press Load again", L.name);
			} else {
				s_lookPhase = LP::Apply;
				LookStatus("loading '%s'...", L.name);
			}
		}
	}

	void StepLooks(uint8_t* ped, uint64_t)
	{
		s_curModel.store(ModelOf(ped));
		int req = s_reqLook.exchange(-1);
		if (req >= 0) LookRequestRun(ped, req);
		if (s_lookPhase == LP::Idle || !s_looks || s_lookSlot < 0) return;
		const LookSlot& L = s_looks[s_lookSlot];
		uint64_t now = sceKernelGetProcessTime() / 1000, el = now - s_lookMs;
		switch (s_lookPhase) {
		case LP::SwapWait:
			if (el < 1500 || Gta6::ModelSwapBusy()) {
				if (el > 30000) { LookStatus("'%s': model change timed out", L.name); s_lookPhase = LP::Idle; }
				return;
			}
			if (ModelOf(ped) != L.model) { LookStatus("'%s': model change failed (%s)", L.name, Gta6::ModelSwapStatus()); s_lookPhase = LP::Idle; return; }
			s_lookPhase = LP::Settle; s_lookMs = now;
			return;
		case LP::Settle:
			if (el >= 1500) s_lookPhase = LP::Apply;
			return;
		case LP::Apply:
			if (s_outfitPending) { if (el > 20000) { LookStatus("'%s': outfit system busy", L.name); s_lookPhase = LP::Idle; } return; }
			if (L.model && ModelOf(ped) != L.model) { LookStatus("'%s': not that model any more", L.name); s_lookPhase = LP::Idle; return; }
			if (!ApplyLook(ped, L)) { LookStatus("'%s': %s", L.name, s_result); s_lookPhase = LP::Idle; return; }
			s_lookPhase = s_outfitPending ? LP::Applying : LP::Idle;
			if (s_lookPhase == LP::Idle) LookStatus("'%s' loaded", L.name);
			else LookStatus("loading '%s': outfit streaming...", L.name);
			s_lookMs = now;
			return;
		case LP::Applying:
			if (s_outfitPending) return;
			LookStatus("'%s' loaded (%s)", L.name, s_result);
			s_lookPhase = LP::Idle;
			return;
		default: s_lookPhase = LP::Idle; return;
		}
	}

	void SetExtra(int idx, bool on)
	{
		uint8_t* veh = *(uint8_t* volatile*)At(kLocalPlayerVeh);
		if (!veh || idx < 0 || idx > 11) { Result("extra: no vehicle"); return; }
		uint8_t* c = Fn<uint8_t* (*)(uint32_t)>(kVehExtras)(*(uint32_t*)(veh + 0x9C));
		if (!c) { Result("extra: vehicle has no extras"); return; }
		c[0x3D40 + 14 * idx] = on;
		c[0x3D41 + 14 * idx] = 1;
		Result("extra %d %s", idx + 1, on ? "on" : "off");
	}

	void EntPos(uint8_t* e, float* x, float* y, float* z)
	{
		*x = *(float*)(e + 0x70) + 32.0f * *(int16_t*)(e + 0x7C);
		*y = *(float*)(e + 0x74) + 32.0f * *(int16_t*)(e + 0x7E);
		*z = *(float*)(e + 0x78);
	}

	void ExplodeAt(float x, float y, float z, int type, bool log);

	void Explode(uint8_t* ped, int type)
	{
		float x, y, z;
		EntPos(ped, &x, &y, &z);
		const float* fwd = (const float*)(ped + 0x50);
		ExplodeAt(x + 10.0f * fwd[0], y + 10.0f * fwd[1], z, type, true);
	}

	void ExplodeAt(float x, float y, float z, int type, bool log)
	{
		alignas(16) uint8_t A[0x180] = {};
		*(uint32_t*)(A + 0x00) = (uint32_t)type;
		float* pos = (float*)(A + 0x10); pos[0] = x; pos[1] = y; pos[2] = z; pos[3] = 0;
		*(float*)(A + 0x3C) = 1.0f;
		*(float*)(A + 0x40) = 1.0f;
		*(float*)(A + 0x48) = 1.0f;
		*(float*)(A + 0x4C) = -1.0f;
		*(uint64_t*)(A + 0x50) = 0x100000000ull;
		A[0x54] = 1; A[0x55] = 0;
		float* up = (float*)(A + 0x60); up[0] = 0; up[1] = 0; up[2] = 1; up[3] = 0;
		*(uint64_t*)(A + 0x84) = 0xFFFFFFFFull;
		*(uint64_t*)(A + 0x90) = 0x27F25C0E00000000ull;
		*(uint32_t*)(A + 0xA8) = 0xFFFCFFFF;
		*(uint64_t*)(A + 0xB0) = 0xFFFFFFFF00000000ull;
		*(uint64_t*)(A + 0xB8) = ~0ull;
		*(uint32_t*)(A + 0xC0) = 0xFFFFFFFF; *(uint32_t*)(A + 0xC4) = 8;
		*(float*)(A + 0x10C) = 1.0f; *(float*)(A + 0x110) = 1.0f; *(float*)(A + 0x114) = 1.0f;
		A[0x128] = 0xFF; A[0x137] = 1;
		*(uint32_t*)(A + 0x13C) = 0xFFFFFFFF;
		Fn<void (*)(void*, int, int)>(kExplode)(A, 1, 6);
		static const int kSlots[] = { 0x20, 0x28, 0x30, 0x70 };
		for (int off : kSlots)
			if (*(void**)(A + off)) Fn<void (*)(void*, void*)>(0x1832910)(*(void**)(A + off), A + off);
		if (log) Result("explosion type %d at %.0f %.0f %.0f", type, x, y, z);
	}

	int ExplodeAll(uint8_t* ped, bool vehicles)
	{
		uint8_t* pool = *(uint8_t**)At(0xE799500 + 8 * (vehicles ? 2 : 3));
		if (!pool || !Readable(pool, 0x30)) return 0;
		uint8_t* base = *(uint8_t**)pool;
		uint32_t stride = *(uint32_t*)(pool + 8), cap = *(uint32_t*)(pool + 0xC);
		uint32_t* gen = *(uint32_t**)(pool + 0x20);
		uint32_t mask = *(uint32_t*)(pool + 0x28);
		if (!base || !gen || !Readable(gen, 4ull * cap)) return 0;
		uint8_t* mine = *(uint8_t* volatile*)At(kLocalPlayerVeh);
		int n = 0;
		for (uint32_t i = 0; i < cap && n < 40; i++) {
			if (mask & ~gen[i]) continue;
			uint8_t* e = base + (uint64_t)i * stride;
			if (e == ped || e == mine || !Readable(e, 0x80)) continue;
			float x, y, z;
			EntPos(e, &x, &y, &z);
			ExplodeAt(x, y, z, vehicles ? 7 : 1, false);
			n++;
		}
		return n;
	}

	uint32_t PoolCapacity(int type)
	{
		uint8_t* pool = *(uint8_t**)At(0xE799500 + 8 * type);
		return pool && Readable(pool, 0x30) ? *(uint32_t*)(pool + 0xC) : 0;
	}

	uint8_t* PoolObject(int type, uint32_t i)
	{
		uint8_t* pool = *(uint8_t**)At(0xE799500 + 8 * type);
		if (!pool) return nullptr;
		uint8_t* base = *(uint8_t**)pool;
		uint32_t stride = *(uint32_t*)(pool + 8), cap = *(uint32_t*)(pool + 0xC);
		uint32_t* gen = *(uint32_t**)(pool + 0x20);
		uint32_t mask = *(uint32_t*)(pool + 0x28);
		if (!base || !gen || i >= cap || (mask & ~gen[i])) return nullptr;
		return base + (uint64_t)i * stride;
	}

	float Dist2(uint8_t* a, uint8_t* b)
	{
		float ax, ay, az, bx, by, bz;
		EntPos(a, &ax, &ay, &az); EntPos(b, &bx, &by, &bz);
		return (ax - bx) * (ax - bx) + (ay - by) * (ay - by) + (az - bz) * (az - bz);
	}

	LookSlot s_undoSlot = {}, s_lockSlot = {};
	bool s_lockOn = false, s_lockApplying = false; uint64_t s_lockNextMs = 0, s_lockRecapMs = 0;
	std::atomic<int> s_reqL3{-1};
	char s_l3Line[80] = "";
	void L3Line(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
	void L3Line(const char* fmt, ...)
	{
		va_list ap; va_start(ap, fmt); vsnprintf(s_l3Line, sizeof(s_l3Line), fmt, ap); va_end(ap);
		Log("[lab3] outfit: %s", s_l3Line);
	}
	bool SameLook(const Piece* a, int na, const Piece* b, int nb)
	{
		if (na != nb) return false;
		for (int i = 0; i < na; i++) {
			bool f = false;
			for (int j = 0; j < nb && !f; j++) f = a[i].key == b[j].key && a[i].arg == b[j].arg;
			if (!f) return false;
		}
		return true;
	}
	void L3UndoCapture(uint8_t* target)
	{
		if (!target || target != s_undoPlayer || s_undoSkip) return;
		static Piece tmp[kLookMax];
		int n = CaptureLook(target, tmp, kLookMax);
		if (n > 0) { memcpy(s_undoSlot.p, tmp, sizeof(Piece) * n); s_undoSlot.n = (uint16_t)n; s_undoSlot.used = 1; snprintf(s_undoSlot.name, sizeof(s_undoSlot.name), "%s", "undo"); }
		if (s_lockOn && !s_lockApplying) s_lockRecapMs = sceKernelGetProcessTime() / 1000 + 4000;
	}
	uint8_t* RandomPedNear(uint8_t* ped, uint8_t* not1, uint8_t* not2);
	void L3Request(uint8_t* ped, int r)
	{
		int op = r & 0xFF, arg = r >> 8;
		switch (op) {
		case 1: {
			int n = CaptureLook(ped, s_lockSlot.p, kLookMax);
			if (n <= 0) { L3Line("lock: could not read your look"); break; }
			s_lockSlot.n = (uint16_t)n; s_lockSlot.used = 1; snprintf(s_lockSlot.name, sizeof(s_lockSlot.name), "%s", "lock");
			s_lockOn = true; s_lockNextMs = sceKernelGetProcessTime() / 1000 + 3000; s_lockRecapMs = 0;
			L3Line("lock outfit on (%d pieces)", n);
			break;
		}
		case 2: s_lockOn = false; L3Line("lock outfit off"); break;
		case 3:
			if (!s_undoSlot.used) { L3Line("undo: nothing to undo"); break; }
			{ LookSlot u = s_undoSlot; s_undoSkip = false; L3UndoCapture(ped); s_undoSkip = true; ApplyLook(ped, u); s_undoSkip = false; }
			L3Line("undo: last look back");
			break;
		case 4: {
			uint8_t* t = NearestPed(ped);
			if (!t) { L3Line("dress: no ped nearby"); break; }
			StartOutfit(t, arg);
			L3Line("dress nearest ped: outfit %d", arg);
			break;
		}
		case 5: {
			uint8_t* t = NearestPed(ped);
			if (!t) { L3Line("load on them: no ped nearby"); break; }
			if (!s_looks || arg < 0 || arg >= kLookCount || !s_looks[arg].used) { L3Line("load on them: slot %d empty", arg + 1); break; }
			if (s_looks[arg].model && ModelOf(t) != s_looks[arg].model) { L3Line("load on them: they are another model"); break; }
			ApplyLook(t, s_looks[arg]);
			L3Line("slot %d put on the nearest ped", arg + 1);
			break;
		}
		case 6: {
			uint8_t* t = NearestPed(ped);
			if (!t) { L3Line("random: no ped nearby"); break; }
			uint8_t* src = RandomPedNear(ped, t, ped);
			if (!src) { L3Line("random: no other ped around to borrow clothes from"); break; }
			LookRequest(src, 1, t, nullptr, 0, "random outfit nearest");
			L3Line("random outfit on the nearest ped");
			break;
		}
		}
	}
	void L3LockStep(uint8_t* ped, uint64_t now)
	{
		if (!s_lockOn || s_outfitPending) return;
		if (s_lockRecapMs && now >= s_lockRecapMs) {
			int n = CaptureLook(ped, s_lockSlot.p, kLookMax);
			if (n > 0) { s_lockSlot.n = (uint16_t)n; Log("[lab3] lock outfit: new look locked (%d pieces)", n); }
			s_lockRecapMs = 0;
			s_lockNextMs = now + 3000;
			return;
		}
		if (now < s_lockNextMs) return;
		s_lockNextMs = now + 3000;
		static Piece cur[kLookMax];
		int n = CaptureLook(ped, cur, kLookMax);
		if (n <= 0 || SameLook(cur, n, s_lockSlot.p, s_lockSlot.n)) return;
		L3Line("lock outfit: the game changed the look (%d -> %d pieces), putting it back", (int)s_lockSlot.n, n);
		s_lockApplying = true; s_undoSkip = true;
		ApplyLook(ped, s_lockSlot);
		s_lockApplying = false; s_undoSkip = false;
	}

	uint8_t* RandomPedNear(uint8_t* ped, uint8_t* not1, uint8_t* not2)
	{
		uint8_t* list[24];
		float x, y, z; Gta6::FunPos(ped, &x, &y, &z);
		int n = Gta6::FunNearby(3, x, y, z, 60.0f, list, 24), k = 0;
		uint8_t* ok[24];
		for (int i = 0; i < n; i++) if (list[i] != not1 && list[i] != not2 && ModelOf(list[i])) ok[k++] = list[i];
		return k ? ok[(sceKernelGetProcessTime() / 1000) % k] : nullptr;
	}
	uint8_t* NearestPed(uint8_t* ped)
	{
		uint8_t* best = nullptr; float bestD = 50.0f * 50.0f;
		for (uint32_t i = 0, cap = PoolCapacity(3); i < cap; i++) {
			uint8_t* e = PoolObject(3, i);
			if (!e || e == ped || !Readable(e, 0xA0)) continue;
			float d = Dist2(e, ped);
			if (d < bestD) { bestD = d; best = e; }
		}
		return best;
	}

	bool QueueDelete(uint8_t* ent)
	{
		uint32_t h = *(uint32_t*)(ent + 0x9C);
		uint8_t* tc = Fn<uint8_t* (*)(uint32_t)>(0x22430)(h);
		if (tc && (__atomic_fetch_or((uint32_t*)(tc + 0x6A4), 1u, __ATOMIC_SEQ_CST) & 1)) return false;
		uint32_t cap = *(uint32_t*)At(0xCC5CD50);
		uint32_t* ctr = (uint32_t*)At(0xCC5CD60);
		uint64_t* buf = *(uint64_t**)At(0xCC5CD58);
		if (!cap || !buf) return false;
		uint32_t old, idx;
		do { old = *ctr; idx = (old + 1) % cap; } while (!__sync_bool_compare_and_swap(ctr, old, idx));
		uint8_t type = ent[0x30];
		uint8_t* pool = *(uint8_t**)At(0xE799500 + 8 * type);
		uint32_t slot = (uint32_t)(((uint64_t)ent - *(uint64_t*)pool) / *(uint32_t*)(pool + 8)) & 0x1FFFF;
		uint32_t gen = (*(uint32_t**)(pool + 0x20))[slot];
		uint32_t i = (idx - 1 < cap - 1) ? idx - 1 : cap - 1;
		buf[i] = ((uint64_t)((gen * 32) & 0xFFC00000)) | slot | ((uint64_t)(type & 0x1F) << 17);
		return true;
	}

	int DeleteNearby(uint8_t* ped, bool vehicles, bool peds)
	{
		uint8_t* mine = *(uint8_t* volatile*)At(kLocalPlayerVeh);
		int n = 0;
		for (int type = 2; type <= 3; type++) {
			if ((type == 2 && !vehicles) || (type == 3 && !peds)) continue;
			for (uint32_t i = 0, cap = PoolCapacity(type); i < cap && n < 80; i++) {
				uint8_t* e = PoolObject(type, i);
				if (!e || e == ped || e == mine || !Readable(e, 0xA0)) continue;
				if (Dist2(e, ped) > 120.0f * 120.0f) continue;
				if (QueueDelete(e)) n++;
			}
		}
		return n;
	}

	void SetEngine(bool on)
	{
		uint8_t* veh = *(uint8_t* volatile*)At(kLocalPlayerVeh);
		if (!veh) { Result("engine: no vehicle"); return; }
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		Fn<void (*)(void*, int, int, int, float)>(0x27FB7C0)(veh, on, 1, on ? 0 : 1, -1.0f);
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		Result("engine %s", on ? "on" : "off");
	}

	NativeInvoker::Ref AnimRefOf(uint8_t* ent);

	void BreakPart(int part)
	{
		uint8_t* veh = *(uint8_t* volatile*)At(kLocalPlayerVeh);
		if (!veh) { Result("break: no vehicle"); return; }
		NativeInvoker::Ref r = AnimRefOf(veh);
		if (!r.Valid()) { Result("break: no vehicle ref"); return; }
		int lo = part < 0 ? 0 : part, hi = part < 0 ? 21 : part;
		for (int p = lo; p <= hi; p++) {
			Log("More: break part %d: E96DF8FD94B93678(veh ref %016llx/%016llx, %d)", p, (unsigned long long)r.lo, (unsigned long long)r.hi, p);
			NativeInvoker::Call c(0xE96DF8FD94B93678ull); c.Arg(r).Arg(p); c.Run();
		}
		Result(part < 0 ? "break: all parts sent" : "break: part %d sent", part);
	}
	void Door(int part, bool open)
	{
		uint8_t* veh = *(uint8_t* volatile*)At(kLocalPlayerVeh);
		if (!veh) { Result("door: no vehicle"); return; }
		if (!open) {

			NativeInvoker::Ref r = AnimRefOf(veh);
			if (r.Valid()) {
				Log("More: door %d shut native A4EE0DA55B00329B(veh ref %016llx/%016llx, %d)", part,
					(unsigned long long)r.lo, (unsigned long long)r.hi, part);
				NativeInvoker::Call c(0xA4EE0DA55B00329Bull); c.Arg(r).Arg(part);
				bool ran = c.Run();
				Log("More: door %d shut native ran %d", part, (int)ran);
				if (ran) { Result("part %d closed", part); return; }
			}
		}
		uint8_t* parts = Fn<uint8_t* (*)(uint32_t)>(0x11310)(*(uint32_t*)(veh + 0x9C));
		if (!parts || !Readable(parts, 0x38)) { Result("door: no part list"); return; }
		int n = *(int*)(parts + 0x24);
		uint8_t* list = *(uint8_t**)(parts + 0x30);
		if (n <= 0 || n > 64 || !list || !Readable(list, 0xC0ull * n)) { Result("door: bad part list"); return; }
		for (int i = 0; i < n; i++) {
			uint8_t* e = list + 0xC0 * i;
			if (*(int*)(e + 0x60) != part) continue;
			int zero = 0;
			Fn<void (*)(void*)>(kLock)(At(kScriptLock));
			Fn<void (*)(void*, int, int*, int, int, float)>(0x3618FF0)(e, open ? 2 : 0, &zero, 0, 1, 1.0f);
			Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
			Result("part %d %s", part, open ? "open" : "closed");
			return;
		}
		Result("part %d not on this vehicle (%d parts)", part, n);
	}

	void Paint(uint8_t r, uint8_t g, uint8_t b)
	{
		uint8_t* veh = *(uint8_t* volatile*)At(kLocalPlayerVeh);
		if (!veh) { Result("paint: no vehicle"); return; }
		uint8_t* L = *(uint8_t**)(veh + 0x28);
		if (!L || !Readable(L, 0x30) || !(L[0x2E] & 0x10)) { Result("paint: no colour record"); return; }
		uint32_t n = *(uint32_t*)(L + 0x1C);
		uint8_t** arr = *(uint8_t***)(L + 0x20);
		if (!arr || n > 256 || !Readable(arr, 8ull * n)) { Result("paint: bad list"); return; }
		for (uint32_t i = 0; i < n; i++) {
			uint8_t* x = arr[i];
			if (!x || !Readable(x, 0x160) || *(uint32_t*)(x + 0x10) != 21) continue;
			*(float*)(x + 0x150) = r / 255.0f;
			*(float*)(x + 0x154) = g / 255.0f;
			*(float*)(x + 0x158) = b / 255.0f;
			if (!(x[0x18] & 2)) {
				uint8_t* y = *(uint8_t**)(x + 8);
				if (y && Readable(y, 0x18)) y[0x17] |= 0x80;
				x[0x18] |= 2;
			}
			Result("paint %u %u %u", r, g, b);
			return;
		}
		Result("paint: colour record not found");
	}

	void Invisible(uint8_t* ped, bool vehicle, bool hide)
	{
		uint8_t* ent = vehicle ? *(uint8_t* volatile*)At(kLocalPlayerVeh) : ped;
		if (!ent) { Result("invisible: no vehicle"); return; }
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		if (hide) {
			uint8_t* c = Fn<uint8_t* (*)(void*)>(0x370B4F0)(ent);
			if (c) c[0x10] |= 0x10;
			if (vehicle) Fn<void (*)(void*, int, int, int)>(0x3102550)(ent, 0, 0, 0);
		} else {
			uint8_t* c = Fn<uint8_t* (*)(uint32_t)>(0xDA4EB0)(*(uint32_t*)(ent + 0x9C));
			if (c) c[0x10] &= ~0x10;
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		Result("%s %s", vehicle ? "vehicle" : "player", hide ? "hidden" : "visible");
	}

	bool s_meteors = false, s_blackHole = false;
	uint64_t s_lastMeteorMs = 0;
	uint32_t s_rand = 0x1234567;
	float Rand01() { s_rand = s_rand * 1664525u + 1013904223u; return (s_rand >> 8) / 16777216.0f; }

	void StepFun(uint8_t* ped, uint64_t now)
	{
		float px, py, pz;
		EntPos(ped, &px, &py, &pz);
		if (s_meteors && now - s_lastMeteorMs > 350) {
			s_lastMeteorMs = now;
			float a = Rand01() * 6.2832f, d = 12.0f + Rand01() * 35.0f;
			float c = 1.0f - a * a / 2 + a * a * a * a / 24, s = a - a * a * a / 6 + a * a * a * a * a / 120;
			if (a > 3.1416f) { float b = a - 3.1416f; c = -(1.0f - b * b / 2 + b * b * b * b / 24); s = -(b - b * b * b / 6 + b * b * b * b * b / 120); }
			ExplodeAt(px + c * d, py + s * d, pz, (int)(Rand01() * 3) == 0 ? 7 : 1, false);
		}
		if (s_blackHole) {
			const float* f = (const float*)(ped + 0x50);
			float hx = px + f[0] * 25.0f, hy = py + f[1] * 25.0f, hz = pz + 8.0f;
			uint8_t* mine = *(uint8_t* volatile*)At(kLocalPlayerVeh);
			int n = 0;
			for (int type = 2; type <= 3 && n < 60; type++)
				for (uint32_t i = 0, cap = PoolCapacity(type); i < cap && n < 60; i++) {
					uint8_t* e = PoolObject(type, i);
					if (!e || e == ped || e == mine || !Readable(e, 0xA0)) continue;
					float ex, ey, ez;
					EntPos(e, &ex, &ey, &ez);
					float dx = hx - ex, dy = hy - ey, dz = hz - ez, d2 = dx * dx + dy * dy + dz * dz;
					if (d2 > 90.0f * 90.0f || d2 < 1.0f) continue;
					float k = 18.0f / (1.0f + d2 * 0.0004f);
					float inv = 1.0f / (d2 > 1 ? (float)__builtin_sqrtf(d2) : 1.0f);
					Gta6::SetEntityVelocity(e, dx * inv * k, dy * inv * k, dz * inv * k);
					n++;
				}
		}
	}

	void PedCannon(uint8_t* ped);

	uint32_t s_cannonHandle = 0;
	int s_cannonTries = 0;
	float s_cannonDir[2] = {};

	void StepCannon()
	{
		if (!s_cannonTries) return;
		s_cannonTries--;
		for (uint32_t i = 0, cap = PoolCapacity(3); i < cap; i++) {
			uint8_t* e = PoolObject(3, i);
			if (!e || !Readable(e, 0xA0) || *(uint32_t*)(e + 0x9C) != s_cannonHandle) continue;
			Gta6::SetEntityVelocity(e, s_cannonDir[0] * 45.0f, s_cannonDir[1] * 45.0f, 8.0f);
			if (s_cannonTries < 52) { Result("ped cannon fired"); s_cannonTries = 0; }
			return;
		}
		if (!s_cannonTries) Result("cannon: clone not found");
	}

	const int kMaxCats = 48;
	const char* s_catName[kMaxCats];
	uint16_t s_catFirst[kMaxCats], s_catCount[kMaxCats];
	uint16_t s_catItems[kLocationCount];
	int s_catTotal = 0;
	char s_locName[kLocationCount][36];
	int s_locNamesDone = 0;

	int CategoryOf(const char* name)
	{
		for (int c = 0; c < s_catTotal; c++) if (strcmp(s_catName[c], name) == 0) return c;
		if (s_catTotal >= kMaxCats) return -1;
		s_catName[s_catTotal] = name;
		return s_catTotal++;
	}

	void BuildLocationIndex()
	{
		uint16_t total[kMaxCats] = {};
		for (int i = 0; i < kLocationCount; i++) {
			if (kLocations[i].z < -50.0f) continue;
			int c = CategoryOf(kLocations[i].category);
			if (c >= 0) total[c]++;
		}
		int used = 0;
		for (int c = 0; c < s_catTotal; c++) { s_catFirst[c] = (uint16_t)used; used += total[c]; s_catCount[c] = 0; }
		for (int i = 0; i < kLocationCount; i++) {
			if (kLocations[i].z < -50.0f) continue;
			int c = CategoryOf(kLocations[i].category);
			if (c >= 0) s_catItems[s_catFirst[c] + s_catCount[c]++] = (uint16_t)i;
		}
	}

	void ResolveLocationNames()
	{
		for (int k = 0; k < 64 && s_locNamesDone < kLocationCount; k++, s_locNamesDone++) {
			int i = s_locNamesDone;
			if (!LabelText(kLocationLabel[i], s_locName[i], sizeof(s_locName[i])))
				snprintf(s_locName[i], sizeof(s_locName[i]), "%s", kLocations[i].name);
		}
	}

	struct Functor32;
	int CloneHandle(uint8_t* ped);

	struct Functor32 { void* cap; void* invoke; void* manager; void* destroy; };
	void ClonePlayer(uint8_t* ped)
	{
		static uint64_t dummy[2];
		Functor32 a = { dummy, At(kFunctorNop), At(kFunctorCopy), At(kFunctorNop) };
		Functor32 b = a;
		int h = Fn<int (*)(void*, int, int, int, int, int, Functor32, Functor32)>(kPedClone)(ped, 1, 0, 0, 0, 33, a, b);
		Result("clone: handle %08x", (unsigned)h);
	}

	int CloneHandle(uint8_t* ped)
	{
		static uint64_t dummy[2];
		Functor32 a = { dummy, At(kFunctorNop), At(kFunctorCopy), At(kFunctorNop) };
		return Fn<int (*)(void*, int, int, int, int, int, Functor32, Functor32)>(kPedClone)(ped, 1, 0, 0, 0, 33, a, a);
	}

	void PedCannon(uint8_t* ped)
	{
		int h = CloneHandle(ped);
		if (h == -1) { Result("cannon: clone failed"); return; }
		s_cannonHandle = (uint32_t)h;
		s_cannonTries = 60;
		s_cannonDir[0] = ((const float*)(ped + 0x50))[0];
		s_cannonDir[1] = ((const float*)(ped + 0x50))[1];
	}

	int s_dumpNo = 0;
	int s_dumpFd = -1;

	void DumpChunk(const char* name, const void* p, uint32_t len)
	{
		if (s_dumpFd < 0 || !p || !Readable(p, len)) return;
		char hdr[32] = {};
		snprintf(hdr, 20, "%s", name);
		*(uint64_t*)(hdr + 20) = (uint64_t)p;
		*(uint32_t*)(hdr + 28) = len;
		sceKernelWrite(s_dumpFd, hdr, 32);
		sceKernelWrite(s_dumpFd, p, len);
	}

	void DumpTree(const char* name, uint8_t* p, uint32_t len, int ptrs, uint32_t childLen)
	{
		if (!p || !Readable(p, len)) return;
		DumpChunk(name, p, len);
		for (int i = 0; i < ptrs && (uint32_t)(i * 8 + 8) <= len; i++) {
			uint8_t* c = *(uint8_t**)(p + i * 8);
			if ((uint64_t)c < 0x100000000ull || ((uint64_t)c & 7)) continue;
			char n[20];
			snprintf(n, sizeof(n), "%s+%x", name, i * 8);
			DumpChunk(n, c, childLen);
		}
	}

	void Dump(uint8_t* ped)
	{
		char path[64];
		snprintf(path, sizeof(path), "/data/GTA6Menu/dump_%d.bin", s_dumpNo);
		s_dumpFd = sceKernelOpen(path, SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0666);
		if (s_dumpFd < 0) { Result("dump: cannot write %s", path); return; }
		uint32_t h = *(uint32_t*)(ped + 0x9C);
		DumpChunk("ped", ped, 0x800);
		DumpChunk("flags40", Fn<uint8_t* (*)(uint32_t)>(0x788D0)(h), 0x400);
		uint8_t* res = Fn<uint8_t* (*)(uint32_t)>(0x5F3320)(h);
		DumpTree("res15", res, 0x100, 32, 0x100);
		if (res) {
			uint8_t* r20 = *(uint8_t**)(res + 0x20);
			DumpTree("res15.20", r20, 0x200, 64, 0x200);
		}
		DumpChunk("player4A", Fn<uint8_t* (*)(uint32_t)>(0x1637050)(h), 0x6000);
		DumpChunk("stat", Fn<uint8_t* (*)(uint32_t)>(0x1421A0)(h), 0x11000);
		sceKernelClose(s_dumpFd);
		s_dumpFd = -1;
		Result("dump %d written", s_dumpNo);
		s_dumpNo++;
	}

	int s_vehDumpNo = 0;

	void DumpVehicle()
	{
		uint8_t* veh = *(uint8_t* volatile*)At(kLocalPlayerVeh);
		if (!veh) { Result("vehicle dump: no vehicle"); return; }
		char path[64];
		snprintf(path, sizeof(path), "/data/GTA6Menu/veh_%d.bin", s_vehDumpNo);
		s_dumpFd = sceKernelOpen(path, SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0666);
		if (s_dumpFd < 0) { Result("vehicle dump: cannot write"); return; }
		uint32_t h = *(uint32_t*)(veh + 0x9C);
		DumpTree("veh", veh, 0x2000, 512, 0x800);
		static const uint64_t kSafeGetters[] = { 0x747AA0, 0x69CB50, 0x1707F0, 0xDFB600 };
		int found = 0;
		for (uint64_t g : kSafeGetters) {
			uint8_t* c = Fn<uint8_t* (*)(uint32_t)>(g)(h);
			if (!c) continue;
			char n[20];
			snprintf(n, sizeof(n), "c%llx", (unsigned long long)g);
			DumpTree(n, c, 0x1000, 128, 0x400);
			found++;
		}
		sceKernelClose(s_dumpFd);
		s_dumpFd = -1;
		Result("vehicle dump %d: %d components", s_vehDumpNo, found);
		s_vehDumpNo++;
	}

	int s_objDumpNo = 0, s_objFd = -1;
	uint32_t s_objPos = 0, s_objCount = 0;

	void StartObjectDump()
	{
		if (s_objFd >= 0) return;
		char path[64];
		snprintf(path, sizeof(path), "/data/GTA6Menu/obj_%d.bin", s_objDumpNo);
		s_objFd = sceKernelOpen(path, SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0666);
		if (s_objFd < 0) { Result("object dump: cannot write"); return; }
		s_objPos = 0; s_objCount = 0;
		Result("object dump %d: writing...", s_objDumpNo);
	}

	void StepObjectDump()
	{
		if (s_objFd < 0) return;
		uint32_t cap = PoolCapacity(4);
		uint32_t end = s_objPos + 1500 < cap ? s_objPos + 1500 : cap;
		int written = 0;
		for (uint32_t i = s_objPos; i < end && written < 300; i++, s_objPos++) {
			uint8_t* e = PoolObject(4, i);
			if (!e || !Readable(e, 0x100)) continue;
			char hdr[32] = {};
			snprintf(hdr, 20, "o%u", i);
			*(uint64_t*)(hdr + 20) = (uint64_t)e;
			*(uint32_t*)(hdr + 28) = 0x100;
			sceKernelWrite(s_objFd, hdr, 32);
			sceKernelWrite(s_objFd, e, 0x100);
			written++; s_objCount++;
		}
		if (s_objPos >= cap) {
			sceKernelClose(s_objFd);
			s_objFd = -1;
			Result("object dump %d: %u objects", s_objDumpNo, s_objCount);
			s_objDumpNo++;
		}
	}

	const int kMaxItemNames = 1024;
	uint32_t s_itemHash[kMaxItemNames];
	char s_itemName[kMaxItemNames][40];
	int s_itemNames = 0;
	bool s_itemNamesDone = false;

	int s_labelOffHits[64];
	bool FindLabelInRow(uint8_t* row, char* dst, size_t cap)
	{
		uint8_t* sub = *(uint8_t**)(row + 8);
		uint16_t cnt = *(uint16_t*)(row + 0x10);
		if (!sub || !cnt || !Readable(sub, 0x40)) return false;
		uint8_t* blocks[5] = { sub, nullptr, nullptr, nullptr, nullptr };
		int nb = 1;
		for (int q = 0; q < 8 && nb < 5; q++) {
			uint8_t* p = *(uint8_t**)(sub + 8 * q);
			if ((uint64_t)p > 0x100000000ull && !((uint64_t)p & 7) && Readable(p, 0x100)) blocks[nb++] = p;
		}
		for (int b = 0; b < nb; b++) {
			uint32_t len = b == 0 ? 0x40 : 0x100;
			for (uint32_t off = 0; off + 4 <= len; off += 4) {
				uint32_t v = *(uint32_t*)(blocks[b] + off);
				if (v < 0x10000 || v == 0xFFFFFFFF) continue;
				if (LabelText(v, dst, cap)) {
					int k = (b * 0x100 + off) / 4;
					if (k < 64) s_labelOffHits[k]++;
					return true;
				}
			}
		}
		return false;
	}

	const uint64_t kItemDefDb = 0xD827218;
	const uint64_t kItemDefBase = 0xE67DAC0;
	const uint32_t kDefScan        = 0x80;
	uint8_t* s_itemDef[kMaxItemNames];
	uint32_t s_itemDefMask[kMaxItemNames];
	int s_itemDbTries = 0;
	uint64_t s_itemDbLastMs = 0;

	struct RegionCache {
		uint64_t lo = 0, hi = 0;
		bool Ok(const void* p, uint64_t len)
		{
			uint64_t a = (uint64_t)p;
			if (!a) return false;
			if (a >= lo && a + len <= hi) return true;
			SceKernelVirtualQueryInfo info;
			if (sceKernelVirtualQuery(p, 0, &info, sizeof(info)) < 0) return false;
			if (!info.isCommitted || !(info.protection & SCE_KERNEL_PROT_CPU_READ)) return false;
			lo = (uint64_t)info.start; hi = (uint64_t)info.end;
			return a >= lo && a + len <= hi;
		}
	};

	int MatchItemDefs(const uint32_t* hashes, uint32_t n)
	{
		memset(s_itemDef, 0, sizeof(s_itemDef));
		uint8_t* db = *(uint8_t* volatile*)At(kItemDefDb);
		uint8_t* recBase = *(uint8_t* volatile*)At(kItemDefBase);
		if (!db || !recBase || !Readable(db, 0x28)) { Log("More: item def DB: not readable (db %p base %p)", db, recBase); return -1; }
		uint32_t cnt = *(uint32_t*)(db + 0x14);
		uint32_t* offs = *(uint32_t**)(db + 0x18);
		uint8_t ready = db[0x20], ready2 = db[0x21];
		if (ready != 1 || ready2 == 1 || !cnt || cnt > 200000 || !Readable(offs, 4ull * cnt)) {
			Log("More: item def DB not ready (count %u, flags %u/%u, offs %p)", cnt, ready, ready2, offs);
			return -1;
		}
		RegionCache rc;
		int matched = 0;
		for (uint32_t i = 0; i < cnt; i++) {
			uint8_t* rec = recBase + offs[i];
			if (!rc.Ok(rec, kDefScan)) continue;
			uint32_t h = *(uint32_t*)(rec + 0x1C);

			uint32_t lo = 0, hi = n;
			while (lo < hi) { uint32_t mid = (lo + hi) / 2; if (hashes[mid] < h) lo = mid + 1; else hi = mid; }
			if (lo < n && hashes[lo] == h && !s_itemDef[lo]) { s_itemDef[lo] = rec; matched++; }
		}
		Log("More: item def DB: %u records, %d of %u give-table items matched", cnt, matched, n);
		if (matched) {
			for (uint32_t i = 0, shown = 0; i < n && shown < 2; i++) {
				if (!s_itemDef[i]) continue;
				const uint32_t* w = (const uint32_t*)s_itemDef[i];
				Log("More: item def %08x: %08x %08x %08x %08x %08x %08x %08x %08x | %08x %08x %08x %08x %08x %08x %08x %08x",
					hashes[i], w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], w[8], w[9], w[10], w[11], w[12], w[13], w[14], w[15]);
				shown++;
			}
		}
		return matched ? 1 : 0;
	}

	void ResolveItemNames()
	{
		uint8_t* tbl = *(uint8_t* volatile*)At(0xC31EE78);
		uint32_t n = *(volatile uint16_t*)At(0xC31EE80);
		if (!tbl || !n || !Readable(tbl, 24ull * n)) return;
		if (n > kMaxItemNames) n = kMaxItemNames;
		for (uint32_t i = 0; i < n; i++) s_itemHash[i] = *(uint32_t*)(tbl + 24 * i);

		uint64_t now = sceKernelGetProcessTime() / 1000;
		if (s_itemDbTries < 6 && now - s_itemDbLastMs < 5000 && s_itemDbTries > 0) return;
		s_itemDbLastMs = now;
		int db = MatchItemDefs(s_itemHash, n);
		if (db < 0 && ++s_itemDbTries < 6) return;

		int offHits[kDefScan / 4] = {};
		memset(s_itemDefMask, 0, sizeof(s_itemDefMask));
		char tmp[40];
		for (uint32_t i = 0; i < n && db > 0; i++) {
			if (!s_itemDef[i]) continue;
			for (uint32_t k = 0; k < kDefScan / 4; k++) {
				if (k == 0x1C / 4) continue;
				uint32_t v = *(uint32_t*)(s_itemDef[i] + 4 * k);
				if (v < 0x10000 || v == 0xFFFFFFFF) continue;
				if (LabelText(v, tmp, sizeof(tmp))) { s_itemDefMask[i] |= 1u << k; offHits[k]++; }
			}
		}

		uint32_t trusted = 0; int best = -1;
		for (int k = 0; k < (int)(kDefScan / 4); k++) {
			if (offHits[k] && (best < 0 || offHits[k] > offHits[best])) best = k;
			if (offHits[k] >= 10) trusted |= 1u << k;
			if (offHits[k]) Log("More: item def +0x%02x resolves for %d items", 4 * k, offHits[k]);
		}
		if (best >= 0) trusted |= 1u << best;

		int named = 0, byDirect = 0, byDef = 0, byRow = 0;
		int fd = sceKernelOpen("/data/GTA6Menu/items.txt", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0666);
		for (uint32_t i = 0; i < n; i++) {
			uint32_t h = s_itemHash[i];
			const char* src = "-";
			s_itemName[i][0] = 0;
			if (LabelText(h, s_itemName[i], sizeof(s_itemName[i]))) { byDirect++; src = "label"; }
			else if (s_itemDef[i] && (s_itemDefMask[i] & trusted)) {
				uint32_t m = s_itemDefMask[i] & trusted;
				int k = (best >= 0 && (m >> best) & 1) ? best : __builtin_ctz(m);
				if (LabelText(*(uint32_t*)(s_itemDef[i] + 4 * k), s_itemName[i], sizeof(s_itemName[i]))) { byDef++; src = "def"; }
			}
			if (!s_itemName[i][0] && FindLabelInRow(tbl + 24 * i, s_itemName[i], sizeof(s_itemName[i]))) { byRow++; src = "row"; }
			if (s_itemName[i][0]) named++;
			if (fd >= 0) {
				char line[96];
				int len = s_itemName[i][0] ? snprintf(line, sizeof(line), "%3u %08x %s [%s]\n", i, h, s_itemName[i], src)
				                           : snprintf(line, sizeof(line), "%3u %08x 0x%08X\n", i, h, h);
				sceKernelWrite(fd, line, len);
			}
		}
		if (fd >= 0) sceKernelClose(fd);
		s_itemNames = (int)n;
		s_itemNamesDone = true;
		Log("More: item names: %d of %u resolved (label %d, def %d, row %d; list in items.txt)", named, n, byDirect, byDef, byRow);
		for (int k = 0; k < 64; k++) if (s_labelOffHits[k]) Log("More: item label found at block %d +0x%x: %d items", k * 4 / 0x100, (k * 4) % 0x100, s_labelOffHits[k]);
	}

	int FindCashStacks(uint8_t* inv, uint8_t** out, int max)
	{
		uint8_t* v = *(uint8_t**)(inv + 0x10);
		if (!v || !Readable(v, 0x70)) return 0;
		uint32_t nb = *(uint32_t*)(v + 0x60);
		uint8_t* bk = *(uint8_t**)(v + 0x68);
		if (!bk || !nb || nb > 65536 || !Readable(bk, 400ull * nb)) return 0;
		int n = 0;
		for (uint32_t b = 0; b < nb && n < max; b++) {
			uint8_t* B = bk + 400 * b;
			for (int j = 0; j < 16 && n < max; j++) {
				if ((int8_t)B[j] < 0) continue;
				uint8_t* group = *(uint8_t**)(B + 16 + 24 * j + 0x10);
				if (!group || !Readable(group, 0x18)) continue;
				uint8_t** items = *(uint8_t***)(group + 8);
				uint16_t cnt = *(uint16_t*)(group + 0x10);
				if (!items || !Readable(items, 8ull * cnt)) continue;
				for (uint16_t k = 0; k < cnt && n < max; k++) {
					uint8_t* it = items[k];
					if (!it || !Readable(it, 0x48)) continue;
					uint8_t* def = *(uint8_t**)(it + 0x38);
					if (def && Readable(def, 0x10) && *(uint32_t*)(def + 8) == kCash) out[n++] = it;
				}
			}
		}
		return n;
	}

	void SetCash(uint8_t* ped, bool stash, int64_t amount, bool add)
	{
		uint8_t* inv = Inventory(ped);
		if (!inv) { Result("money: no inventory"); return; }
		int64_t before = stash ? Fn<int64_t (*)()>(0x3BA9500)() : Fn<int64_t (*)()>(0x3BA94C0)();
		uint8_t* stacks[32];
		int n = FindCashStacks(inv, stacks, 32);
		for (int i = 0; i < n; i++)
			Log("More: cash stack %d: %p amount %lld location %08x", i, stacks[i], (long long)*(int64_t*)(stacks[i] + 0x18),
				*(uint32_t*)(stacks[i] + 0x40));
		uint8_t* target = nullptr;
		for (int i = 0; i < n && !target; i++) if (*(int64_t*)(stacks[i] + 0x18) == before) target = stacks[i];
		if (!target) { Result(stash ? "money: stash stack not found" : "money: pick up some cash first"); return; }
		int64_t value = add ? before + amount : amount;
		if (value < 0) value = 0;
		uint8_t* v = *(uint8_t**)(inv + 0x10);
		Fn<void (*)(void*)>(kLock)(v + 0x20);
		*(int64_t*)(target + 0x18) = value;
		Fn<void (*)(void*)>(kUnlock)(v + 0x20);
		int64_t after = stash ? Fn<int64_t (*)()>(0x3BA9500)() : Fn<int64_t (*)()>(0x3BA94C0)();
		Result("%s $%lld -> $%lld", stash ? "stash" : "cash", (long long)before, (long long)after);
		ReadCash(ped);
	}

	const uint64_t kInvAddQty = 0x36FC1E0;
	const uint64_t kSvcReady = 0x1FA3AA0;
	const uint64_t kSvc = 0xDCECE90;
	const uint64_t kTxnFailId = 0xD796260;
	const uint32_t kReasonSetQty = 0x4EB1A91A;
	const uint32_t kPropDefLoc   = 0xE4DF0BD5;

	uint8_t s_svcSave[0x31A8];
	uint8_t s_svcClient[0x400];

	void SvcSpoofBegin()
	{
		uint8_t* S = (uint8_t*)At(kSvc);
		memcpy(s_svcSave, S, sizeof(s_svcSave));
		*(uint32_t*)(S + 4) = 3;
		for (int k = 0; k < 4; k++) {
			uint8_t* r = S + k * 0xC60;
			if (!*(uint64_t*)(r + 0xC80)) *(uint64_t*)(r + 0xC80) = (uint64_t)s_svcClient;
			if (*(int64_t*)(r + 0x60) == -1) *(uint64_t*)(r + 0x60) = 1;
			if (*(uint32_t*)(r + 0x68) == 682) *(uint32_t*)(r + 0x68) = 0;
			*(uint16_t*)(r + 0x70) = 0;
		}
	}
	void SvcSpoofEnd() { memcpy(At(kSvc), s_svcSave, sizeof(s_svcSave)); }

	uint32_t* CashDefaultLocation()
	{
		uint8_t* db = *(uint8_t**)At(kLocationDb);
		if (!db || !Readable(db, 0xC0)) return nullptr;
		uint8_t* rows = *(uint8_t**)(db + 0x58);
		uint16_t n = *(uint16_t*)(db + 0x60);
		if (!rows || !n || !Readable(rows, 0x68ull * n)) return nullptr;
		int lo = 0, hi = n - 1;
		while (lo <= hi) {
			int mid = (lo + hi) >> 1;
			uint8_t* row = rows + 0x68 * mid;
			uint32_t h = *(uint32_t*)row;
			if (h == kCash) {
				uint8_t* P = *(uint8_t**)(row + 8);
				if (!P || !Readable(P, 0x18)) return nullptr;
				uint32_t* kv = *(uint32_t**)(P + 8);
				uint16_t c = *(uint16_t*)(P + 0x10);
				if (!kv || !Readable(kv, 8ull * c)) return nullptr;
				for (uint16_t i = 0; i < c; i++) if (kv[2 * i] == kPropDefLoc) return &kv[2 * i + 1];
				return nullptr;
			}
			if (h < kCash) lo = mid + 1; else hi = mid - 1;
		}
		return nullptr;
	}

	void AddCashOnHand(uint8_t* ped, int64_t amount)
	{
		uint8_t* inv = Inventory(ped);
		if (!inv || amount <= 0) { Result("cash: no inventory"); return; }
		uint8_t* v = *(uint8_t**)(inv + 0x10);
		if (!v || !Readable(v, 0x78) || !*(uint64_t*)(v + 0x70)) { Result("cash: inventory not ready"); return; }

		Log("More: add cash: on-hand location row %p", LocationEntry(kOnHand));

		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		int64_t before = Fn<int64_t (*)()>(0x3BA94C0)();
		int64_t stashBefore = Fn<int64_t (*)()>(0x3BA9500)();
		uint32_t* defLoc = CashDefaultLocation();
		uint32_t oldLoc = defLoc ? *defLoc : 0;
		if (defLoc && oldLoc != kOnHand) *defLoc = kOnHand;

		SvcSpoofBegin();
		bool gate = Fn<bool (*)(void*)>(kSvcReady)(At(kSvc));
		uint32_t out = 0;
		Fn<void (*)(uint32_t*, uint8_t*, uint32_t, int64_t, uint32_t, uint32_t)>(kInvAddQty)(&out, inv, kCash, amount, kReasonSetQty, 0);
		SvcSpoofEnd();

		if (defLoc && oldLoc != kOnHand) *defLoc = oldLoc;
		int64_t after = Fn<int64_t (*)()>(0x3BA94C0)();
		int64_t stashAfter = Fn<int64_t (*)()>(0x3BA9500)();
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));

		uint32_t fail = *(volatile uint32_t*)At(kTxnFailId);
		Log("More: add cash %lld: gate %d, inv %p (+408 %p), default loc %08x%s, txn %08x %s, hand %lld -> %lld, stash %lld -> %lld",
			(long long)amount, gate, inv, *(uint8_t**)(inv + 408), oldLoc, defLoc ? "" : " (prop not found)",
			out, out == fail ? "FAILED" : "ok", (long long)before, (long long)after, (long long)stashBefore, (long long)stashAfter);
		if (out == fail) Result("cash: add failed (see log)");
		else Result("cash $%lld -> $%lld", (long long)before, (long long)after);
		ReadCash(ped);
	}

	const uint64_t kStatsMgr = 0xDCECD10;
	const uint64_t kStatLookup = 0x1C73700;
	const uint32_t kScopeStory000   = 0x5B5EEFFE;
	const uint32_t kMissionDoneBase = 0x88B7A27F;
	const uint32_t kTotalProgress   = 0xD3526971;
	const uint32_t kItemStory       = 0xAE6E9C22;
	struct StatKey { uint32_t base, item, scope, mod; };
	void* StatObj(uint32_t base, uint32_t item, uint32_t scope)
	{
		uint8_t* m = *(uint8_t* volatile*)At(kStatsMgr);
		if (!m || !Readable(m, 0x2A0)) return nullptr;
		StatKey k{base, item, scope, 0xFFFFFFFFu};
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		void* o = Fn<void* (*)(void*, const StatKey*)>(kStatLookup)(m + 8, &k);
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		return o;
	}
	template <typename R> R StatV(void* o, uint32_t off) { return (*(R (**)(void*))(*(uint8_t**)o + off))(o); }
	double StatValue(void* o)
	{
		switch (*(*(uint8_t**)o - 17)) {
		case 1: return StatV<int32_t>(o, 0x70);
		case 2: return StatV<float>(o, 0x80);
		case 5: return StatV<uint8_t>(o, 0x90);
		case 6: return StatV<uint16_t>(o, 0x98);
		case 7: return StatV<uint32_t>(o, 0xA0);
		case 8: return (double)StatV<uint64_t>(o, 0xA8);
		case 9: return (double)StatV<int64_t>(o, 0x78);
		default: return StatV<uint8_t>(o, 0x88);
		}
	}
	float StoryPercent()
	{
		StatKey k{kTotalProgress, kItemStory, kScopeStory000, 0xFFFFFFFFu}; float v = 0;
		NativeInvoker::Call c(0x63953AB228519363ull);
		c.Arg((uint64_t)(uintptr_t)&k).Arg((uint64_t)(uintptr_t)&v);
		return (c.Run() && (c.Get<uint64_t>() & 0xFF)) ? v : -1.0f;
	}
	bool TagActive(uint32_t tag)
	{
		NativeInvoker::Call c(0xD0D3FDB70A5FEE95ull);
		c.Arg((uint64_t)tag);
		return c.Run() && (c.Get<uint64_t>() & 0xFF);
	}

	void LogStatsWithBase(uint32_t base)
	{
		uint8_t* m = *(uint8_t* volatile*)At(kStatsMgr);
		if (!m || !Readable(m, 0x2A0)) { Log("[enum] no stats mgr"); return; }
		uint8_t* tbl = m + 8;
		uint32_t groups = *(uint32_t*)(tbl + 16), count = *(uint32_t*)(tbl + 20);
		uint8_t* g = *(uint8_t**)(tbl + 24);
		Log("[enum] base %08X: table groups=%u count=%u", base, groups, count);
		if (!g || !groups || groups > 0x10000 || !Readable(g, (uint64_t)groups * 400)) return;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		int hits = 0, scanned = 0;
		for (uint32_t gi = 0; gi < groups; gi++) {
			uint8_t* grp = g + 400ull * gi;
			for (int i = 0; i < 16; i++) {
				if ((int8_t)grp[i] < 0) continue;
				uint32_t* e = (uint32_t*)(grp + 16 + 24 * i);
				scanned++;
				if (base && e[0] != base) continue;
				if (!base && e[1] != 0) continue;
				void* o = *(void**)(e + 4);
				const char* name = "";
				for (int r = 0; r < kMissionCount; r++) if (kMissions[r].hash == e[2]) { name = kMissions[r].id; break; }
				if (base && o && Readable(o, 8)) { if (hits < 400) Log("[enum] %08X %08X scope %08X %-14s = %.0f", e[0], e[1], e[2], name, StatValue(o)); }
				else if (!base && hits < 3000 && name[0]) Log("[enum] base %08X scope %08X %s", e[0], e[2], name);
				hits++;
			}
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		Log("[enum] done: %d of %d entries matched", hits, scanned);
	}
	int s_missionResult[kMissionCount];
	std::atomic<bool> s_reqProgress{false};
	std::atomic<int> s_progDone{-1};
	float s_progPercent = -1.0f;
	int s_progChTags = 0, s_progChMissions = 0, s_progMissing = 0;
	char s_progLast[48] = "";

	const uint64_t kStatsReady = 0xC354F30;
	bool StatSetIntK(uint32_t base, uint32_t item, uint32_t scope, int value)
	{
		StatKey k{base, item, scope, 0xFFFFFFFFu};
		NativeInvoker::Call c(0x6A19A1115B220A20ull);
		c.Arg((uint64_t)(uintptr_t)&k).Arg(value);
		return c.Run() && (c.Get<uint64_t>() & 0xFF);
	}
	bool StatSetFloatK(uint32_t base, uint32_t item, uint32_t scope, float value)
	{
		StatKey k{base, item, scope, 0xFFFFFFFFu};
		NativeInvoker::Call c(0xEF3A1097B7E42095ull);
		c.Arg((uint64_t)(uintptr_t)&k).Arg(value);
		return c.Run() && (c.Get<uint64_t>() & 0xFF);
	}
	std::atomic<int> s_reqStoryPct{-1};
	void SetStoryTo(int pct)
	{
		if (*(volatile uint8_t*)At(kStatsReady) != 1) { Result("story: stats not ready (load into the game first)"); return; }
		int mainCount = 0;
		for (int i = 0; i < kMissionCount; i++) if (kMissions[i].index <= 101) mainCount++;
		int want = mainCount * pct / 100, marked = 0, failed = 0, seen = 0;
		for (int i = 0; i < kMissionCount && seen < want; i++) {
			if (kMissions[i].index > 101) continue;
			seen++;
			if (s_missionResult[i] > 0) continue;
			if (StatSetIntK(kMissionDoneBase, 0, kMissions[i].hash, 1)) marked++; else failed++;
		}
		bool p = StatSetFloatK(kTotalProgress, kItemStory, kScopeStory000, (float)pct);
		Log("[prog] set story to %d%%: %d of %d main missions in range, %d newly marked, %d refused, story %% write %d",
			pct, want, mainCount, marked, failed, (int)p);
		Result("story set to %d%%: %d missions marked (re-read to check)", pct, marked);
	}

	void ReadStoryProgress()
	{
		int done = 0, missing = 0, ch = 1;
		s_progLast[0] = 0;
		for (int i = 0; i < kMissionCount; i++) {

			void* o = StatObj(kMissionDoneBase, 0, kMissions[i].hash);
			if (!o) o = StatObj(kMissionDoneBase, 0, kMissions[i].hashCs);
			int r = o ? (int)StatValue(o) : -1;
			const char* how = o ? "direct" : "";
			for (int v = 0; r < 0 && v < 2; v++) {
				StatKey k{kMissionDoneBase, 0, v ? kMissions[i].hashCs : kMissions[i].hash, 0xFFFFFFFFu}; int val = 0;
				NativeInvoker::Call c(0x37FD10C1898043D5ull);
				c.Arg((uint64_t)(uintptr_t)&k).Arg((uint64_t)(uintptr_t)&val);
				if (c.Run() && (c.Get<uint64_t>() & 0xFF)) { r = val; how = v ? "native cs" : "native lc"; }
			}
			if (i < 3) Log("[prog] mission %s: %s -> %d", kMissions[i].id, how[0] ? how : "not found", r);
			s_missionResult[i] = r;
			if (r < 0) missing++;
			if (r > 0) {
				done++;
				if (kMissions[i].index <= 101) {
					if (kMissions[i].chapter > ch) ch = kMissions[i].chapter;
					snprintf(s_progLast, sizeof(s_progLast), "%s", kMissions[i].name);
				}
				Log("[prog] %3u ch%u %-12s %-28s result %d", kMissions[i].index, kMissions[i].chapter, kMissions[i].id, kMissions[i].name, r);
			}
		}
		static const uint32_t kChDone[] = { 0xB09393B7, 0xB3156907, 0xCC9B51B9, 0x009DFBED, 0xEB86F9E1 };
		int cht = 1;
		for (int i = 0; i < 5; i++) if (TagActive(kChDone[i])) cht = i + 2;
		s_progPercent = StoryPercent();
		s_progChTags = cht; s_progChMissions = ch; s_progMissing = missing;
		s_progDone.store(done);
		if (missing == kMissionCount) { LogStatsWithBase(kMissionDoneBase); LogStatsWithBase(0); }
		Log("[prog] story %.1f%%, %d/%d missions done (%d stats not registered), chapter: tags %d, missions %d, last done '%s'",
			(double)s_progPercent, done, kMissionCount, missing, cht, ch, s_progLast);
		Result("progress read: %d missions done", done);
	}

	const uint64_t kScrThreads = 0xE546320;
	const uint64_t kScrThreadCount = 0xE546328;
	const uint64_t kGcNurseryBase = 0xE7C5210;
	const uint64_t kGcOldBase = 0xE7C5280;
	const uint64_t kFrameCounter = 0xE799610;
	const uint32_t kThrBytes = 0x590, kThrProgram = 0x270, kThrStatics = 0x2C0, kThrStaticsLive = 0x2D8,
	               kThrState = 0x34C, kThrId = 0x350;
	const uint32_t kProgStaticsSize = 0x118, kProgBytes = 0x160;
	const uint32_t kMaxPerThread = 1u << 20, kMaxTotal = 4u << 20;

	struct ScrStatics { uint8_t* thr; uint8_t* prog; uint8_t* data; uint32_t size, id, slot; uint8_t state, live; };

	uint8_t** ScrPool(uint16_t& n)
	{
		n = *(volatile uint16_t*)At(kScrThreadCount);
		uint8_t** pool = *(uint8_t** volatile*)At(kScrThreads);
		if (!pool || !n || n > 1024 || !Readable(pool, 8ull * n)) { n = 0; return nullptr; }
		return pool;
	}

	bool ScrThread(uint8_t** pool, uint32_t slot, ScrStatics& o)
	{
		o = {};
		uint8_t* t = pool[slot];
		if (!t || !ReadableAny(t, kThrBytes)) return false;
		o.thr = t; o.slot = slot;
		o.id = *(uint32_t*)(t + kThrId);
		o.state = *(uint8_t*)(t + kThrState);
		o.live = *(uint8_t*)(t + kThrStaticsLive);
		o.prog = *(uint8_t**)(t + kThrProgram);
		uint8_t* d = *(uint8_t**)(t + kThrStatics);
		if (!o.id) return false;
		if (!o.prog || !ReadableAny(o.prog, kProgBytes)) { o.prog = nullptr; return true; }
		uint32_t sz = *(uint32_t*)(o.prog + kProgStaticsSize);
		if (d && sz && sz <= 64u << 20 && ReadableAny(d, sz)) { o.data = d; o.size = sz; }
		return true;
	}

	bool IsGcRef(uint64_t v)
	{
		uint64_t p = v & ~7ull, nur = *(uint64_t*)At(kGcNurseryBase), old = *(uint64_t*)At(kGcOldBase);
		return (nur && p - nur < 0x200000ull) || (old && p - old < 0x1000000ull);
	}

	struct GvmHeader { char magic[4]; uint32_t version, poolCount, frame; uint64_t oldBase, nurseryBase, imageBase; uint32_t rsv[2]; };
	struct GvmRecord { char magic[4]; uint32_t slot, id; uint8_t state, live; uint16_t flags; uint32_t size, written;
	                   uint64_t thr, prog, statics; };
	static_assert(sizeof(GvmHeader) == 48 && sizeof(GvmRecord) == 48, "dump layout");

	void DumpGlobals(const char* path)
	{
		int fd = sceKernelOpen(path, SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0666);
		if (fd < 0) { Result("globals: cannot write %s", path); return; }
		static uint8_t zero[kProgBytes];
		uint32_t threads = 0, total = 0;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		uint16_t n = 0;
		uint8_t** pool = ScrPool(n);
		GvmHeader h = {};
		memcpy(h.magic, "GVM1", 4);
		h.version = 1; h.poolCount = n; h.frame = *(volatile uint32_t*)At(kFrameCounter);
		h.oldBase = *(uint64_t*)At(kGcOldBase); h.nurseryBase = *(uint64_t*)At(kGcNurseryBase); h.imageBase = s_base;
		sceKernelWrite(fd, &h, sizeof(h));
		for (uint32_t s = 0; pool && s < n; s++) {
			ScrStatics st;
			if (!ScrThread(pool, s, st)) continue;
			GvmRecord r = {};
			memcpy(r.magic, "THRD", 4);
			r.slot = s; r.id = st.id; r.state = st.state; r.live = st.live; r.size = st.size;
			r.thr = (uint64_t)st.thr; r.prog = (uint64_t)st.prog; r.statics = (uint64_t)st.data;
			uint32_t w = st.data ? st.size : 0;
			if (w > kMaxPerThread) { w = kMaxPerThread; r.flags |= 1; }
			if (total + w > kMaxTotal) { w = total < kMaxTotal ? kMaxTotal - total : 0; r.flags |= 1; }
			if (!st.data) r.flags |= 2;
			r.written = w;
			sceKernelWrite(fd, &r, sizeof(r));
			sceKernelWrite(fd, st.thr, kThrBytes);
			sceKernelWrite(fd, st.prog ? st.prog : zero, kProgBytes);
			if (w) sceKernelWrite(fd, st.data, w);
			total += w; threads++;
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		sceKernelClose(fd);
		Result("globals: %u threads, %u KB -> %s", threads, total >> 10, path);
	}

	int s_globalsDumpNo = 0;
	void DumpGlobalsNext()
	{
		char path[64];
		snprintf(path, sizeof(path), "/data/GTA6Menu/globals_%d.bin", s_globalsDumpNo++);
		DumpGlobals(path);
	}

	void LogScriptThreads()
	{
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		uint16_t n = 0;
		uint8_t** pool = ScrPool(n);
		for (uint32_t s = 0; pool && s < n; s++) {
			ScrStatics st;
			if (ScrThread(pool, s, st))
				Log("scr slot %3u id %08x state %u live %u statics %p size %u prog %p", s, st.id, st.state, st.live,
					st.data, st.size, st.prog);
		}

		Log("scr pool %p count %u", pool, n);
		for (uint32_t s = 0; pool && s < n && s < 2; s++) {
			uint8_t* t = pool[s];
			if (!t || !ReadableAny(t, 0x590)) { Log("scr raw %u: %p not readable", s, t); continue; }
			for (uint32_t o = 0; o < 0x590; o += 32) {
				const uint64_t* q = (const uint64_t*)(t + o);
				Log("scr raw %u +%03x: %016llx %016llx %016llx %016llx", s, o, (unsigned long long)q[0], (unsigned long long)q[1],
					(unsigned long long)q[2], (unsigned long long)q[3]);
			}
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
	}

	struct GlobalRef { uint32_t staticsSize, nth, offset; };

	uint8_t* ResolveGlobal(const GlobalRef& g, uint32_t width, ScrStatics& st)
	{
		uint16_t n = 0;
		uint8_t** pool = ScrPool(n);
		for (uint32_t s = 0, k = 0; pool && s < n; s++) {
			if (!ScrThread(pool, s, st) || !st.data || st.size != g.staticsSize) continue;
			if (k++ != g.nth) continue;
			if ((uint64_t)g.offset + width > st.size) return nullptr;
			return st.data + g.offset;
		}
		return nullptr;
	}

	bool ReadGlobal(const GlobalRef& g, uint64_t& out, uint32_t width = 4)
	{
		if (width != 1 && width != 2 && width != 4 && width != 8) return false;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		ScrStatics st;
		uint8_t* p = ResolveGlobal(g, width, st);
		out = 0;
		if (p) memcpy(&out, p, width);
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		return p != nullptr;
	}

	bool WriteGlobal(const GlobalRef& g, uint64_t value, uint32_t width = 4)
	{
		if ((width != 1 && width != 2 && width != 4 && width != 8) || (g.offset & (width - 1))) return false;
		bool ok = false;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		ScrStatics st;
		uint8_t* p = ResolveGlobal(g, width, st);
		if (p && st.state < 4 && st.live == 1) {
			uint64_t slot = *(uint64_t*)((uint64_t)p & ~7ull);
			if (!IsGcRef(slot) && !(width == 8 && IsGcRef(value))) {
				uint64_t old = 0;
				memcpy(&old, p, width);
				memcpy(p, &value, width);
				Log("globals: write size %u #%u +%x: %llx -> %llx", g.staticsSize, g.nth, g.offset,
					(unsigned long long)old, (unsigned long long)value);
				ok = true;
			}
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		if (!ok) Result("globals: write refused");
		return ok;
	}

	std::atomic<bool> s_reqSnap{false}, s_reqThreads{false};
	int SnapshotsTaken() { return s_globalsDumpNo; }

	bool s_vipOn[kVIPatchCount] = {};
	std::atomic<int> s_reqVip{-1};
	bool s_vipAutoDone = false;
	int HexNib(char c) { return c <= '9' ? c - '0' : (c | 32) - 'a' + 10; }
	void HexBytes(const char* h, uint8_t* out, int n) { for (int i = 0; i < n; i++) out[i] = (uint8_t)(HexNib(h[2 * i]) << 4 | HexNib(h[2 * i + 1])); }
	bool CodeRW(uint64_t a, uint64_t n)
	{
		uint64_t lo = a & ~0x3FFFull, hi = (a + n + 0x3FFF) & ~0x3FFFull;
		return sceKernelMprotect((void*)lo, hi - lo, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_WRITE | SCE_KERNEL_PROT_CPU_EXEC) >= 0;
	}
	void CodeRX(uint64_t a, uint64_t n)
	{
		uint64_t lo = a & ~0x3FFFull, hi = (a + n + 0x3FFF) & ~0x3FFFull;
		sceKernelMprotect((void*)lo, hi - lo, SCE_KERNEL_PROT_CPU_READ | SCE_KERNEL_PROT_CPU_EXEC);
	}
	bool SetVIPatch(int idx, bool on)
	{
		if (idx < 0 || idx >= kVIPatchCount) return false;
		const VIPatch& P = kVIPatches[idx];
		static uint8_t want[2048], cur[2048];

		for (int i = 0; i < P.lines; i++) {
			const VIPatchLine& L = P.l[i];
			if (L.n > sizeof(want)) { Log("VIPatch %s: line too long", P.name); return false; }
			uint64_t a = s_base + L.rva;
			if (!CodeRW(a, L.n)) { Log("VIPatch %s: mprotect failed at %07X", P.name, L.rva); Result("%s: can't unlock code", P.name); return false; }
			HexBytes(on ? L.patched : L.orig, want, L.n);
			memcpy(cur, (void*)a, L.n);
			CodeRX(a, L.n);
			if (!memcmp(cur, want, L.n)) continue;
			HexBytes(on ? L.orig : L.patched, want, L.n);
			if (memcmp(cur, want, L.n)) {
				Log("VIPatch %s: bytes at %07X don't match (other build / patched by something else) - nothing changed", P.name, L.rva);
				Result("%s: bytes don't match, not applied", P.name);
				return false;
			}
		}

		for (int k = 0; k < P.lines; k++) {
			const VIPatchLine& L = P.l[on ? k : P.lines - 1 - k];
			uint64_t a = s_base + L.rva;
			HexBytes(on ? L.patched : L.orig, want, L.n);
			if (!CodeRW(a, L.n)) { Log("VIPatch %s: mprotect failed at %07X while writing", P.name, L.rva); return false; }
			memcpy((void*)a, want, L.n);
			CodeRX(a, L.n);
		}
		s_vipOn[idx] = on;
		Log("VIPatch %s: %s (%d lines)", P.name, on ? "ON" : "off", P.lines);
		Result("%s %s", P.name, on ? "on" : "off");
		return true;
	}

	void SaveBootPatches()
	{
		sceKernelMkdir("/data/GTA6Menu", 0777);
		int fd = sceKernelOpen("/data/GTA6Menu/boot_patches.txt", SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_TRUNC, 0777);
		if (fd < 0) return;
		for (int i = 0; i < kVIPatchCount; i++)
			if (s_vipOn[i] && strstr(kVIPatches[i].name, "(restart)")) { sceKernelWrite(fd, kVIPatches[i].name, strlen(kVIPatches[i].name)); sceKernelWrite(fd, "\n", 1); }
		sceKernelClose(fd);
	}
	void LoadBootPatches()
	{
		int fd = sceKernelOpen("/data/GTA6Menu/boot_patches.txt", SCE_KERNEL_O_RDONLY, 0);
		if (fd < 0) return;
		static char buf[1024];
		int n = (int)sceKernelRead(fd, buf, sizeof(buf) - 1);
		sceKernelClose(fd);
		if (n <= 0) return;
		buf[n] = 0;
		for (char* line = buf; *line;) {
			char* e = line; while (*e && *e != '\n' && *e != '\r') e++;
			char c = *e; *e = 0;
			for (int i = 0; i < kVIPatchCount; i++) if (*line && !strcmp(kVIPatches[i].name, line)) { Log("VIPatch boot: %s", line); SetVIPatch(i, true); }
			if (!c) break;
			line = e + 1;
		}
	}
	void StepVIPatches()
	{
		if (!s_vipAutoDone) {
			s_vipAutoDone = true;
			for (int i = 0; i < kVIPatchCount; i++) if (!strcmp(kVIPatches[i].name, "Close game fix")) SetVIPatch(i, true);
		}
		int r = s_reqVip.exchange(-1);
		if (r >= 0 && (r & 0xFF) < kVIPatchCount && strstr(kVIPatches[r & 0xFF].name, "(restart)")) {

			s_vipOn[r & 0xFF] = (r & 0x100) != 0;
			SaveBootPatches();
			Result("%s: %s at the next game start", kVIPatches[r & 0xFF].name, (r & 0x100) ? "on" : "off");
		} else if (r >= 0) SetVIPatch(r & 0xFF, (r & 0x100) != 0);
	}

	std::atomic<int> s_reqWeather{-1}, s_reqOutfit{-1}, s_reqExtra{-1};
	std::atomic<bool> s_reqExtraOn{false}, s_reqOutfitList{false};
	std::atomic<int64_t> s_reqCash{0}, s_reqSetAmount{0};
	std::atomic<int> s_reqSetCash{-1};
	std::atomic<int64_t> s_reqAddHand{0};
	std::atomic<int> s_reqExplosion{-1};
	std::atomic<bool> s_reqClone{false}, s_reqDump{false}, s_reqVehDump{false};
	std::atomic<int> s_reqExplodeAll{-1}, s_reqDelete{0}, s_reqEngine{-1};
	std::atomic<bool> s_reqCopyLook{false}, s_reqCannon{false}, s_reqObjDump{false};
	std::atomic<int> s_reqStrip{-1}, s_reqReadPieces{-1}, s_reqRemovePiece{-1};
	std::atomic<int> s_reqDoor{-1}, s_reqInvis{-1}, s_reqBreak{-2};
	std::atomic<uint32_t> s_reqPaint{0};
}

volatile uint64_t g_moreSalt = 0;
void Init(uint64_t base)
{
	s_base = base;
	g_moreSalt = 0xCF947EAA2A9F9C5Eull ^ base;

	s_vipAutoDone = true;
	for (int i = 0; i < kVIPatchCount; i++) if (!strcmp(kVIPatches[i].name, "Close game fix")) SetVIPatch(i, true);
	LoadBootPatches();
	for (int i = 0; i < kWeatherNameCount; i++) s_weatherNameHash[i] = Joaat(kWeatherNames[i]);
	BuildLocationIndex();
}

void AnimTick(uint8_t* ped, uint64_t now);

void Tick(uint8_t* ped, uint64_t now)
{
	AnimTick(ped, now);
	if (!s_vehLabelsDone && now - s_lastLabelTryMs > 5000) { s_lastLabelTryMs = now; ResolveVehicleLabels(); }
	LoadWeather();
	if (!s_itemNamesDone && s_vehLabelsDone) ResolveItemNames();
	if (now - s_lastCashMs > 1000) { s_lastCashMs = now; ReadCash(ped); }

	int w = s_reqWeather.exchange(-1);
	if (w >= 0 && w < s_weatherCount.load()) SetWeather(w);
	int64_t cash = s_reqCash.exchange(0);
	if (cash) AddCash(ped, cash);
	if (s_reqOutfitList.exchange(false)) ListOutfits(ped);
	int sc = s_reqSetCash.exchange(-1);
	if (sc >= 0) SetCash(ped, sc & 1, s_reqSetAmount.load(), sc & 2);
	int64_t ah = s_reqAddHand.exchange(0);
	if (ah > 0) AddCashOnHand(ped, ah);
	int o = s_reqOutfit.exchange(-1);
	if (o >= 0) StartOutfit(ped, o);
	StepOutfit(ped, now);
	StepLooks(ped, now);
	int x = s_reqExtra.exchange(-1);
	if (x >= 0) SetExtra(x, s_reqExtraOn.load());
	int ex = s_reqExplosion.exchange(-1);
	if (ex >= 0) Explode(ped, ex);
	if (s_reqClone.exchange(false)) ClonePlayer(ped);
	if (s_vehLabelsDone && s_locNamesDone < kLocationCount) ResolveLocationNames();
	if (s_reqCopyLook.exchange(false)) CopyNearestLook(ped);
	s_undoPlayer = ped;
	{ int r = s_reqL3.exchange(-1); if (r >= 0) L3Request(ped, r); }
	L3LockStep(ped, now);
	int strip = s_reqStrip.exchange(-1);
	if (strip >= 0) StripPed(ped, strip == 1);
	int rp = s_reqReadPieces.exchange(-1);
	if (rp >= 0) ReadWorn(ped, rp == 1);
	int rm = s_reqRemovePiece.exchange(-1);
	if (rm >= 0) RemovePiece(ped, (rm & 0x100) != 0, rm & 0xFF);
	StepVIPatches();
	if (s_reqProgress.exchange(false)) ReadStoryProgress();
	if (s_reqClothCats.exchange(false)) ClothScanCats(ped);
	{ int c = s_reqClothList.exchange(-1); if (c >= 0) ClothList(ped, c); }
	{ int c = s_reqClothSet.exchange(-1); if (c >= 0) ClothSet(ped, c & 0xFFFF, c >> 16); }
	{ int c = s_reqClothRemove.exchange(-1); if (c >= 0 && s_clothCat) RemoveCategory(ped, s_clothCat); }
	{ int sp = s_reqStoryPct.exchange(-1); if (sp >= 0) { ReadStoryProgress(); SetStoryTo(sp); } }
	int brk = s_reqBreak.exchange(-2);
	if (brk >= -1) BreakPart(brk);
	int door = s_reqDoor.exchange(-1);
	if (door >= 0) Door(door & 0xFF, door >> 8);
	uint32_t paint = s_reqPaint.exchange(0);
	if (paint) Paint((paint >> 16) & 0xFF, (paint >> 8) & 0xFF, paint & 0xFF);
	int inv = s_reqInvis.exchange(-1);
	if (inv >= 0) Invisible(ped, inv & 1, inv & 2);
	if (s_reqCannon.exchange(false)) PedCannon(ped);
	StepObjectDump();
	StepFun(ped, now);
	StepCannon();
	int del = s_reqDelete.exchange(0);
	if (del) Result("%d deleted", DeleteNearby(ped, del & 1, del & 2));
	int eng = s_reqEngine.exchange(-1);
	if (eng >= 0) SetEngine(eng == 1);
	int ea = s_reqExplodeAll.exchange(-1);
	if (ea >= 0) Result("%d %s blown up", ExplodeAll(ped, ea == 1), ea == 1 ? "vehicles" : "peds");
}

void RequestWeather(int index) { s_reqWeather.store(index); }
void RequestAddCash(int64_t amount) { s_reqCash.store(amount); }
void RequestOutfitList() { s_reqOutfitList.store(true); }
void RequestLab3Outfit(int op, int arg) { s_reqL3.store((op & 0xFF) | (arg << 8)); }
const char* Lab3OutfitLine() { return s_l3Line; }
bool Lab3LockOn() { return s_lockOn; }
void RequestOutfit(int index) { s_reqOutfit.store(index); }
void RequestExplosion(int type) { s_reqExplosion.store(type); }
void RequestClone() { s_reqClone.store(true); }
void RequestCopyNearestLook() { s_reqCopyLook.store(true); }
void RequestStripOutfit() { s_reqStrip.store(0); }
void RequestStrip(bool nearest) { s_reqStrip.store(nearest ? 1 : 0); }
void RequestReadPieces(bool nearest) { s_reqReadPieces.store(nearest ? 1 : 0); }
void RequestRemovePiece(bool nearest, int index) { if (index >= 0 && index < 48) s_reqRemovePiece.store((nearest ? 0x100 : 0) | index); }
void RequestDeleteNearby(bool vehicles, bool peds) { s_reqDelete.store((vehicles ? 1 : 0) | (peds ? 2 : 0)); }
void RequestEngine(bool on) { s_reqEngine.store(on ? 1 : 0); }
void RequestStoryProgress() { s_reqProgress.store(true); }
int GamePatchCount() { return kVIPatchCount; }
const char* GamePatchName(int i) { return i >= 0 && i < kVIPatchCount ? kVIPatches[i].name : ""; }
const char* GamePatchInfo(int i) { return i >= 0 && i < kVIPatchCount ? kVIPatches[i].info : ""; }
bool GamePatchOn(int i) { return i >= 0 && i < kVIPatchCount && s_vipOn[i]; }
void RequestGamePatch(int i, bool on) { s_reqVip.store((i & 0xFF) | (on ? 0x100 : 0)); }
void RequestNativeMapScan() {}
void RequestStorySnapshot() { s_reqSnap.store(true); }
void RequestScriptThreadList() { s_reqThreads.store(true); }
int StorySnapshotCount() { return SnapshotsTaken(); }
void RequestClothingCategories() { s_reqClothCats.store(true); }
int ClothingCategoryCount() { return s_clothCatCount.load(); }
const char* ClothingCategoryName(int i) { return i >= 0 && i < s_clothCatCount.load() ? s_clothCats[i].name : ""; }
void RequestClothingList(int cat) { s_clothPieceCount.store(-1); s_reqClothList.store(cat); }
int ClothingPieceCount() { return s_clothPieceCount.load(); }
const char* ClothingPieceLabel(int i) { return i >= 0 && i < s_clothPieceCount.load() ? s_clothPieceName[i] : ""; }
int ClothingPieceVariants(int i) { return i >= 0 && i < s_clothPieceCount.load() ? s_clothPieces[i].variants : 0; }
int ClothingLastPiece() { return s_clothLastPiece; }
void RequestClothingSet(int piece, int variant) { s_reqClothSet.store((piece & 0xFFFF) | (variant << 16)); }
void RequestClothingRemove() { s_reqClothRemove.store(1); }

bool LooksReady()
{
	if (s_looksLoaded.load()) return s_looks != nullptr;
	if (!s_looks) s_looks = (LookSlot*)calloc(kLookCount, sizeof(LookSlot));
	if (s_looks) LooksLoad();
	s_looksLoaded.store(true);
	return s_looks != nullptr;
}
int LookSlotCount() { return kLookCount - 1; }
int LookQuickSlot() { return kLookCount - 1; }
bool LookUsed(int slot) { return s_looks && slot >= 0 && slot < kLookCount && s_looks[slot].used; }
const char* LookName(int slot) { return LookUsed(slot) ? s_looks[slot].name : ""; }
int LookPieceCount(int slot) { return LookUsed(slot) ? s_looks[slot].n : 0; }
uint64_t LookModel(int slot) { return LookUsed(slot) ? s_looks[slot].model : 0; }
static void LookReq(int op, int slot, const char* name)
{
	if (!s_looks || slot < 0 || slot >= kLookCount || s_reqLook.load() >= 0) return;
	if (name) snprintf(s_lookName, sizeof(s_lookName), "%s", name);
	s_reqLook.store((op << 8) | slot);
}
void RequestLookSave(int slot, const char* name) { LookReq(LK_Save, slot, name ? name : ""); }
void RequestLookLoad(int slot)
{
	if (!LookUsed(slot) || s_reqLook.load() >= 0 || s_lookPhase != LP::Idle) return;
	uint64_t want = s_looks[slot].model, cur = s_curModel.load();
	if (want && cur && want != cur) {
		if (Gta6::ModelSwapBusy()) { snprintf(s_lookStatus, sizeof(s_lookStatus), "busy: a model change is running"); return; }
		Gta6::ModelSwapRunHash(Gta6::ModelSwapSpawnMethod(), want);
		LookReq(LK_LoadSwapped, slot, nullptr);
	} else LookReq(LK_Load, slot, nullptr);
}
void RequestLookRename(int slot, const char* name) { LookReq(LK_Rename, slot, name ? name : ""); }
void RequestLookDelete(int slot) { LookReq(LK_Delete, slot, nullptr); }
const char* LookStatusLine() { return s_lookStatus; }
bool LookBusy() { return s_lookPhase != LP::Idle || s_reqLook.load() >= 0; }
void RequestSetStoryPercent(int pct) { if (pct >= 0 && pct <= 100) s_reqStoryPct.store(pct); }
int StoryMissionsDone() { return s_progDone.load(); }
float StoryProgressPercent() { return s_progPercent; }
int StoryChapterEstimate() { return s_progChMissions > s_progChTags ? s_progChMissions : s_progChTags; }
const char* StoryLastDone() { return s_progLast; }
int StoryMissionCount() { return kMissionCount; }
const char* StoryMissionName(int i) { return i >= 0 && i < kMissionCount ? kMissions[i].name : ""; }
int StoryMissionChapter(int i) { return i >= 0 && i < kMissionCount ? kMissions[i].chapter : 0; }
int StoryMissionResult(int i) { return i >= 0 && i < kMissionCount && s_progDone.load() >= 0 ? s_missionResult[i] : -2; }
void RequestBreakPart(int part) { s_reqBreak.store(part); }
void RequestDoor(int part, bool open) { s_reqDoor.store((part & 0xFF) | (open ? 0x100 : 0)); }
void RequestPaint(uint8_t r, uint8_t g, uint8_t b) { s_reqPaint.store(0x1000000u | (r << 16) | (g << 8) | b); }
void RequestInvisible(bool vehicle, bool hide) { s_reqInvis.store((vehicle ? 1 : 0) | (hide ? 2 : 0)); }
void SetMeteorShower(bool on) { s_meteors = on; }
void SetBlackHole(bool on) { s_blackHole = on; }
void RequestPedCannon() { s_reqCannon.store(true); }
void RequestObjectDump() { s_reqObjDump.store(true); }

int LocationCategoryCount() { return s_catTotal; }
const char* LocationCategory(int c) { return c >= 0 && c < s_catTotal ? s_catName[c] : ""; }
int LocationCountIn(int c) { return c >= 0 && c < s_catTotal ? s_catCount[c] : 0; }
const char* LocationName(int c, int i)
{
	if (c < 0 || c >= s_catTotal || i < 0 || i >= s_catCount[c]) return "";
	int idx = s_catItems[s_catFirst[c] + i];
	return idx < s_locNamesDone ? s_locName[idx] : kLocations[idx].name;
}
void LocationPos(int c, int i, float* x, float* y, float* z)
{
	*x = *y = *z = 0;
	if (c < 0 || c >= s_catTotal || i < 0 || i >= s_catCount[c]) return;
	const NamedLocation& l = kLocations[s_catItems[s_catFirst[c] + i]];
	*x = l.x; *y = l.y; *z = l.z;
}

void RequestExplodeAll(bool vehicles) { s_reqExplodeAll.store(vehicles ? 1 : 0); }
void RequestDump() { s_reqDump.store(true); }
void RequestVehicleDump() { s_reqVehDump.store(true); }
void RequestExtra(int index, bool on) { s_reqExtraOn.store(on); s_reqExtra.store(index); }

bool VehicleMissing(int i) { return i >= 0 && i < kVehicleModelCount && s_vehMissing[i]; }
const char* VehicleLabel(int i) { return i >= 0 && i < kVehicleModelCount ? s_vehLabel[i] : ""; }
int WeatherCount() { return s_weatherCount.load(); }
uint32_t WeatherHash(int i) { return i >= 0 && i < s_weatherCount.load() ? s_weather[i] : 0; }
const char* WeatherName(uint32_t h)
{
	for (int i = 0; i < kWeatherNameCount; i++) if (s_weatherNameHash[i] == h) return kWeatherNames[i];
	return nullptr;
}
int64_t Cash() { return s_cash.load(); }
int64_t StashCash() { return s_stash.load(); }
int64_t OnHandCash() { return s_cash.load(); }
void RequestAddCashOnHand(int64_t amount) { if (amount > 0) s_reqAddHand.store(amount); }
void RequestSetCash(bool stash, int64_t amount, bool add) { s_reqSetAmount.store(amount); s_reqSetCash.store((stash ? 1 : 0) | (add ? 2 : 0)); }
int OutfitCount() { return s_outfitCount.load(); }
uint32_t OutfitHash(int i) { return i >= 0 && i < s_outfitCount.load() ? s_outfits[i].outfit : 0; }
uint32_t OutfitVariant(int i) { return i >= 0 && i < s_outfitCount.load() ? s_outfits[i].variant : 0; }
const char* OutfitName(int i) { return i >= 0 && i < s_outfitCount.load() ? s_outfitName[i] : ""; }
bool OutfitBusy() { return s_outfitPending; }
int PieceCount(bool nearest) { return s_wornCount[nearest ? 1 : 0].load(); }
const char* PieceName(bool nearest, int i) { return i >= 0 && i < PieceCount(nearest) ? s_wornName[nearest ? 1 : 0][i] : ""; }
const char* LastResult() { return s_result; }
const char* ItemLabel(uint32_t h)
{
	for (int i = 0; i < s_itemNames; i++) if (s_itemHash[i] == h && s_itemName[i][0]) return s_itemName[i];
	static char hex[4][12];
	static int next = 0;
	char* out = hex[next++ & 3];
	snprintf(out, 12, "0x%08X", h);
	return out;
}

bool ItemHasLabel(uint32_t h)
{
	for (int i = 0; i < s_itemNames; i++) if (s_itemHash[i] == h) return s_itemName[i][0] != 0;
	return false;
}

uint32_t CharacterKey()
{
	uint8_t* chr = *(uint8_t* volatile*)At(kCharacter);
	return chr && Readable(chr, 0x44) ? *(uint32_t*)(chr + 0x40) : 0;
}

uint8_t* NearestPedObject(uint8_t* ped) { return ped ? NearestPed(ped) : nullptr; }

uint8_t* NearestVehicleObject(uint8_t* ped, uint8_t* const* skip, int nSkip)
{
	if (!ped) return nullptr;
	uint8_t* best = nullptr; float bestD = 100.0f * 100.0f;
	for (uint32_t i = 0, cap = PoolCapacity(2); i < cap; i++) {
		uint8_t* e = PoolObject(2, i);
		if (!e || !Readable(e, 0xA0)) continue;
		bool sk = false;
		for (int k = 0; k < nSkip; k++) if (skip[k] == e) sk = true;
		if (sk) continue;
		float d = Dist2(e, ped);
		if (d < bestD) { bestD = d; best = e; }
	}
	return best;
}

bool VehicleWithin(uint8_t* ent, float r)
{
	for (uint32_t i = 0, cap = PoolCapacity(2); i < cap; i++) {
		uint8_t* v = PoolObject(2, i);
		if (v && Readable(v, 0xA0) && Dist2(v, ent) < r * r) return true;
	}
	return false;
}

uint8_t* NearestPedWhere(uint8_t* ped, bool (*ok)(uint8_t*))
{
	if (!ped) return nullptr;
	uint8_t* best = nullptr; float bestD = 50.0f * 50.0f;
	for (uint32_t i = 0, cap = PoolCapacity(3); i < cap; i++) {
		uint8_t* e = PoolObject(3, i);
		if (!e || e == ped || !Readable(e, 0xA0)) continue;
		float d = Dist2(e, ped);
		if (d < bestD && ok(e)) { bestD = d; best = e; }
	}
	return best;
}

uint8_t* FindPedWithArchetype(const uint8_t* arch, uint8_t* me)
{
	if (!arch || !me) return nullptr;
	uint8_t* best = nullptr; float bestD = 1e30f;
	for (uint32_t i = 0, cap = PoolCapacity(3); i < cap; i++) {
		uint8_t* e = PoolObject(3, i);
		if (!e || e == me || !Readable(e, 0xA0) || *(uint8_t**)(e + 0x20) != arch) continue;
		float d = Dist2(e, me);
		if (d < bestD) { bestD = d; best = e; }
	}
	return best;
}

uint32_t ClonePedHandle(uint8_t* src) { return src ? (uint32_t)CloneHandle(src) : 0xFFFFFFFFu; }

uint8_t* PedFromHandle(uint32_t h)
{
	if (((h >> 17) & 0x1F) != 3) return nullptr;
	uint8_t* e = PoolObject(3, h & 0x1FFFF);
	return e && Readable(e, 0xA0) && *(uint32_t*)(e + 0x9C) == h ? e : nullptr;
}

bool DeleteEntity(uint8_t* ent) { return ent && Readable(ent, 0xA0) ? QueueDelete(ent) : false; }

bool LabelFor(uint32_t hash, char* out, int cap) { return out && cap > 0 && LabelText(hash, out, (size_t)cap); }

}

namespace Gta6More {
void SetOutfitForce(bool on) { s_outfitForce = on; }
}

namespace Gta6More {
namespace {
	const uint64_t kNatDictExist  = 0xF280EAF2AC80BB34ull;
	const uint64_t kNatDictReq    = 0xCDE06B4B579D5D52ull;
	const uint64_t kNatDictLoaded = 0xFF64BF35D8009017ull;
	const uint64_t kNatDictRemove = 0xAC5CC2B9B89CEBAFull;
	const uint64_t kNatPlayAnim   = 0xB818030E885E113Aull;
	const uint64_t kNatStopAnim   = 0x2BF15FF56800C95Eull;
	const uint64_t kNatIsPlaying  = 0x593B6EB7211B62A3ull;
	const uint64_t kNatAnimTime   = 0x61D7758C9D8ADFC7ull;
	const uint64_t kNatResetTasks = 0x8A0947B3918CD635ull;
	const uint64_t kRefOfEntity = 0x8962F0;
	const uint64_t kStreamTimeoutMs = 8000;

	struct AnimNames { char dict[160]; char clip[96]; };
	AnimNames s_animSlots[4];
	std::atomic<uint32_t> s_animNext{0};
	std::atomic<bool> s_animBusy{false};
	std::atomic<uint64_t> s_animBusySinceMs{0};
	std::atomic<bool> s_animLoop{true}, s_animUpper{false};
	char s_animStatus[160] = "idle";

	struct AnimPending {
		bool active;
		uint32_t target;
		bool me;
		uint32_t dict, clip;
		char dictName[160], clipName[96];
		bool loop, upper, retried, noInterrupt;
		uint64_t probeUntilMs, nextProbeMs;
		uint64_t startMs, lastPollLogMs;
		uint64_t verifyAtMs;
	};
	AnimPending s_ap = {};
	alignas(16) uint8_t s_animParams[0x200];

	void AnimStatusF(const char* fmt, ...)
	{
		va_list ap; va_start(ap, fmt);
		vsnprintf(s_animStatus, sizeof(s_animStatus), fmt, ap);
		va_end(ap);
		Log("Anim: %s", s_animStatus);
	}

	void Trim(char* s)
	{
		char* p = s; while (*p == ' ') p++;
		if (p != s) memmove(s, p, strlen(p) + 1);
		size_t n = strlen(s); while (n && s[n - 1] == ' ') s[--n] = 0;
	}

	uint32_t JoaatExact(const char* s)
	{
		uint32_t h = 0;
		for (; *s; s++) { h += (uint8_t)*s; h += h << 10; h ^= h >> 6; }
		h += h << 3; h ^= h >> 11; h += h << 15;
		return h;
	}

	NativeInvoker::Ref AnimRefOf(uint8_t* ent)
	{
		NativeInvoker::Ref r = { 0, 0 };
		if (!ent || !Readable(ent, 0xA0)) return r;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		Fn<void (*)(uint8_t*, NativeInvoker::Ref*, int)>(kRefOfEntity)(ent, &r, 2);
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		return r;
	}

	uint8_t* AnimTarget(uint8_t* me, uint32_t handle)
	{
		if (me && Readable(me, 0xA0) && *(uint32_t*)(me + 0x9C) == handle) return me;
		return PedFromHandle(handle);
	}

	bool DictExists(uint32_t h)
	{
		Log("Anim: DOES_ANIM_DICT_EXIST %016llx(%08X)", (unsigned long long)kNatDictExist, h);
		NativeInvoker::Call c(kNatDictExist); c.Arg((uint64_t)h);
		bool ok = c.Run() && (c.Get<uint64_t>() & 1);
		Log("Anim: DOES_ANIM_DICT_EXIST -> %d", (int)ok);
		return ok;
	}

	void* AnimClipOf(uint32_t, uint32_t); void AnimDumpDict(uint32_t, uint32_t); void AnimProbe(uint8_t*, uint32_t, uint32_t, const char*);
	bool AnimGiveDirect(uint8_t* ped, uint8_t* q);
	void PlayNow(uint8_t* me)
	{
		uint8_t* ent = AnimTarget(me, s_ap.target);
		if (!ent) { AnimStatusF("play: target ped %08x is gone", s_ap.target); return; }
		NativeInvoker::Ref r = AnimRefOf(ent);
		if (!r.Valid()) { AnimStatusF("play: no script ref for ped %08x", s_ap.target); return; }

		if (!AnimClipOf(s_ap.dict, s_ap.clip)) {
			AnimDumpDict(s_ap.dict, s_ap.clip);
			AnimStatusF("clip %s not in this dictionary on PS5 (log has the real ones)", s_ap.clipName);
			return;
		}

		memset(s_animParams, 0, sizeof(s_animParams));
		uint8_t* q = s_animParams + 8;
		float one = 1.0f, blend = 8.0f;
		*(uint32_t*)(q + 0x00) = s_ap.dict;
		*(uint32_t*)(q + 0x04) = s_ap.clip;
		*(float*)(q + 0x08) = 0.0f;
		memcpy(q + 0x0C, &one, 4);
		memcpy(q + 0x10, &one, 4);
		memcpy(q + 0x18, &blend, 4);
		memcpy(q + 0x1C, &blend, 4);
		memcpy(q + 0x48, &blend, 4);
		*(uint64_t*)(q + 0x30) = s_ap.loop ? 1 : 0;
		*(uint64_t*)(q + 0x38) = (s_ap.upper ? 1 : 0) | (s_ap.noInterrupt ? 8 : 0);
		q[0x80] = 0;

		Log("Anim: TASK_PLAY_ANIM %016llx(ped %p ref %016llx/%016llx, params %p: dict %08X '%s' clip %08X '%s' loop %d upper %d)",
			(unsigned long long)kNatPlayAnim, ent, (unsigned long long)r.lo, (unsigned long long)r.hi, s_animParams,
			s_ap.dict, s_ap.dictName, s_ap.clip, s_ap.clipName, (int)s_ap.loop, (int)s_ap.upper);

		bool ran = AnimGiveDirect(ent, s_animParams + 8);
		Log("Anim: direct give -> %d", (int)ran);
		if (!ran) { NativeInvoker::Call c(kNatPlayAnim); c.Arg(r).Arg((uint64_t)s_animParams); ran = c.Run(); }
		{ uint64_t nw = sceKernelGetProcessTime() / 1000; s_ap.probeUntilMs = nw + 1500; s_ap.nextProbeMs = nw; }
		AnimStatusF("play %s/%s on %s: sent (%d)%s", s_ap.dictName, s_ap.clipName, s_ap.me ? "me" : "ped", (int)ran, s_ap.noInterrupt ? " no-interrupt" : "");
	}

	void Verify(uint8_t* me)
	{
		uint8_t* ent = AnimTarget(me, s_ap.target);
		NativeInvoker::Ref r = AnimRefOf(ent);
		if (!r.Valid()) { AnimStatusF("check: target gone"); return; }
		Log("Anim: IS_ENTITY_PLAYING_ANIM %016llx(ref, %08X, %08X, 3)", (unsigned long long)kNatIsPlaying, s_ap.dict, s_ap.clip);
		NativeInvoker::Call c(kNatIsPlaying); c.Arg(r).Arg((uint64_t)s_ap.dict).Arg((uint64_t)s_ap.clip).Arg(3);
		c.Run();
		int playing = (int)(c.Get<uint64_t>() & 1);
		Log("Anim: GET_ENTITY_ANIM_CURRENT_TIME %016llx(ref, %08X, %08X)", (unsigned long long)kNatAnimTime, s_ap.dict, s_ap.clip);
		NativeInvoker::Call t(kNatAnimTime); t.Arg(r).Arg((uint64_t)s_ap.dict).Arg((uint64_t)s_ap.clip);
		t.Run();
		AnimStatusF("playing=%d time=%.2f %s%s", playing, (double)t.Get<float>(), s_ap.clipName, s_ap.upper ? " (upper body)" : "");

		if (!playing && !s_ap.retried) {
			s_ap.retried = true; s_ap.noInterrupt = true;
			Log("Anim: not playing - retrying with no-interrupt (priority 456)");
			PlayNow(me);
			s_ap.verifyAtMs = sceKernelGetProcessTime() / 1000 + 800;
		}
	}

	void AnimStep(uint8_t* me, uint64_t now)
	{
		if (s_ap.probeUntilMs && now >= s_ap.nextProbeMs) {
			s_ap.nextProbeMs = now + 150;
			if (now >= s_ap.probeUntilMs) s_ap.probeUntilMs = 0;
			AnimProbe(AnimTarget(me, s_ap.target), s_ap.dict, s_ap.clip, s_ap.noInterrupt ? "noint" : "full");
		}
		if (s_ap.verifyAtMs && now >= s_ap.verifyAtMs) { s_ap.verifyAtMs = 0; Verify(me); }
		if (!s_ap.active) return;

		if (now - s_ap.startMs > 4000) {
			Log("Anim: %s not reported loaded after 4 s - playing anyway", s_ap.dictName);
			s_ap.active = false;
			PlayNow(me);
			s_ap.verifyAtMs = now + 1000;
			s_animBusy.store(false);
			return;
		}
		bool logIt = now - s_ap.lastPollLogMs >= 1000;
		if (logIt) { s_ap.lastPollLogMs = now; Log("Anim: HAS_ANIM_DICT_LOADED %016llx(%08X)", (unsigned long long)kNatDictLoaded, s_ap.dict); }
		NativeInvoker::Call c(kNatDictLoaded); c.Arg((uint64_t)s_ap.dict);
		if (!c.Run()) { s_ap.active = false; s_animBusy.store(false); AnimStatusF("HAS_ANIM_DICT_LOADED missing"); return; }
		if (!(c.Get<uint64_t>() & 1)) return;
		Log("Anim: %s loaded after %llu ms", s_ap.dictName, (unsigned long long)(now - s_ap.startMs));
		s_ap.active = false;
		PlayNow(me);
		s_ap.verifyAtMs = now + 600;
		s_animBusy.store(false);
	}
}

void AnimTick(uint8_t* ped, uint64_t now) { AnimStep(ped, now); }

void SetAnimLoop(bool on) { s_animLoop.store(on); }
void SetAnimUpperBody(bool on) { s_animUpper.store(on); }
const char* AnimStatus() { return s_animStatus; }

void AnimRequest(AnimAct act, const char* dict, const char* clip)
{
	if ((int)act < 0 || act >= AnimAct::Count) return;
	if (!Gta6::Ready()) { snprintf(s_animStatus, sizeof(s_animStatus), "locked"); return; }
	uint64_t nowMs = sceKernelGetProcessTime() / 1000;
	if (s_animBusy.load() && nowMs - s_animBusySinceMs.load() > kStreamTimeoutMs + 7000) {
		s_animBusy.store(false);
		Log("Anim: busy flag stuck, cleared");
	}
	if (s_animBusy.exchange(true)) { snprintf(s_animStatus, sizeof(s_animStatus), "busy: wait for the last request"); return; }
	s_animBusySinceMs.store(nowMs);
	uint32_t slot = s_animNext.fetch_add(1) & 3;
	snprintf(s_animSlots[slot].dict, sizeof(s_animSlots[slot].dict), "%s", dict ? dict : "");
	snprintf(s_animSlots[slot].clip, sizeof(s_animSlots[slot].clip), "%s", clip ? clip : "");
	Log("Anim: queued act %d dict '%s' clip '%s'", (int)act, s_animSlots[slot].dict, s_animSlots[slot].clip);
	snprintf(s_animStatus, sizeof(s_animStatus), "queued...");
	Gta6::Queue(Gta6::Op::Anim, (int64_t)act | ((int64_t)slot << 8));
}

namespace {
	uint64_t s_animReqObjs[16][8];
	uint32_t s_animReqNext = 0;

	int AnimDictSlot(uint32_t h)
	{
		uint8_t* al = (uint8_t*)At(0xE63DEF0);
		uint32_t an = *(uint32_t*)(al + 16);
		uint32_t* at = *(uint32_t**)(al + 24);
		if (an && at && Readable(at, 8ull * an)) {
			uint32_t i = h & (an - 1);
			for (uint32_t k = 0; k < an && at[2 * i]; k++) {
				if (at[2 * i] == h) { h = at[2 * i + 1]; break; }
				i = (i + 1) & (an - 1);
			}
		}
		uint32_t* bk = *(uint32_t**)At(0xE6B7A10);
		uint32_t nb = *(uint32_t*)((uint8_t*)At(0xE6B7A10) + 8);
		uint32_t* ent = *(uint32_t**)At(0xE6B7A00);
		if (!bk || !nb || !ent || !Readable(bk, 4ull * nb)) return -1;
		uint32_t v = bk[h % nb];
		for (int guard = 0; v != 0xFFFFFFFFu && guard < 100000; guard++) {
			uint32_t* e = ent + 3 * v;
			if (!Readable(e, 12)) return -1;
			if (e[0] == h) { int sl = (int)e[1]; if (sl == -1) return -1; sl &= 0x3FFFFF; return sl == 0x3FFFFF ? -1 : sl; }
			v = e[2];
		}
		return -1;
	}

	const uint64_t kClipLookup = 0x1F1F8B0;
	const uint64_t kAnimComp = 0x11360;
	const uint64_t kTaskRecList = 0xB119138;

	void* AnimClipOf(uint32_t dict, uint32_t clip)
	{
		return Fn<void* (*)(uint64_t, uint64_t, int)>(kClipLookup)(dict, clip, 1);
	}

	void AnimDumpDict(uint32_t dict, uint32_t want)
	{
		int slot = AnimDictSlot(dict);
		uint32_t cnt = *(uint32_t*)At(0xE6B79CC);
		uint8_t* bits = *(uint8_t**)At(0xE6B79E0);
		uint8_t* base = *(uint8_t**)At(0xE6B79C0);
		uint32_t stride = *(uint32_t*)At(0xE6B79C8);
		if (slot < 0 || (uint32_t)slot >= cnt || !bits || !base) { Log("Anim: dump %08X: bad slot %d", dict, slot); return; }
		bool valid = (bits[slot >> 3] >> (slot & 7)) & 1;
		uint8_t** pd = (uint8_t**)(base + (uint64_t)stride * (uint32_t)slot);
		uint8_t* d = Readable(pd, 8) ? *pd : nullptr;
		if (!valid || !d || !Readable(d, 112)) { Log("Anim: dump %08X slot %d: valid %d obj %p (not resident)", dict, slot, (int)valid, d); return; }
		uint64_t** bk = *(uint64_t***)(d + 72);
		uint32_t nb = *(uint32_t*)(d + 80);
		Log("Anim: dump %08X slot %d obj %p hash %08X flags %02X buckets %u (key = %s)", dict, slot, d,
			*(uint32_t*)(d + 104), d[108], nb, (d[108] & 2) ? "dict<<32|clip" : "clip only");
		if (!bk || !nb || !Readable(bk, 8ull * nb)) return;
		int n = 0;
		for (uint32_t i = 0; i < nb && n < 64; i++)
			for (uint64_t* e = bk[i]; e && Readable(e, 24) && n < 64; e = (uint64_t*)e[2], n++)
				Log("Anim:   key %016llx clip %p%s", (unsigned long long)e[0], (void*)e[1],
					(uint32_t)e[0] == want ? "  <-- requested clip" : "");
	}

	void AnimProbe(uint8_t* ent, uint32_t dict, uint32_t clip, const char* tag)
	{
		if (!ent || !Readable(ent, 0xA0)) { Log("Anim: probe %s: no ped", tag); return; }
		uint32_t h = *(uint32_t*)(ent + 0x9C);
		void* want = AnimClipOf(dict, clip);

		uint64_t recTask = 0; uint32_t recState = 0xFFFFFFFF, recCmd = 0;
		Fn<void (*)(void*)>(kLock)(At(0xB119110));
		uint64_t** recs = *(uint64_t***)At(kTaskRecList);
		int rn = *(int32_t*)At(0xB119140);
		for (int i = 0; recs && i < rn && i < 512; i++) {
			uint8_t* r = (uint8_t*)recs[i];
			if (!r || !Readable(r, 52)) continue;
			uint32_t cmd = *(uint32_t*)r;
			if ((cmd == 151 || cmd == 152) && *(uint8_t**)(r + 40) == ent) { recCmd = cmd; recTask = *(uint64_t*)(r + 24); recState = *(uint32_t*)(r + 48); break; }
		}
		Fn<void (*)(void*)>(kUnlock)(At(0xB119110));
		uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(kAnimComp)(h);
		uint8_t* hit = nullptr; uint32_t slot3Type = 0xFFFF; int active = -2;
		if (comp && Readable(comp + 1616, 16)) {
			uint8_t* prim = *(uint8_t**)(comp + 1616);
			if (prim && Readable(prim, 72)) {
				active = *(int32_t*)(prim + 16);
				uint8_t* stack[32]; int sp = 0;
				uint8_t* root = *(uint8_t**)(prim + 56);
				if (root && Readable(root, 216)) { slot3Type = *(uint32_t*)(root + 208) & 0x7FF; stack[sp++] = root; }
				while (sp && !hit) {
					uint8_t* t = stack[--sp];
					if ((*(uint32_t*)(t + 208) & 0x7FF) == 1) { hit = t; break; }
					int c = *(int32_t*)(t + 104);
					for (int k = c + 1; k >= 2 && sp < 32; k--) {
						uint8_t* ch = *(uint8_t**)(t + 16 + 8 * k);
						if (ch && Readable(ch, 216)) stack[sp++] = ch;
					}
				}
			}
			uint8_t* sec = *(uint8_t**)(comp + 1624);
			if (!hit && sec && Readable(sec, 48)) {
				uint8_t* t = *(uint8_t**)(sec + 40);
				if (t && Readable(t, 216) && (*(uint32_t*)(t + 208) & 0x7FF) == 1) hit = t;
			}
		}
		if (hit && Readable(hit, 2752))
			Log("Anim: probe %s: rec cmd %u task %llx state %u | active slot %d slot3 type %u | clip task %p cur %p want %p dict/clip %08X/%08X kind %u",
				tag, recCmd, (unsigned long long)recTask, recState, active, slot3Type, hit, *(void**)(hit + 1216), want,
				*(uint32_t*)(hit + 2744), *(uint32_t*)(hit + 2748), hit[280]);
		else
			Log("Anim: probe %s: rec cmd %u task %llx state %u | active slot %d slot3 type %u | no clip task (want %p)",
				tag, recCmd, (unsigned long long)recTask, recState, active, slot3Type, want);
	}

	const uint64_t kAnimTaskPool = 0xD827100;
	const uint64_t kAnimTaskCtor = 0x6FE1E90;

	uint8_t* AnimTaskAlloc()
	{
		uint8_t* pool = *(uint8_t**)At(kAnimTaskPool);
		if (!pool || !Readable(pool, 48)) return nullptr;
		uint32_t* links = *(uint32_t**)(pool + 32);
		uint64_t* head = (uint64_t*)(pool + 24);
		uint64_t h = __atomic_load_n(head, __ATOMIC_ACQUIRE), n;
		uint32_t idx;
		do {
			idx = (uint32_t)h;
			if (idx == 0x1FFFE || !links) return nullptr;
			n = (h & 0xFFFFFFFF00000000ull) | (links[idx] & 0x1FFFF);
		} while (!__atomic_compare_exchange_n(head, &h, n, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE));
		__atomic_add_fetch((int32_t*)(pool + 16), 1, __ATOMIC_ACQ_REL);
		links[idx] |= *(uint32_t*)(pool + 40);
		uint8_t* base = *(uint8_t**)pool;
		return base ? base + (uint64_t)idx * *(uint32_t*)(pool + 8) : nullptr;
	}

	bool AnimGiveDirect(uint8_t* ped, uint8_t* q)
	{
		if (!ped || !Readable(ped, 0xA0) || ped[0x30] != 3) return false;
		uint32_t h = *(uint32_t*)(ped + 0x9C);
		bool ok = false;
		Fn<void (*)(void*)>(kLock)(At(kScriptLock));
		uint8_t* comp = Fn<uint8_t* (*)(uint32_t)>(0x11360)(h);
		uint8_t* tree = comp && Readable(comp + 1600, 32) ? *(uint8_t**)(comp + 1616) : nullptr;
		uint8_t* task = tree ? AnimTaskAlloc() : nullptr;
		if (task) {
			Log("Anim: direct give task %p tree %p", task, tree);
			Fn<void (*)(void*, void*)>(kAnimTaskCtor)(task, q);
			(*(void (**)(void*, void*, int))(*(uint8_t**)tree + 64))(tree, task, 3);
			uint8_t* mgr = comp + 1600;
			(*(void (**)(void*))(*(uint8_t**)mgr + 48))(mgr);
			ok = true;
		}
		Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
		return ok;
	}
}

void AnimRun(uint8_t* me, int64_t arg)
{
	AnimAct act = (AnimAct)(arg & 0xFF);
	uint32_t slot = (uint32_t)(arg >> 8) & 3;
	bool keepBusy = false;
	char dict[160], clip[96];
	snprintf(dict, sizeof(dict), "%s", s_animSlots[slot].dict);
	snprintf(clip, sizeof(clip), "%s", s_animSlots[slot].clip);
	Trim(dict); Trim(clip);
	uint32_t dh = dict[0] ? Joaat(dict) : 0, ch = clip[0] ? Joaat(clip) : 0;
	do {
		if (!me || !Readable(me, 0xA0)) { AnimStatusF("no player ped"); break; }
		if (act != AnimAct::ResetTasksMe && !dh) { AnimStatusF("type a dictionary name first"); break; }
		bool needClip = act == AnimAct::PlayMe || act == AnimAct::PlayNearest || act == AnimAct::StopMe ||
			act == AnimAct::StopNearest || act == AnimAct::IsPlayingMe;
		if (needClip && !ch) { AnimStatusF("type a clip name first"); break; }

		uint8_t* target = me;
		if (act == AnimAct::PlayNearest || act == AnimAct::StopNearest) {
			target = NearestPedObject(me);
			if (!target || !Readable(target, 0xA0)) { AnimStatusF("no ped within 50 m"); break; }
		}
		uint32_t handle = *(uint32_t*)(target + 0x9C);

		switch (act) {
		case AnimAct::CheckDict: {
			bool lo = DictExists(dh);
			uint32_t ex = JoaatExact(dict);
			bool exact = ex != dh ? DictExists(ex) : lo;
			AnimStatusF("'%s' %08X exists=%d (as typed %08X=%d)", dict, dh, (int)lo, ex, (int)exact);
			break;
		}
		case AnimAct::PlayMe:
		case AnimAct::PlayNearest: {
			if (s_ap.active) { AnimStatusF("busy: %s still streaming", s_ap.dictName); break; }
			if (!DictExists(dh)) { AnimStatusF("dict '%s' (%08X) not found", dict, dh); break; }
			s_ap = {};
			s_ap.target = handle; s_ap.me = act == AnimAct::PlayMe;
			s_ap.dict = dh; s_ap.clip = ch;
			snprintf(s_ap.dictName, sizeof(s_ap.dictName), "%s", dict);
			snprintf(s_ap.clipName, sizeof(s_ap.clipName), "%s", clip);
			s_ap.loop = s_animLoop.load(); s_ap.upper = s_animUpper.load();
			uint64_t now = sceKernelGetProcessTime() / 1000;
			s_ap.startMs = now; s_ap.lastPollLogMs = 0;

			Log("Anim: engine request %08X '%s' for ped %08x", dh, dict, handle);
			int slot = AnimDictSlot(dh);
			if (slot < 0) { AnimStatusF("dictionary not in the game"); break; }
			Fn<void (*)(void*)>(kLock)(At(kScriptLock));
			uint8_t tag = *(volatile uint8_t*)At(0xE6B7994) & 0x3F;
			uint64_t* obj = s_animReqObjs[s_animReqNext++ & 15];
			memset(obj, 0, 8 * 8);
			Fn<void (*)(void*, int, void*, uint32_t, int)>(0x28CF750)(obj, 13, At(0xE6B7988), (uint32_t)slot | ((uint32_t)tag << 22), 0);
			Fn<void (*)(void*)>(kUnlock)(At(kScriptLock));
			Log("Anim: engine request slot %d tag %u -> obj +0x10 %08x", slot, tag, (uint32_t)(obj[2] & 0xFFFFFFFF));
			s_ap.active = true;
			keepBusy = true;
			AnimStatusF("loading %s...", dict);
			break;
		}
		case AnimAct::StopMe:
		case AnimAct::StopNearest: {
			NativeInvoker::Ref r = AnimRefOf(target);
			if (!r.Valid()) { AnimStatusF("stop: no ref"); break; }
			Log("Anim: STOP_ANIM_TASK %016llx(ped %p, %08X, %08X, 8.0)", (unsigned long long)kNatStopAnim, target, dh, ch);
			NativeInvoker::Call c(kNatStopAnim); c.Arg(r).Arg((uint64_t)dh).Arg((uint64_t)ch).Arg(8.0f);
			AnimStatusF("stop %s/%s on %s: sent (%d)", dict, clip, act == AnimAct::StopMe ? "me" : "ped", (int)c.Run());
			break;
		}
		case AnimAct::IsPlayingMe: {
			s_ap.target = handle; s_ap.me = true; s_ap.dict = dh; s_ap.clip = ch;
			snprintf(s_ap.dictName, sizeof(s_ap.dictName), "%s", dict);
			snprintf(s_ap.clipName, sizeof(s_ap.clipName), "%s", clip);
			Verify(me);
			break;
		}
		case AnimAct::ResetTasksMe: {
			NativeInvoker::Ref r = AnimRefOf(me);
			if (!r.Valid()) { AnimStatusF("reset: no ref"); break; }
			Log("Anim: reset ped tasks %016llx(me %p)", (unsigned long long)kNatResetTasks, me);
			NativeInvoker::Call c(kNatResetTasks); c.Arg(r);
			AnimStatusF("reset tasks (me): sent (%d)", (int)c.Run());
			break;
		}
		case AnimAct::ReleaseDict: {
			Log("Anim: REMOVE_ANIM_DICT %016llx(%08X '%s')", (unsigned long long)kNatDictRemove, dh, dict);
			NativeInvoker::Call c(kNatDictRemove); c.Arg((uint64_t)dh);
			AnimStatusF("release %s: sent (%d)", dict, (int)c.Run());
			break;
		}
		default: break;
		}
	} while (false);
	if (!keepBusy) s_animBusy.store(false);
}
}
