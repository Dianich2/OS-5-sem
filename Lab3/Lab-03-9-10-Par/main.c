#include<windows.h>
#include<stdio.h>
#include<stdlib.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	STARTUPINFO si;
	PROCESS_INFORMATION pi;
	ZeroMemory(&si, sizeof(si));
	ZeroMemory(&pi, sizeof(pi));
	si.cb = sizeof(si);
	si.lpReserved = "Hello, my dear child!";

	char cmd[256];
	snprintf(cmd, sizeof(cmd), "C:\\OS\\Lab3\\Lab-03-9-10-Chi\\build\\Debug\\Lab-03-9-10-Chi.exe");

	if (!CreateProcessA(
		NULL,
		cmd,
		NULL,
		NULL,
		FALSE,
		CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&si,
		&pi
	)) {
		printf("Ошибка создания процесса!");
		ExitProcess(0);
	}
	WaitForSingleObject(pi.hProcess, INFINITE);
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	ExitProcess(0);
}