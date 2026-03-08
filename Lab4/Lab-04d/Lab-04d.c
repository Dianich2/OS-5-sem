#include <windows.h>
#include <stdio.h>
#include <tchar.h>
#include <tlhelp32.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	HANDLE hsnap;
	if ((hsnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0)) == INVALID_HANDLE_VALUE) {
		printf("Ошибка получения информации о процессах системы!\n");
		ExitProcess(1);
	}

	int id = GetCurrentProcessId();

	THREADENTRY32 te32;
	te32.dwSize = sizeof(THREADENTRY32);
	if (!Thread32First(hsnap, &te32)) {
		printf("Ошибка получения информации о первом потоке!\n");
		CloseHandle(hsnap);
		ExitProcess(1);
	}
	if (te32.th32OwnerProcessID == id) {
		printf("Thread TID: %lu\n", te32.th32ThreadID);
	}

	while (Thread32Next(hsnap, &te32)) {
		if (te32.th32OwnerProcessID == id) {
			printf("Thread TID: %lu\n", te32.th32ThreadID);
		}
	}
	CloseHandle(hsnap);
	ExitProcess(0);
}
