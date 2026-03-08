#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COUNT_OF_OUTPUT 5

ULONGLONG volatile iterCount = 0;
LARGE_INTEGER li;
DWORD countOutput = 0;
HANDLE htimer;

VOID CALLBACK TimerFunc(PVOID lpParam, DWORD, DWORD) {
	printf("%lld\n", iterCount);
	countOutput++;
	if (countOutput == COUNT_OF_OUTPUT) {
		ExitProcess(0);
	}
}

int main(int argc, char* argv[]) {
	li.QuadPart = -30000000LL;
	htimer = CreateWaitableTimerA(
		NULL,
		FALSE,
		NULL
	);
	SetWaitableTimer(
		htimer,
		&li,
		3000,
		TimerFunc,
		NULL,
		TRUE
	);
	while (TRUE) {
		iterCount++;
		SleepEx(0, TRUE);
	}
}