#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h> 

DWORD getPriorityClassNum(char* namePriorityClass) {
	if (strcmp(namePriorityClass, "Idle") == 0) {
		return IDLE_PRIORITY_CLASS;
	}
	if (strcmp(namePriorityClass, "Below Normal") == 0) {
		return BELOW_NORMAL_PRIORITY_CLASS;
	}
	if (strcmp(namePriorityClass, "Normal") == 0) {
		return NORMAL_PRIORITY_CLASS;
	}
	if (strcmp(namePriorityClass, "Above Normal") == 0) {
		return ABOVE_NORMAL_PRIORITY_CLASS;
	}
	if (strcmp(namePriorityClass, "High") == 0) {
		return HIGH_PRIORITY_CLASS;
	}
	if (strcmp(namePriorityClass, "Realtime") == 0) {
		return REALTIME_PRIORITY_CLASS;
	}
	return 0;
}

int main(int argc, char* argv[]) {
	if (argc < 4) {
		printf("Error: you must set affinity mask, priority class for first and second child process!\n");
		ExitProcess(1);
	}

	printf("Parms:\n");
	printf("Affinity mask: %s\n", argv[1]);
	printf("Priority class for first process: %s\n", argv[2]);
	printf("Priority class for second process: %s\n", argv[3]);

	DWORD_PTR affinityMask = strtoul(argv[1], NULL, 0);

	if (!SetProcessAffinityMask(GetCurrentProcess(), affinityMask)) {
		printf("Error: SetProcessAffinityMask exit with error!\n");
		ExitProcess(1);
	}

	wchar_t buf[] = L"C:\\OS\\Lab5\\Lab-05x\\build\\Debug\\Lab-05x.exe";

	STARTUPINFO si;
	PROCESS_INFORMATION pi;

	DWORD firstPriorityClass = getPriorityClassNum(argv[2]);

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	if (!CreateProcessW(
		NULL,
		buf,
		NULL,
		NULL,
		FALSE,
		firstPriorityClass | CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&si,
		&pi
	)) {
		printf("Error: CreateProcessW exit with error!\n");
		ExitProcess(1);
	}


	STARTUPINFO si2;
	PROCESS_INFORMATION pi2;

	ZeroMemory(&si2, sizeof(si2));
	si2.cb = sizeof(si2);
	ZeroMemory(&pi2, sizeof(pi2));

	DWORD secondPriorityClass = getPriorityClassNum(argv[3]);

	if (!CreateProcessW(
		NULL,
		buf,
		NULL,
		NULL,
		FALSE,
		secondPriorityClass | CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&si2,
		&pi2
	)) {
		printf("Error: CreateProcessW exit with error!\n");
		CloseHandle(pi.hThread);
		CloseHandle(pi.hProcess);
		ExitProcess(1);
	}

	WaitForSingleObject(pi.hProcess, INFINITE);
	WaitForSingleObject(pi2.hProcess, INFINITE);

	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
	CloseHandle(pi2.hThread);
	CloseHandle(pi2.hProcess);

	ExitProcess(0);
}