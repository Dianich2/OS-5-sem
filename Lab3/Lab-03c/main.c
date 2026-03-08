#include <windows.h>
#include <stdio.h>
#include <tchar.h>
#include <tlhelp32.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	HANDLE hsnap;
	if ((hsnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)) == INVALID_HANDLE_VALUE) {
		printf("Ошибка получения информации о процессах системы!\n");
		ExitProcess(1);
	}

	PROCESSENTRY32 pe32;
	pe32.dwSize = sizeof(PROCESSENTRY32);
	if (!Process32First(hsnap, &pe32)) {
		printf("Ошибка получения информации о первом процессе!\n");
		CloseHandle(hsnap);
		ExitProcess(1);
	}
	printf("Process name: %s\n", pe32.szExeFile);
	printf("Process PID: %lu\n", pe32.th32ProcessID);
	printf("Process PPID: %lu\n\n", pe32.th32ParentProcessID);

	while (Process32Next(hsnap, &pe32)) {
		printf("Process name: %s\n", pe32.szExeFile);
		printf("Process PID: %lu\n", pe32.th32ProcessID);
		printf("Process PPID: %lu\n\n", pe32.th32ParentProcessID);
	}
	CloseHandle(hsnap);
	ExitProcess(0);
}
