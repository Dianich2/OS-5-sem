#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
	char* threadName;
	int countOfIterations;
} parms;

HANDLE hsemaphore;

DWORD WINAPI FuncForThread(LPVOID parm) {
	parms* par = (parms*)parm;
	if (par->countOfIterations < 1) {
		printf("Ошибка: количество итераций должно быть положительным!\n");
		return 1;
	}

	const char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Количество итераций = %d\n", par->countOfIterations);
	printf("  NAME  -  №итерации  - userLetter \n");

	for (int i = 0; i < par->countOfIterations; i++) {
		if (i == 29) {
			WaitForSingleObject(hsemaphore, INFINITE);
		}
		printf("%5s   - %7d     - %5c\n", par->threadName, i + 1, username[i % usernameLength]);
		Sleep(100);
		if (i == 59) {
			ReleaseSemaphore(hsemaphore, 1, NULL);
		}
	}
	return 0;
}

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	hsemaphore = CreateSemaphoreA(
		NULL,
		1,
		1,
		NULL
	);

	parms parms1;
	parms1.threadName = (char*)"A";
	parms1.countOfIterations = 90;
	HANDLE A = CreateThread(
		NULL,
		0,
		FuncForThread,
		&parms1,
		0,
		NULL
	);

	if (A == NULL) {
		printf("Ошибка: не удалось создать поток A\n");
	}

	parms parms2;
	parms2.threadName = (char*)"B";
	parms2.countOfIterations = 90;
	HANDLE B = CreateThread(
		NULL,
		0,
		FuncForThread,
		&parms2,
		0,
		NULL
	);

	if (B == NULL) {
		printf("Ошибка: не удалось создать поток B\n");
	}

	parms parms3;
	parms3.threadName = (char*)"main";
	parms3.countOfIterations = 90;
	FuncForThread(&parms3);

	WaitForSingleObject(A, INFINITE);
	WaitForSingleObject(B, INFINITE);

	CloseHandle(A);
	CloseHandle(B);
	CloseHandle(hsemaphore);
}