#include<windows.h>
#include<stdio.h>
#include<stdlib.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	if (argc < 4) {
		printf("Укажите количество процессов, нижнюю и верхнюю границы для поиска простых чисел\n");
		ExitProcess(1);
	}

	int countOfProcesses = atoi(argv[1]);
	int lower = atoi(argv[2]);
	int upper = atoi(argv[3]);

	if (countOfProcesses <= 0) {
		printf("Количество процессов нужно установить больше нуля\n");
		ExitProcess(1);
	}
	if (lower > upper) {
		printf("Нижняя граница должна быть меньше верхней\n");
		ExitProcess(1);
	}

	HANDLE* allProcesses = (HANDLE*)malloc(countOfProcesses * sizeof(HANDLE));
	HANDLE* allReadHandles = (HANDLE*)malloc(countOfProcesses * sizeof(HANDLE));
	int cur_processes_count = 0;

	int range = (upper - lower + 1);
	if (range < countOfProcesses) {
		countOfProcesses = range;
	}

	int perProcess = range / countOfProcesses;
	int ost = range % countOfProcesses;

	LARGE_INTEGER start_time, end_time, frequency;
	double elapsed_ms;

	QueryPerformanceFrequency(&frequency);

	QueryPerformanceCounter(&start_time);

	for (int i = 0; i < countOfProcesses; i++) {
		int cur_lower = lower + i * perProcess + (i < ost ? i : ost);
		int cur_upper = cur_lower + perProcess - 1 + (i < ost ? 1 : 0);

		SECURITY_ATTRIBUTES sa = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };
		HANDLE Wpipe, Rpipe;

		if (!CreatePipe(&Rpipe,
			&Wpipe,
			&sa,
			0)) {
			printf("Канал не создан\n");
			ExitProcess(1);
		}

		DWORD bufferSize = 1000000;
		SetNamedPipeHandleState(Rpipe, &bufferSize, NULL, NULL);
		SetNamedPipeHandleState(Wpipe, &bufferSize, NULL, NULL);

		STARTUPINFO si;
		PROCESS_INFORMATION pi;

		ZeroMemory(&si, sizeof(si));
		si.dwFlags = STARTF_USESTDHANDLES;
		si.cb = sizeof(si);
		si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
		si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
		si.hStdOutput = Wpipe;
		ZeroMemory(&pi, sizeof(pi));

		char cmd[256];
		snprintf(cmd, sizeof(cmd), "C:\\OS\\Lab3\\Lab-03d-client\\build\\Debug\\Lab-03d-client.exe %d %d", cur_lower, cur_upper);

		if (!CreateProcessA(NULL,
			cmd,
			NULL,
			NULL,
			TRUE,
			0,
			NULL,
			NULL,
			&si,
			&pi)) {
			printf("Процесс не создан\n");
			CloseHandle(Wpipe);
			CloseHandle(Rpipe);
			return GetLastError();
		}

		allProcesses[cur_processes_count] = pi.hProcess;
		allReadHandles[cur_processes_count] = Rpipe;
		cur_processes_count++;


		CloseHandle(pi.hThread);
		CloseHandle(Wpipe);
	}

	WaitForMultipleObjects(cur_processes_count, allProcesses, TRUE, INFINITE);

	QueryPerformanceCounter(&end_time);

	elapsed_ms = (double)(end_time.QuadPart - start_time.QuadPart) * 1000.0 / frequency.QuadPart;

	for (int i = 0; i < countOfProcesses; i++) {
		DWORD col;
		int cur_count = 0;
		if (ReadFile(allReadHandles[i], &cur_count, sizeof(cur_count), &col, NULL)) {
			if (cur_count != 0) {
				int* nums = (int*)malloc(cur_count * sizeof(int));
				if (nums == NULL) {
					printf("Ошибка выделения памяти для буфера для чтения\n");
					continue;
				}
				if (ReadFile(allReadHandles[i], nums, cur_count * sizeof(int), &col, NULL)) {
					for (int j = 0; j < cur_count; j++) {
						printf("%d ", nums[j]);
					}
					printf("\n\n");
				}
				free(nums);
			}
			else {
				printf("Процесс не нашел чисел\n\n");
			}
		}
		else {
			printf("Ошибка при чтении файла\n");
		}

		CloseHandle(allReadHandles[i]);
		CloseHandle(allProcesses[i]);
	}

	printf("\n\nВремя выполнения:  %.3f миллисекунд\n", elapsed_ms);

	ExitProcess(0);
}