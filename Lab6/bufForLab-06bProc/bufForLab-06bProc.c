#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	if (argc < 4) {
		printf("You must set name of process, count of iteration and mutex name\n");
		ExitProcess(-1);
	}

	HANDLE hmutex = OpenMutexA(
		MUTEX_ALL_ACCESS,
		FALSE,
		argv[3]
	);

	if (hmutex == INVALID_HANDLE_VALUE) {
		printf("Error: OpenMutex exit with error\n");
		ExitProcess(-1);
	}

	int countOfIterations = atoi(argv[2]);
	if (countOfIterations < 1) {
		printf("Error: count of iteration must be positive!\n");
		ExitProcess(-1);
	}

	const char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Количество итераций = %d\n", countOfIterations);
	printf("  NAME  -  №итерации  - userLetter \n");

	for (int i = 0; i < countOfIterations; i++) {
		if (i == 29) {
			WaitForSingleObject(hmutex, INFINITE);
		}
		printf("%5s   - %7d     - %5c\n", argv[1], i + 1, username[i % usernameLength]);
		Sleep(100);
		if (i == 59) {
			ReleaseMutex(hmutex);
		}
	}

	CloseHandle(hmutex);
	system("pause");

	ExitProcess(0);
}