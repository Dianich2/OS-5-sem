#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

HANDLE hFile;

void PrintInfo(LPSTR FileName) {
	hFile = CreateFileA(
		FileName,
		GENERIC_READ,
		0,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (hFile == INVALID_HANDLE_VALUE) {
		printf("Error: CreateFile exit with error\n");
		return;
	}

	printf("========== PrintInfo ==========\n");

	LARGE_INTEGER fileSize;
	if (!GetFileSizeEx(hFile, &fileSize)) {
		printf("Error: GetFileSizeEx exit with error\n");
		CloseHandle(hFile);
		return;
	}
	printf("File size %llu b, %.3f kib, %.5f mib\n", fileSize.QuadPart, (double)fileSize.QuadPart / 1024, (double)fileSize.QuadPart / (1024 * 1024));

	printf("File name: %s\n", FileName);

	DWORD fileType = GetFileType(hFile);
	printf("File type: ");
	switch (fileType) {
	case FILE_TYPE_CHAR: {
		printf("Character device\n");
		break;
	}
	case FILE_TYPE_DISK: {
		printf("File on disk\n");
		break;
	}
	case FILE_TYPE_PIPE: {
		printf("Pipe\n");
		break;
	}
	case FILE_TYPE_UNKNOWN: {
		if (!GetLastError()) {
			printf("Unknown\n");
			break;
		}
		else {
			printf("Error: GetFileType exit with error\n");
			CloseHandle(hFile);
			return;
		}
	}
	}

	FILETIME createTime, lastAccessTime, lastChangeTime;
	SYSTEMTIME createTimeS, lastAccessTimeS, lastChangeTimeS;
	if (!GetFileTime(
		hFile,
		&createTime,
		&lastAccessTime,
		&lastChangeTime
	)) {
		printf("Error: GetFileTime exit with error\n");
		CloseHandle(hFile);
		return;
	}

	if (!FileTimeToSystemTime(&createTime, &createTimeS)) {
		printf("Error: FileTimeToSystemTime exit with error\n");
		CloseHandle(hFile);
		return;
	}

	printf("File creation time: \n");
	printf("\tYear: %d\n", createTimeS.wYear);
	printf("\tMonth: %d\n", createTimeS.wMonth);
	printf("\tDay: %d\n", createTimeS.wDay);
	printf("\tHour: %d\n", createTimeS.wHour);
	printf("\tMinute: %d\n", createTimeS.wMinute);
	printf("\tSecond: %d\n", createTimeS.wSecond);


	if (!FileTimeToSystemTime(&lastAccessTime, &lastAccessTimeS)) {
		printf("Error: FileTimeToSystemTime exit with error\n");
		CloseHandle(hFile);
		return;
	}

	printf("File last access time: \n");
	printf("\tYear: %d\n", lastAccessTimeS.wYear);
	printf("\tMonth: %d\n", lastAccessTimeS.wMonth);
	printf("\tDay: %d\n", lastAccessTimeS.wDay);
	printf("\tHour: %d\n", lastAccessTimeS.wHour);
	printf("\tMinute: %d\n", lastAccessTimeS.wMinute);
	printf("\tSecond: %d\n", lastAccessTimeS.wSecond);


	if (!FileTimeToSystemTime(&lastChangeTime, &lastChangeTimeS)) {
		printf("Error: FileTimeToSystemTime exit with error\n");
		CloseHandle(hFile);
		return;
	}

	printf("File last change time: \n");
	printf("\tYear: %d\n", lastChangeTimeS.wYear);
	printf("\tMonth: %d\n", lastChangeTimeS.wMonth);
	printf("\tDay: %d\n", lastChangeTimeS.wDay);
	printf("\tHour: %d\n", lastChangeTimeS.wHour);
	printf("\tMinute: %d\n", lastChangeTimeS.wMinute);
	printf("\tSecond: %d\n", lastChangeTimeS.wSecond);

	CloseHandle(hFile);

	DWORD binaryType;
	if (!GetBinaryTypeA(FileName, &binaryType)) {
		printf("File is not binary\n");
		return;
	}

	switch (binaryType) {
	case SCS_32BIT_BINARY: {
		printf("32-bit application for Windows\n");
		break;
	}
	case SCS_64BIT_BINARY: {
		printf("64-bit application for Windows\n");
		break;
	}
	case SCS_DOS_BINARY: {
		printf("MS-DOS based application\n");
		break;
	}
	case SCS_OS216_BINARY: {
		printf("16-bit OS/2-based application\n");
		break;
	}
	case SCS_PIF_BINARY: {
		printf("A PIF file that runs an MS-DOS-based application\n");
		break;
	}
	case SCS_POSIX_BINARY: {
		printf("POSIX based application\n");
		break;
	}
	case SCS_WOW_BINARY: {
		printf("16-bit application for Windows\n");
		break;
	}
	}
}


void PrintText(LPSTR FileName) {
	char* ext = strstr(FileName, ".txt");

	if (ext == NULL) {
		printf("\nFile is not txt\n");
		return;
	}

	hFile = CreateFileA(
		FileName,
		GENERIC_READ,
		0,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (hFile == INVALID_HANDLE_VALUE) {
		printf("Error: CreateFile exit with error\n");
		ExitProcess(-1);
	}

	DWORD rdB;
	char ch;

	printf("\n========== PrintText ==========\n\n");
	while (TRUE) {
		if (!ReadFile(
			hFile,
			&ch,
			sizeof(ch),
			&rdB,
			NULL
		)) {
			printf("Error: ReadFile exit with error\n");
			CloseHandle(hFile);
			return;
		}

		if (rdB == 0) {
			break;
		}
		else {
			printf("%c", ch);
		}
	}

	CloseHandle(hFile);
	return;
}

int main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("Error: you must set path to file\n");
		ExitProcess(-1);
	}

	PrintInfo(argv[1]);
	PrintText(argv[1]);

	ExitProcess(0);
}