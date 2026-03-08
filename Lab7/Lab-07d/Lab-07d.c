#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#pragma warning(disable : 4996)

#define TIMER_NAME "syncTimer"

HANDLE htimer = NULL;
HANDLE htimer2 = NULL;

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	char firstTimerName[50] = { 0 };
	strncpy(firstTimerName, TIMER_NAME, sizeof(firstTimerName) - 1);
	strcat(firstTimerName, "A");

	htimer = CreateWaitableTimerA(
		NULL,
		FALSE,
		firstTimerName
	);

	if (htimer == NULL) {
		printf("Error: CreateWaitableTimer exit with error\n");
		ExitProcess(-1);
	}

	LARGE_INTEGER liA;
	liA.QuadPart = -(LONGLONG)(60.3 * 10000000);

	SetWaitableTimer(
		htimer,
		&liA,
		0,
		NULL,
		NULL,
		FALSE
	);

	char cmd[] = "C:\\OS\\Lab7\\Lab-07x\\build\\Debug\\Lab-07x.exe A";

	STARTUPINFOA si;
	PROCESS_INFORMATION pi;

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	if (!CreateProcessA(
		NULL,
		cmd,
		NULL,
		NULL,
		FALSE,
		CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&si,
		&pi
	)) {
		printf("Error: CreateProcess exit with error %d\n", GetLastError());
		CloseHandle(htimer);
		CloseHandle(htimer2);
		ExitProcess(-1);
	}

	char secondTimerName[50] = { 0 };
	strncpy(secondTimerName, TIMER_NAME, sizeof(secondTimerName) - 1);
	strcat(secondTimerName, "B");

	htimer2 = CreateWaitableTimerA(
		NULL,
		FALSE,
		secondTimerName
	);

	if (htimer2 == NULL) {
		printf("Error: CreateWaitableTimer exit with error\n");
		ExitProcess(-1);
	}

	LARGE_INTEGER liB;
	liB.QuadPart = -(LONGLONG)(120.7 * 10000000);

	SetWaitableTimer(
		htimer2,
		&liB,
		0,
		NULL,
		NULL,
		FALSE
	);

	char cmd2[] = "C:\\OS\\Lab7\\Lab-07x\\build\\Debug\\Lab-07x.exe B";

	STARTUPINFOA si2;
	PROCESS_INFORMATION pi2;

	ZeroMemory(&si2, sizeof(si2));
	si2.cb = sizeof(si2);
	ZeroMemory(&pi2, sizeof(pi2));

	if (!CreateProcessA(
		NULL,
		cmd2,
		NULL,
		NULL,
		FALSE,
		CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&si2,
		&pi2
	)) {
		printf("Error: CreateProcess exit with error\n");
		CloseHandle(htimer);
		CloseHandle(htimer2);
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);
		ExitProcess(-1);
	}

	WaitForSingleObject(pi.hProcess, INFINITE);

	WaitForSingleObject(pi2.hProcess, INFINITE);

	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	CloseHandle(pi2.hProcess);
	CloseHandle(pi2.hThread);

	CloseHandle(htimer);
	CloseHandle(htimer2);

	ExitProcess(0);
}