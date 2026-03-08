#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

DWORD indexForTLS;
int globS = 0;
int* globAr = NULL;

LARGE_INTEGER start_time, end_time, frequency;
double elapsed_ms;

BOOL isPrime(int num) {
	if (num <= 1) {
		return FALSE;
	}
	for (int i = 2; i * i <= num; i++) {
		if (num % i == 0) return FALSE;
	}
	return TRUE;
}

DWORD WINAPI L4Primes(LPVOID lpParms) {
	int* parms = (int*)lpParms;
	int lower = *(parms);
	int upper = *(parms + 1);

	int* bufInTLS = (int*)malloc((upper - lower + 1) * sizeof(int));

	TlsSetValue(indexForTLS, bufInTLS);

	int col = 0;
	for (int i = lower; i <= upper; i++) {
		if (isPrime(i)) {
			bufInTLS[col++] = i;
		}
	}

	int* bufFromTLS = (int*)TlsGetValue(indexForTLS);

	for (int i = 0; i < col; i++) {
		globAr[globS++] = bufFromTLS[i];
	}

	free(bufInTLS);
	free(parms);
	return 0;
}

int compFunc(const void* a, const void* b) {
	return(*(const int*)a - *(const int*)b);
}

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	if (argc < 4) {
		printf("ќшибка: должно быть задано количество потоков, нижн€€ и верхн€€ границы диапазона\n");
		ExitProcess(1);
	}

	int countOfThreads = atoi(argv[1]);
	int lower = atoi(argv[2]);
	int upper = atoi(argv[3]);

	if (countOfThreads < 0) {
		printf("ќшибка: количество потоков должно быть положительным\n");
		ExitProcess(1);
	}

	if (lower > upper) {
		printf("ќшибка: нижн€€ граница диапазона должна быть меньше верхней\n");
		ExitProcess(1);
	}

	indexForTLS = TlsAlloc();

	globAr = (int*)malloc((upper - lower + 1) * sizeof(int));

	int range = (upper - lower + 1);
	if (range < countOfThreads) {
		countOfThreads = range;
	}

	int perThread = range / countOfThreads;
	int ost = range % countOfThreads;

	HANDLE* allThreads = (HANDLE*)malloc(countOfThreads * sizeof(HANDLE));

	QueryPerformanceFrequency(&frequency);

	QueryPerformanceCounter(&start_time);

	for (int i = 0; i < countOfThreads; i++) {
		int cur_lower = lower + i * perThread + (i < ost ? i : ost);
		int cur_upper = cur_lower + perThread - 1 + (i < ost ? 1 : 0);

		int* parms = (int*)malloc(sizeof(int) * 2);
		parms[0] = cur_lower;
		parms[1] = cur_upper;

		allThreads[i] = CreateThread(
			NULL,
			0,
			L4Primes,
			parms,
			0,
			NULL
		);
	}

	WaitForMultipleObjects(countOfThreads, allThreads, TRUE, INFINITE);

	QueryPerformanceCounter(&end_time);

	elapsed_ms = (double)(end_time.QuadPart - start_time.QuadPart) * 1000.0 / frequency.QuadPart;

	for (int i = 0; i < countOfThreads; i++) {
		CloseHandle(allThreads[i]);
	}

	free(allThreads);

	qsort(globAr, globS, sizeof(int), compFunc);

	/*for (int i = 0; i < globS; i++) {
		printf("%d ", globAr[i]);
	}*/

	printf("\n\n¬рем€ выполнени€:  %.3f миллисекунд\n", elapsed_ms);

	free(globAr);
	TlsFree(indexForTLS);
	ExitProcess(0);
}