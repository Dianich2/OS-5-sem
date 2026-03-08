#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#define M_PI 3.141592653589793115997963468544185161590576171875

long long numSum = 0;
double allSum = 0.0;
long long countOfMembers = 0;
long long numCurFiber = 0;
long long portionSizePerFiber = 20000;
long long countOfFibers = 0;
LARGE_INTEGER start_time, end_time, frequency;
double elapsed_ms;


LPVOID* fibers = NULL;
LPVOID main_fiber = NULL;
LPVOID manager_fiber = NULL;

volatile int stop_signal = 0;

BOOL WINAPI CtrlCHandler(DWORD signal) {
	if (signal == CTRL_C_EVENT) {
		stop_signal = 1;
		return TRUE;
	}
	return FALSE;
}

VOID WINAPI fiberCalc(LPVOID lpParms) {
	while (!stop_signal) {
		for (int i = 0; i < portionSizePerFiber && !stop_signal; i++) {
			double nextMember = 1.0 / (2 * numSum + 1);

			if (numSum % 2 == 0) {
				allSum += nextMember;
			}
			else {
				allSum -= nextMember;
			}

			countOfMembers++;
			numSum++;
			if (stop_signal) {
				break;
			}
		}
		SwitchToFiber(manager_fiber);
	}
}

VOID WINAPI manageFibers(LPVOID lpParms) {
	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&start_time);
	while (!stop_signal) {
		if (fibers[numCurFiber]) {
			SwitchToFiber(fibers[numCurFiber]);
		}
		numCurFiber = (numCurFiber + 1) % countOfFibers;
	}
	QueryPerformanceCounter(&end_time);

	double cur_pi = allSum * 4.0;
	double diff = fabs(cur_pi - M_PI);
	elapsed_ms = (double)(end_time.QuadPart - start_time.QuadPart) * 1000.0 / frequency.QuadPart;

	printf("Номер суммы = %lld\nЧисло членов ряда = %lld\nТекущее приближение = %.48f\nРазница с настоящим = %.48f\n\n", numSum, countOfMembers, cur_pi, diff);
	printf("Время выполнения:  %.3f секунд\n", elapsed_ms / 1000);

	SwitchToFiber(main_fiber);
}


int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	if (!SetConsoleCtrlHandler(CtrlCHandler, TRUE)) {
		printf("Ошибка: не удалось установить обработчик Ctrl+C\n");
		return 1;
	}

	if (argc < 2) {
		printf("Ошибка: должно быть задано количество волокон\n");
		ExitProcess(1);
	}

	countOfFibers = atoll(argv[1]);

	if (countOfFibers < 0) {
		printf("Ошибка: количество волокон должно быть положительным\n");
		ExitProcess(1);
	}

	main_fiber = ConvertThreadToFiber(NULL);
	if (!main_fiber) {
		printf("Ошибка: не получилось выполнить преобразование потока в волокно\n");
		ExitProcess(1);
	}

	manager_fiber = CreateFiber(0, manageFibers, NULL);
	if (!manager_fiber) {
		printf("Ошибка: не получилось создать волокно-менеджера\n");
		ExitProcess(1);
	}

	fibers = (LPVOID*)malloc(countOfFibers * sizeof(LPVOID));
	for (int i = 0; i < countOfFibers; i++) {
		fibers[i] = CreateFiber(0, fiberCalc, NULL);
		if (!fibers[i]) {
			printf("Ошибка: не получилось создать волокно\n");
			ExitProcess(1);
		}
	}

	SwitchToFiber(manager_fiber);
	
	for (int i = 0; i < countOfFibers; i++) {
		if (fibers[i]) {
			DeleteFiber(fibers[i]);
		}
	}
	free(fibers);

	if (manager_fiber) {
		DeleteFiber(manager_fiber);
	}

	if (main_fiber) {
		ConvertFiberToThread();
	}

	ExitProcess(0);
}