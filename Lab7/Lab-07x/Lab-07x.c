#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

#define TIMER_NAME "syncTimer"

ULONGLONG countOfNums = 0;
HANDLE hTimer = NULL;

LARGE_INTEGER start_time, end_time, frequency;
double diffTime = 0;;

BOOL isPrime(DWORD num) {
	if (num <= 1) {
		return FALSE;
	}
	for (int i = 2; i * i <= num; i++) {
		if (num % i == 0) return FALSE;
	}
	return TRUE;
}

void Primes() {
	DWORD i = 1;
	while (WaitForSingleObject(hTimer, 0) != WAIT_OBJECT_0) {
		if (isPrime(i)) {
			printf("%lld: %ld    ", ++countOfNums, i);
		}
		i++;
	}
	return;
}

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	if (argc != 2) {
		printf("Error: you must set process name\n");
		ExitProcess(-1);
	}

	char TimerName[50] = { 0 };
	strncpy(TimerName, TIMER_NAME, sizeof(TimerName) - 1);
	strcat(TimerName, argv[1]);

	hTimer = OpenWaitableTimerA(
		SYNCHRONIZE,
		FALSE,
		TimerName
	);

	if (hTimer == NULL) {
		printf("Error: OpenEvent exit with error\n");
		ExitProcess(-1);
	}

	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&start_time);

	Primes();

	QueryPerformanceCounter(&end_time);

	diffTime = (double)(end_time.QuadPart - start_time.QuadPart) * 1000.0 / frequency.QuadPart;

	printf("\n\nExecution time: %.6f milliseconds\n", diffTime);

	CloseHandle(hTimer);

	system("pause");
	ExitProcess(0);
}