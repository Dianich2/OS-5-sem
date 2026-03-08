#include<stdio.h>
#include<windows.h>
#include<tchar.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	STARTUPINFO si;
	PROCESS_INFORMATION pi;

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));


	STARTUPINFO si2;
	PROCESS_INFORMATION pi2;

	ZeroMemory(&si2, sizeof(si2));
	si2.cb = sizeof(si2);
	ZeroMemory(&pi2, sizeof(pi2));


	STARTUPINFO si3;
	PROCESS_INFORMATION pi3;

	ZeroMemory(&si3, sizeof(si3));
	si3.cb = sizeof(si3);
	ZeroMemory(&pi3, sizeof(pi3));

	HANDLE handles[3];
	int goodHandleInd = 0;

	LPCWSTR myPath = L"C:\\OS\\Lab3\\Lab-03x\\build\\Debug\\Lab-03x.exe";
	if (!CreateProcessW(myPath,
		NULL,
		NULL,
		NULL,
		FALSE,
		0,
		NULL,
		NULL,
		&si,
		&pi)) {
		printf("Ошибка создания первого процесса  %d\n", GetLastError());
	}
	else {
		handles[goodHandleInd++] = pi.hProcess;
	};


	wchar_t myPath2[] = L"C:\\OS\\Lab3\\Lab-03x\\build\\Debug\\Lab-03x.exe 20";

	if (!CreateProcessW(NULL,
		myPath2,
		NULL,
		NULL,
		FALSE,
		CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&si2,
		&pi2)) {
		printf("Ошибка создания второго процесса  %d\n", GetLastError());
	}
	else {
		handles[goodHandleInd++] = pi2.hProcess;
	};

	LPCWSTR myPath3 = L"C:\\OS\\Lab3\\Lab-03x\\build\\Debug\\Lab-03x.exe";

	if (!SetEnvironmentVariableW(L"ITER_NUM", L"25")) {
		printf("Ошибка задания локальной переменной ITER_NUM %d\n", GetLastError());
	}

	if (!CreateProcessW(myPath3,
		NULL,
		NULL,
		NULL,
		FALSE,
		CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&si3,
		&pi3)) {
		printf("Ошибка создания третьего процесса  %d\n", GetLastError());
	}
	else {
		handles[goodHandleInd++] = pi3.hProcess;
	};

	WaitForMultipleObjects(goodHandleInd, handles, TRUE, INFINITE);

	if (pi.hProcess) {
		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);
	}
	if (pi2.hProcess) {
		CloseHandle(pi2.hProcess);
		CloseHandle(pi2.hThread);
	}
	if (pi3.hProcess) {
		CloseHandle(pi3.hProcess);
		CloseHandle(pi3.hThread);
	}
}

