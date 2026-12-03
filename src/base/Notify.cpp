#include <kernel.h>
#include <cstdio>
#include <cstring>
#include <cstdarg>

enum NotifyType
{
	NotificationRequest = 0,
	SystemNotification = 1,
	SystemNotificationWithUserId = 2,
	SystemNotificationWithDeviceId = 3,
	SystemNotificationWithDeviceIdRelatedToUser = 4,
	SystemNotificationWithText = 5,
	SystemNotificationWithTextRelatedToUser = 6,
	SystemNotificationWithErrorCode = 7,
	SystemNotificationWithAppId = 8,
	SystemNotificationWithAppName = 9,
	SystemNotificationWithAppInfo = 9,
	SystemNotificationWithAppNameRelatedToUser = 10,
	SystemNotificationWithParams = 11,
	SendSystemNotificationWithUserName = 12,
	SystemNotificationWithUserNameInfo = 13,
	SendAddressingSystemNotification = 14,
	AddressingSystemNotificationWithDeviceId = 15,
	AddressingSystemNotificationWithUserName = 16,
	AddressingSystemNotificationWithUserId = 17,

	UNK_1 = 100,
	TrcCheckNotificationRequest = 101,
	NpDebugNotificationRequest = 102,
	UNK_2 = 102,
};

struct NotifyBuffer
{
	NotifyType Type;
	int ReqId;
	int Priority;
	int MsgId;
	int TargetId;
	int UserId;
	int unk1;
	int unk2;
	int AppId;
	int ErrorNum;
	int unk3;
	char UseIconImageUri;
	char Message[1024];
	char Uri[1024];
	char unkstr[1024];
};

void NotifyDevice(const char* IconURI, const char* MessageFMT, ...)
{
  NotifyBuffer Buffer;
  memset(&Buffer, 0, sizeof(Buffer));

	va_list args;
	va_start(args, MessageFMT);
	vsprintf(Buffer.Message, MessageFMT, args);
	va_end(args);

  Buffer.Type = NotifyType::NotificationRequest;
	Buffer.unk3 = 0;
	Buffer.UseIconImageUri = 1;
	Buffer.TargetId = -1;
	strcpy(Buffer.Uri, IconURI);

  int fd = sceKernelOpen("/dev/notification0", SCE_KERNEL_O_WRONLY, 0);
  if (fd < 0) {

    fd = sceKernelOpen("/dev/notification1", SCE_KERNEL_O_WRONLY, 0);
    if (fd < 0) {
      return;
    }
  }

  size_t written = sceKernelWrite(fd, &Buffer, sizeof(NotifyBuffer));
  sceKernelClose(fd);
}
