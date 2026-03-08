#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

#define COUNT_OF_PAGE 256

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	SYSTEM_INFO si;
	GetSystemInfo(&si);

	SIZE_T halfPartSize = COUNT_OF_PAGE / 2 * si.dwPageSize;
	SIZE_T allSize = COUNT_OF_PAGE * si.dwPageSize;

	LPVOID baseAddress = VirtualAlloc(
		NULL,
		allSize,
		MEM_RESERVE,
		PAGE_READWRITE
	);

	if (baseAddress == NULL) {
		printf("Error: VirtualAlloc with MEM_RESERVE exit with error\n");
		ExitProcess(-1);
	}

	printf("%-15s %-16p", "BaseAddress:", baseAddress);
	getchar();
	//////////

	LPVOID offsetAddress = (BYTE*)baseAddress + halfPartSize;
	LPVOID secondPartAddress = VirtualAlloc(
		offsetAddress,
		halfPartSize,
		MEM_COMMIT,
		PAGE_READWRITE
	);

	if (secondPartAddress == NULL) {
		printf("Error: VirtualAlloc with MEM_COMMIT exit with error\n");
		VirtualFree(baseAddress, 0, MEM_RELEASE);
		ExitProcess(-1);
	}

	printf("%-15s %-16p", "secondPartAddress:", secondPartAddress);
	getchar();
	//////////

	int* nums = (int*)offsetAddress;
	int numCount = halfPartSize / sizeof(int);

	for (int i = 0; i < numCount; i++) {
		nums[i] = i;
	}

	printf("Nums fill");
	getchar();
	//////////

	DWORD oldProtect;
	if (!VirtualProtect(
		secondPartAddress,
		halfPartSize,
		PAGE_READONLY,
		&oldProtect
	)) {
		printf("Error: VirtualProtect exit with error\n");
		VirtualFree(baseAddress, 0, MEM_RELEASE);
		ExitProcess(-1);
	}

	printf("Change protect attribute");
	getchar();
	//////////

	if (!VirtualFree(
		secondPartAddress,
		halfPartSize,
		MEM_DECOMMIT)) {
		printf("Error: VirtualFree with MEM_DECOMMIT exit with error %d\n", GetLastError());
		ExitProcess(-1);
	}

	printf("Release physical memory");
	getchar();
	//////////

	if (!VirtualFree(
		baseAddress,
		0,
		MEM_RELEASE)) {
		printf("Error: VirtualFree with MEM_RELEASE exit with error\n");
		ExitProcess(-1);
	}

	printf("Release virtual memory\n");
	getchar();


	ExitProcess(0);
}