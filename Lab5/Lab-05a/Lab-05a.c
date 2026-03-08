#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]) {
	HANDLE hCurProcess = GetCurrentProcess();
	HANDLE hCurThread = GetCurrentThread();
	DWORD processPriorityClass = GetPriorityClass(hCurProcess);
	DWORD threadPriority = GetThreadPriority(hCurThread);
	DWORD_PTR processAffinityMask;
	DWORD_PTR systemAffinityMask;
	char* strProcessAffinityMask = (char*)calloc(17, sizeof(char));
	char* strSystemAffinityMask = (char*)calloc(17, sizeof(char));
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
			printf("ERROR\n");
			break;

		}
	}

	GetProcessAffinityMask(hCurProcess, &processAffinityMask, &systemAffinityMask);
	printf("Process affinity mask: %s\n", _itoa(processAffinityMask, strProcessAffinityMask, 2));
	printf("System affinity mask: %s\n", _itoa(systemAffinityMask, strSystemAffinityMask, 2));

	int countAvailableProcessorsForProcess = __popcnt64(processAffinityMask);
	printf("Count of available processors for process: %d\n", countAvailableProcessorsForProcess);

	printf("Number of processors for current thread: %d\n", GetCurrentProcessorNumber());

	free(strProcessAffinityMask);
	free(strSystemAffinityMask);
	ExitProcess(0);
}
