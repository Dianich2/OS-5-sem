#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	if (argc < 2) {
		printf("Ошибка: не задано количество итераций!\n");
		ExitProcess(1);
	}

	int count = atoi(argv[1]);

	if (count < 1) {
		printf("Ошибка: количество итераций должно быть положительным!\n");
		ExitProcess(1);
	}

	char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Количество итераций = %d\n", count);
	printf("  PID  -  TID  -  №итерации  - userLetter \n");

	for (int i = 0; i < count; i++) {
		printf(" %5d - %5d - %7d     - %5c\n", GetCurrentProcessId(), GetCurrentThreadId(), i + 1, username[i % usernameLength]);
		Sleep(300);
	}

	ExitProcess(0);
}