#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	if (argc < 4) {
		printf("You must set name of process, count of iteration and event name\n");
		ExitProcess(-1);
	}

	HANDLE hevent = OpenEventA(
		EVENT_ALL_ACCESS,
		FALSE,
		argv[3]
	);

	if (hevent == NULL) {
		printf("Error: OpenEvent exit with error\n");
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
		WaitForSingleObject(hevent, INFINITE);
		printf("%5s   - %7d     - %5c\n", argv[1], i + 1, username[i % usernameLength]);
		Sleep(100);
	}

	system("pause");

	ExitProcess(0);
}