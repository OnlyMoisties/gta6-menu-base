#pragma once
#include <stdint.h>
#include <string.h>

namespace Natives {

struct Vector3 {
	float x; uint32_t _px;
	float y; uint32_t _py;
	float z; uint32_t _pz;
};

struct CallContext {
	void*    ret;
	uint32_t argCount;
	uint32_t _pad0;
	uint64_t* args;
	uint32_t dataCount;
	uint32_t _pad1;
	uint64_t data[48];
};

typedef void (*Handler)(CallContext*);
typedef Handler (*Resolver)(uint64_t hash);

void SetResolver(Resolver fn);
bool Ready();
Handler Find(uint64_t hash);

void FixVectors(CallContext* ctx);

template <typename T> inline uint64_t ToArg(T v)
{
	uint64_t out = 0;
	static_assert(sizeof(T) <= 8, "native args are at most 8 bytes");
	memcpy(&out, &v, sizeof(T));
	return out;
}

template <typename R, typename... A>
inline R Invoke(uint64_t hash, A... a)
{
	R result{};
	Handler h = hash ? Find(hash) : nullptr;
	if (!h) return result;

	uint64_t args[sizeof...(A) + 1] = { ToArg(a)... };
	uint64_t ret[4] = {};
	CallContext ctx;
	memset(&ctx, 0, sizeof(ctx));
	ctx.ret = ret;
	ctx.argCount = sizeof...(A);
	ctx.args = args;
	h(&ctx);
	FixVectors(&ctx);
	memcpy(&result, ret, sizeof(R) <= sizeof(ret) ? sizeof(R) : sizeof(ret));
	return result;
}

template <typename... A>
inline void InvokeVoid(uint64_t hash, A... a) { Invoke<uint64_t>(hash, a...); }

}
