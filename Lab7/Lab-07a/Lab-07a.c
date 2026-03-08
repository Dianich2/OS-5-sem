#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]) {
	SYSTEMTIME worldTime;
	SYSTEMTIME localTime;

	GetSystemTime(&worldTime);
	GetLocalTime(&localTime);

	printf("SYSTEMTIME: %u-%u-%uT%u:%u:%u\n", worldTime.wYear, worldTime.wMonth, worldTime.wDay, worldTime.wHour, worldTime.wMinute, worldTime.wSecond);
	printf("LOCALTIME: %u-%u-%uT%u:%u:%u\n", localTime.wYear, localTime.wMonth, localTime.wDay, localTime.wHour, localTime.wMinute, localTime.wSecond);

	FILETIME fileWorldTime;
	FILETIME fileLocalTime;

	if (!SystemTimeToFileTime(&worldTime, &fileWorldTime)) {
		printf("Error: SystemTimeToFileTime exit with error\n");
		ExitProcess(-1);
	}

	if (!SystemTimeToFileTime(&localTime, &fileLocalTime)) {
		printf("Error: SystemTimeToFileTime exit with error\n");
		ExitProcess(-1);
	}

	ULARGE_INTEGER uiWorldTime;
	ULARGE_INTEGER uiLocalTime;
	ULARGE_INTEGER uiResTime;

	uiWorldTime.LowPart = fileWorldTime.dwLowDateTime;
	uiWorldTime.HighPart = fileWorldTime.dwHighDateTime;

	uiLocalTime.LowPart = fileLocalTime.dwLowDateTime;
	uiLocalTime.HighPart = fileLocalTime.dwHighDateTime;

	uiResTime.QuadPart = uiLocalTime.QuadPart - uiWorldTime.QuadPart;

	double hours = 0;
	hours = (double)uiResTime.QuadPart / 10000000 / 3600;

	printf("Time zone: +%02.0f\n", hours);

	printf("Format datetime: %4u-%02u-%02uT%02u:%02u:%02u+%02.0f\n", localTime.wYear, localTime.wMonth, localTime.wDay, localTime.wHour, localTime.wMinute, localTime.wSecond, hours);
}