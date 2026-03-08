#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	const char* nameOFEvent = "hevent";

	HANDLE hevent = CreateEventA(
		NULL,
		TRUE,
		FALSE,
		nameOFEvent
	);

	if (hevent == NULL) {
		printf("Error: CreateEvent exit with error\n");
		ExitProcess(-1);
	}

	int countOfIterations = 90;
	char cmdLineA[] = "C:\\OS\\Lab6\\bufForLab-06dProc\\build\\Debug\\bufForLab-06dProc.exe A 90 hevent";

	STARTUPINFOA siA;
	PROCESS_INFORMATION piA;
	ZeroMemory(&siA, sizeof(siA));
	siA.cb = sizeof(siA);
	ZeroMemory(&piA, sizeof(piA));

	if (!CreateProcessA(
		NULL,
		cmdLineA,
		NULL,
		NULL,
		FALSE,
		CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&siA,
		&piA
	)) {
		printf("Error: CreateProcess exit with error\n");
	}

	char cmdLineB[] = "C:\\OS\\Lab6\\bufForLab-06dProc\\build\\Debug\\bufForLab-06dProc.exe B 90 hevent";

	STARTUPINFOA siB;
	PROCESS_INFORMATION piB;
	ZeroMemory(&siB, sizeof(siB));
	siB.cb = sizeof(siB);
	ZeroMemory(&piB, sizeof(piB));

	if (!CreateProcessA(
		NULL,
		cmdLineB,
		NULL,
		NULL,
		FALSE,
		CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&siB,
		&piB
	)) {
		printf("Error: CreateProcess exit with error\n");
	}

	const char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Количество итераций = %d\n", countOfIterations);
	printf("  NAME  -  №итерации  - userLetter \n");

	for (int i = 0; i < countOfIterations; i++) {
		if (i == 15) {
			SetEvent(hevent);
		}
		printf("%5s   - %7d     - %5c\n", "main", i + 1, username[i % usernameLength]);
		Sleep(100);
	}
	system("pause");

	WaitForSingleObject(piA.hProcess, INFINITE);
	WaitForSingleObject(piB.hProcess, INFINITE);

	CloseHandle(piA.hProcess);
	CloseHandle(piA.hThread);
	CloseHandle(piB.hProcess);
	CloseHandle(piB.hThread);
	CloseHandle(hevent);

	ExitProcess(0);
}