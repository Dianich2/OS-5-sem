#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h> 

int main(int argc, char* argv[]) {
	clock_t start, end;
	HANDLE hCurProcess = GetCurrentProcess();
	HANDLE hCurThread = GetCurrentThread();
	DWORD processPriorityClass = GetPriorityClass(hCurProcess);
	DWORD threadPriority = GetThreadPriority(hCurThread);
	start = clock();
	for (int i = 0; i < 1000000; i++) {
		if ((i + 1) % 1000 == 0) {
			printf("Current iteration number: %d\n", i + 1);
			printf("Current process PID: %d\n", GetProcessId(hCurProcess));
			printf("Current thread TID: %d\n", GetThreadId(hCurThread));
			printf("Process priority class: ");
			switch (processPriorityClass) {
			case 64: {
				printf("IDLE_PRIORITY_CLASS\n");
				break;
			}
			case 16384: {
				printf("BELOW_NORMAL_PRIORITY_CLASS\n");
				break;
			}
			case 32: {
				printf("NORMAL_PRIORITY_CLASS\n");
				break;
			}
			case 32768: {
				printf("ABOVE_NORMAL_PRIORITY_CLASS\n");
				break;
			}
			case 128: {
				printf("HIGH_PRIORITY_CLASS\n");
				break;
			}
			case 256: {
				printf("REALTIME_PRIORITY_CLASS\n");
				break;
			}
			default: {
				printf("ERROR\n");
				break;
			}
			}

			printf("Thread priority: ");
			switch (threadPriority) {
			case -15: {
				printf("THREAD_PRIORITY_IDLE\n");
				break;
			}
			case -2: {
				printf("THREAD_PRIORITY_LOWEST\n");
				break;
			}
			case -1: {
				printf("THREAD_PRIORITY_BELOW_NORMAL\n");
				break;
			}
			case 0: {
				printf("THREAD_PRIORITY_NORMAL\n");
				break;
			}
			case 1: {
				printf("THREAD_PRIORITY_ABOVE_NORMAL\n");
				break;
			}
			case 2: {
				printf("THREAD_PRIORITY_HIGHEST\n");
				break;
			}
			case 15: {
				printf("THREAD_PRIORITY_TIME_CRITICAL\n");
				break;
			}
			default: {
				printf("%d\n", threadPriority);
				break;
			}
			}
			printf("Number of processors for current thread: %d\n\n", GetCurrentProcessorNumber());
			Sleep(200);
		}
	}
	end = clock();
	printf("Time: %f seconds\n", ((float)end - start) / CLOCKS_PER_SEC);
	system("pause");
	ExitProcess(0);
}
