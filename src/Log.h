#pragma once

void LogInit();
void Log(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
#if 0 && 0

#define Log(fmt, ...) Log(fmt, ##__VA_ARGS__)
#elif 0

template <class... A> __attribute__((always_inline)) inline void XsLogDrop(const A&...) {}
#define Log(fmt, ...) XsLogDrop(__VA_ARGS__)
#endif
