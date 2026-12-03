#pragma once
#include <stdint.h>
#include <string.h>

namespace NativeInvoker {

struct Ref { uint64_t lo, hi; bool Valid() const { return lo || hi; } };
struct Vec3 { float x, y, z, pad; };

void Init(uint64_t base);
bool Has(uint64_t hash);
int Count();
bool Entry(int i, uint64_t* hash, uint32_t* handlerOffset);

class Call {
public:
	explicit Call(uint64_t hash) : m_hash(hash) { memset(m_args, 0, sizeof(m_args)); memset(m_ret, 0, sizeof(m_ret)); }
	Call& Arg(uint64_t v)  { if (m_n < 32) m_args[m_n++] = v; return *this; }
	Call& Arg(int v)       { return Arg((uint64_t)(int64_t)v); }
	Call& Arg(bool v)      { return Arg((uint64_t)(v ? 1 : 0)); }
	Call& Arg(float v)     { uint64_t s = 0; memcpy(&s, &v, 4); return Arg(s); }
	Call& Arg(const Ref& r)  { if (m_n + 2 <= 32) { m_args[m_n++] = r.lo; m_args[m_n++] = r.hi; } return *this; }
	Call& Arg(const Vec3& v) { if (m_n + 2 <= 32) { memcpy(&m_args[m_n], &v, 16); m_n += 2; } return *this; }
	bool Run();
	template <typename T> T Get() const { T out{}; memcpy(&out, m_ret, sizeof(T)); return out; }
private:
	uint64_t m_hash;
	alignas(16) uint64_t m_args[32];
	alignas(16) uint64_t m_ret[4];
	int m_n = 0;
};

}
