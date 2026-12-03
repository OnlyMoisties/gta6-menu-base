#include "Natives.h"
#include "Log.h"

namespace Natives {

static Resolver g_resolver = nullptr;

struct CacheEntry { uint64_t hash; Handler handler; };
static CacheEntry g_cache[512];
static int g_cacheCount = 0;

void SetResolver(Resolver fn)
{
	g_resolver = fn;
	g_cacheCount = 0;
	Log("Natives: resolver %s", fn ? "set" : "cleared");
}

bool Ready() { return g_resolver != nullptr; }

Handler Find(uint64_t hash)
{
	if (!g_resolver) return nullptr;
	for (int i = 0; i < g_cacheCount; i++)
		if (g_cache[i].hash == hash) return g_cache[i].handler;

	Handler h = g_resolver(hash);
	if (!h) Log("Natives: no handler for 0x%016llx", (unsigned long long)hash);
	if (g_cacheCount < (int)(sizeof(g_cache) / sizeof(g_cache[0])))
		g_cache[g_cacheCount++] = { hash, h };
	return h;
}

void FixVectors(CallContext* ctx)
{

	for (uint32_t i = 0; i < ctx->dataCount && i * 2 + 1 < 48; i++) {
		float* dst = (float*)ctx->data[i * 2];
		float* src = (float*)ctx->data[i * 2 + 1];
		if (!dst || !src) continue;
		dst[0] = src[0];
		dst[2] = src[1];
		dst[4] = src[2];
	}
}

}
