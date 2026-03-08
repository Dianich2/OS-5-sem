#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h> 

DWORD getProcessPriorityClassNum(char* namePriorityClass) {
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

DWORD getThreadPriorityClassNum(char* namePriorityClass) {
	if (strcmp(namePriorityClass, "Idle") == 0) {
		return THREAD_PRIORITY_IDLE;
	}
	if (strcmp(namePriorityClass, "Lowest") == 0) {
		return THREAD_PRIORITY_LOWEST;
	}
	if (strcmp(namePriorityClass, "Below Normal") == 0) {
		return THREAD_PRIORITY_BELOW_NORMAL;
	}
	if (strcmp(namePriorityClass, "Normal") == 0) {
		return THREAD_PRIORITY_NORMAL;
	}
	if (strcmp(namePriorityClass, "Above Normal") == 0) {
		return THREAD_PRIORITY_ABOVE_NORMAL;
	}
	if (strcmp(namePriorityClass, "Highest") == 0) {
		return THREAD_PRIORITY_HIGHEST;
	}
	if (strcmp(namePriorityClass, "Time Crirical") == 0) {
		return THREAD_PRIORITY_TIME_CRITICAL;
	}
	return 0;
}

DWORD WINAPI Lab_05x(LPVOID parm) {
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
	return 0;
}


int main(int argc, char* argv[]) {
	if (argc < 5) {
		printf("Error: you must set affinity mask, priority class for process, priority class for first and second child thread!\n");
		ExitProcess(1);
	}

	printf("Parms:\n");
	printf("Affinity mask: %s\n", argv[1]);
	printf("Priority class for process: %s\n", argv[2]);
	printf("Priority class for first thread: %s\n", argv[2]);
	printf("Priority class for second thread: %s\n", argv[3]);

	DWORD_PTR affinityMask = strtoul(argv[1], NULL, 0);

	if (!SetProcessAffinityMask(GetCurrentProcess(), affinityMask)) {
		printf("Error: SetProcessAffinityMask exit with error!\n");
		ExitProcess(1);
	}

	DWORD processPriorityClass = getProcessPriorityClassNum(argv[2]);
	if (!SetPriorityClass(GetCurrentProcess(), processPriorityClass)) {
		printf("Error: SetPriorityClass exit with error!\n");
		ExitProcess(1);
	}

	DWORD firstThreadPriority = getThreadPriorityClassNum(argv[3]);
	DWORD secondThreadPriority = getThreadPriorityClassNum(argv[4]);

	HANDLE firstHandle = NULL;
	firstHandle = CreateThread(
		NULL,
		0,
		Lab_05x,
		NULL,
		CREATE_SUSPENDED,
		NULL
	);

	if (firstHandle == NULL) {
		printf("Error: CreateThread exit with error\n");
	}

	if (!SetThreadPriority(firstHandle, firstThreadPriority)) {
		printf("Error: SetThreadPriority exit with error!\n %d\n", GetLastError());
		ExitProcess(1);
	}

	ResumeThread(firstHandle);

	HANDLE secondHandle = NULL;
	secondHandle = CreateThread(
		NULL,
		0,
		Lab_05x,
		NULL,
		CREATE_SUSPENDED,
		NULL
	);

	if (secondHandle == NULL) {
		printf("Error: CreateThread exit with error\n");
	}

	if (!SetThreadPriority(secondHandle, secondThreadPriority)) {
		printf("Error: SetThreadPriority exit with error!\n %d\n", GetLastError());
		ExitProcess(1);
	}

	ResumeThread(secondHandle);

	WaitForSingleObject(firstHandle, INFINITE);
	WaitForSingleObject(secondHandle, INFINITE);

	CloseHandle(firstHandle);
	CloseHandle(secondHandle);

	system("pause");
	ExitProcess(0);
}
