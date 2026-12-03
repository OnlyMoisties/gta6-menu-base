#include "Log.h"
#if 0 && 0
#define XEMO_LOG_ON 1
#elif 1
#define XEMO_LOG_ON 1
#endif
#include <kernel.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

static const char* LogDir()  { return "/data/GTA6Menu"; }
static const char* LogPath() { return "/data/GTA6Menu/menu.log"; }
static ScePthreadMutex g_logMutex;
static bool g_logReady = false;

volatile uint64_t g_logStamp = 0;
void LogInit()
{
	g_logStamp = 0x510DCAE955B6EB45ull ^ (uint64_t)sceKernelGetProcessTime();
#ifndef XEMO_LOG_ON
	return;
#endif
	sceKernelMkdir(LogDir(), 0777);
	scePthreadMutexInit(&g_logMutex, nullptr, "GTA6MenuLog");
	g_logReady = true;
	Log("---- GTA6Menu log start ----");
}

void Log(const char* fmt, ...)
{
#ifndef XEMO_LOG_ON
	(void)fmt; return;
#endif
	char line[1024];
	SceKernelTimespec ts;
	sceKernelClockGettime(SCE_KERNEL_CLOCK_MONOTONIC, &ts);
	int n = snprintf(line, sizeof(line), "[%6lld.%03ld] ", (long long)ts.tv_sec, ts.tv_nsec / 1000000);

	va_list args;
	va_start(args, fmt);
	vsnprintf(line + n, sizeof(line) - n - 2, fmt, args);
	va_end(args);
	strcat(line, "\n");

	printf("%s", line);
	if (!g_logReady) return;

	scePthreadMutexLock(&g_logMutex);
	int fd = sceKernelOpen(LogPath(), SCE_KERNEL_O_WRONLY | SCE_KERNEL_O_CREAT | SCE_KERNEL_O_APPEND, 0666);
	if (fd >= 0) {
		sceKernelWrite(fd, line, strlen(line));
		sceKernelClose(fd);
	}
	scePthreadMutexUnlock(&g_logMutex);
}
