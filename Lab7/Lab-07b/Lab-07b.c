#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#pragma warning(disable : 4996)

#define FIVE_SECONDS 5.0
#define TEN_SECONDS 10.0
#define FIFTEEN_SECONDS 15.0

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	LARGE_INTEGER freq, begin, curTime;
	QueryPerformanceFrequency(&freq);
	QueryPerformanceCounter(&begin);

	volatile ULONG64 iterCount = 0;
	BOOL isFive = FALSE, isTen = FALSE;

	while (TRUE) {
		iterCount++;
		QueryPerformanceCounter(&curTime);

		double diffTime = (double)(curTime.QuadPart - begin.QuadPart) / freq.QuadPart;

		if (!isFive && diffTime >= FIVE_SECONDS) {
			printf("Five seconds later: %lld\n", iterCount);
			isFive = TRUE;
		}

		if (!isTen && diffTime >= TEN_SECONDS) {
			printf("Ten seconds later: %lld\n", iterCount);
			isTen = TRUE;
		}

		if (diffTime >= FIFTEEN_SECONDS) {
			printf("Fifteen seconds later: %lld\n", iterCount);
			break;
		}
	}
	ExitProcess(0);
}