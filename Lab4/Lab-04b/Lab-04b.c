#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

DWORD WINAPI Lab_04x(LPVOID parm) {
	int count = *(int*)parm;
	if (count < 1) {
		printf("Ошибка: количество итераций должно быть положительным!\n");
		return 1;
	}

	char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Количество итераций = %d\n", count);
	printf("  PID  -  TID  -  №итерации  - userLetter \n");

	for (int i = 0; i < count; i++) {
		printf(" %5d - %5d - %7d     - %5c\n", GetCurrentProcessId(), GetCurrentThreadId(), i + 1, username[i % usernameLength]);
		Sleep(300);
	}
	return 0;
}



int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int firstParm = 50;

	HANDLE firstHandle = NULL;
	firstHandle = CreateThread(
		NULL,
		0,
		Lab_04x,
		&firstParm,
		0,
		NULL
	);

	if (firstHandle == NULL) {
		printf("Ошибка: не удалось создать первый поток\n");
	}

	int secondParm = 125;

	HANDLE secondHandle = NULL;
	secondHandle = CreateThread(
		NULL,
		0,
		Lab_04x,
		&secondParm,
		0,
		NULL
	);

	if (secondHandle == NULL) {
		printf("Ошибка: не удалось создать первый поток\n");
	}

	char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Количество итераций = %d\n", 100);
	printf("  PID  -  TID  -  №итерации  - userLetter \n");

	for (int i = 0; i < 100; i++) {
		if (i == 19 && firstHandle != NULL) {
			SuspendThread(firstHandle);
		}
		else if (i == 59 && firstHandle != NULL) {
			ResumeThread(firstHandle);
		}
		else if(i == 40 && secondHandle != NULL){
			SuspendThread(secondHandle);
		}
		printf(" %5d - %5d - %7d     - %5c\n", GetCurrentProcessId(), GetCurrentThreadId(), i + 1, username[i % usernameLength]);
		Sleep(300);
	}

	if (secondHandle != NULL) {
		ResumeThread(secondHandle);
	}

	if (firstHandle != NULL) {
		WaitForSingleObject(firstHandle, INFINITE);
		CloseHandle(firstHandle);
	}

	if (secondHandle != NULL) {
		WaitForSingleObject(secondHandle, INFINITE);
		CloseHandle(secondHandle);
	}

	ExitProcess(0);
}