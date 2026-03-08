#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <tchar.h>

#define BLOCK_SIZE 1024 * 64
#define READ_OP 0
#define WRITE_OP 1
#define COUNT_OF_THREAD 3

HANDLE hSourceDir;
HANDLE hDestDir;
HANDLE hIoPort;
HANDLE* threads;

LONGLONG allBytesToCopy = 0;
LONGLONG volatile allCopiedBytes = 0;
LONGLONG countOfUsedFiles = 0;
LARGE_INTEGER allFilesSize;

typedef struct FILE_CONTEXT {
	OVERLAPPED overlapped;
	ULONGLONG countOfCopiedBytes;
	LARGE_INTEGER fileSize;
	DWORD opType;
	HANDLE hSourceFile;
	HANDLE hDestFile;
	LPVOID buf;
} FILE_CONTEXT;

DWORD WINAPI ThreadFunc(LPVOID parms) {
	DWORD getB;
	ULONG_PTR compKey;
	OVERLAPPED* overlapped = NULL;
	while (TRUE) {
		BOOL res = GetQueuedCompletionStatus(
			hIoPort,
			&getB,
			&compKey,
			&overlapped,
			INFINITE
		);

		if (overlapped == NULL && compKey == 0) {
			break;
		}
		FILE_CONTEXT* fileContext = (FILE_CONTEXT*)overlapped;

		if (res && getB > 0) {
			if (fileContext->opType == READ_OP) {
				fileContext->opType = WRITE_OP;

				if (!WriteFile(
					fileContext->hDestFile,
					fileContext->buf,
					getB,
					NULL,
					&fileContext->overlapped
				)) {
					if (GetLastError() != ERROR_IO_PENDING) {
						printf("Error: WriteFile exit with error %d\n", GetLastError());
						return 1;
					}
				}
			}
			else if (fileContext->opType == WRITE_OP) {
				InterlockedAdd64(&allCopiedBytes, getB);
				fileContext->countOfCopiedBytes += getB;

				if (fileContext->countOfCopiedBytes >= fileContext->fileSize.QuadPart) {
					CloseHandle(fileContext->hSourceFile);
					CloseHandle(fileContext->hDestFile);
					VirtualFree(fileContext->buf, 0, MEM_RELEASE);
					free(fileContext);
					InterlockedDecrement64(&countOfUsedFiles);
				}
				else {
					fileContext->opType = READ_OP;
					fileContext->overlapped.Offset = fileContext->countOfCopiedBytes;
					fileContext->overlapped.OffsetHigh = (fileContext->countOfCopiedBytes >> 32);
					DWORD rdB;
					if (fileContext->fileSize.QuadPart - fileContext->countOfCopiedBytes > BLOCK_SIZE) {
						rdB = BLOCK_SIZE;
					}
					else {
						rdB = fileContext->fileSize.QuadPart - fileContext->countOfCopiedBytes;
					}
					if (!ReadFile(
						fileContext->hSourceFile,
						fileContext->buf,
						rdB,
						NULL,
						&fileContext->overlapped
					)) {
						if (GetLastError() != ERROR_IO_PENDING) {
							printf("Error: ReadFile exit with error\n");
							return 1;
						}
					}
				}
			}
		}
		else {
			printf("Error: GetQueuedCompletionStatus exit with error\n");
			return 1;
		}
	}
	return 0;
}

BOOL WINAPI Ctrl_CHandler(DWORD ctrlTypeEvent) {
	if (ctrlTypeEvent == CTRL_C_EVENT) {
		ExitProcess(0);
		return TRUE;
	}
	return FALSE;
}

int main(int argc, char* argv[]) {
	if (argc < 3) {
		printf("Error: you must set path to source directory and dest directory\n");
		ExitProcess(-1);
	}

	if (!SetConsoleCtrlHandler(Ctrl_CHandler, TRUE)) {
		printf("Error: SetConsoleCtrlHandler exit with error\n");
		ExitProcess(-1);
	}

	wchar_t sourceDirPath[MAX_PATH];
	MultiByteToWideChar(CP_ACP, 0, argv[1], -1, sourceDirPath, MAX_PATH);

	DWORD attributes = GetFileAttributesW(sourceDirPath);
	if (attributes == INVALID_FILE_ATTRIBUTES) {
		printf("Error: GetFileAttributes exit with error\n");
		ExitProcess(-1);
	}
	if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
		printf("Error: this is not directory\n");
		ExitProcess(-1);
	}

	hSourceDir = CreateFileW(
		sourceDirPath,
		FILE_LIST_DIRECTORY,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		OPEN_EXISTING,
		FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED,
		NULL
	);

	if (hSourceDir == INVALID_HANDLE_VALUE) {
		printf("Error: CreateFile for source dir exit with error\n");
		ExitProcess(-1);
	}

	wchar_t destDirPath[MAX_PATH];
	MultiByteToWideChar(CP_ACP, 0, argv[2], -1, destDirPath, MAX_PATH);

	attributes = GetFileAttributesW(destDirPath);
	if (attributes == INVALID_FILE_ATTRIBUTES) {
		printf("Error: GetFileAttributes exit with error\n");
		ExitProcess(-1);
	}
	if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
		printf("Error: this is not directory\n");
		ExitProcess(-1);
	}

	hDestDir = CreateFileW(
		destDirPath,
		FILE_LIST_DIRECTORY | GENERIC_READ,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		OPEN_EXISTING,
		FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED,
		NULL
	);

	if (hDestDir == INVALID_HANDLE_VALUE) {
		if (!CreateDirectoryW(
			destDirPath,
			NULL
		)) {
			printf("Error: CreateDirectory exit with error\n");
			ExitProcess(-1);
		}

		hDestDir = CreateFileW(
			destDirPath,
			FILE_LIST_DIRECTORY,
			FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
			NULL,
			OPEN_EXISTING,
			FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED,
			NULL
		);

		if (hDestDir == INVALID_HANDLE_VALUE) {
			printf("Error: CreateFile for dest dir exit with error\n");
			ExitProcess(-1);
		}
	}

	hIoPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 3);

	if (hIoPort == NULL) {
		printf("Error: CreateIoCompletionPort exit with error\n");
		ExitProcess(-1);
	}

	threads = (HANDLE*)calloc(3, sizeof(HANDLE));
	if (threads == NULL) {
		printf("Error: calloc exit with error\n");
		ExitProcess(-1);
	}

	for (int i = 0; i < COUNT_OF_THREAD; i++) {
		threads[i] = CreateThread(
			NULL,
			0,
			ThreadFunc,
			hIoPort,
			0,
			NULL
		);

		if (threads[i] == NULL) {
			printf("Error: CreateThread exit with error\n");
			ExitProcess(-1);
		}
	}

	HANDLE hFindFile;
	WIN32_FIND_DATA wfd;

	wchar_t patternToSearch[MAX_PATH];
	swprintf_s(patternToSearch, MAX_PATH, L"%s\\*", sourceDirPath);

	hFindFile = FindFirstFileW(patternToSearch, &wfd);
	if (hFindFile == INVALID_HANDLE_VALUE) {
		printf("Not file found\n");
	}

	do {
		if (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
			continue;
		}
		InterlockedIncrement64(&countOfUsedFiles);
		allFilesSize.LowPart = wfd.nFileSizeLow;
		allFilesSize.HighPart = wfd.nFileSizeHigh;
		allBytesToCopy += allFilesSize.QuadPart;

		wchar_t sourceFilePath[MAX_PATH];
		wchar_t destFilePath[MAX_PATH];
		swprintf_s(sourceFilePath, MAX_PATH, L"%s\\%s", sourceDirPath, wfd.cFileName);
		swprintf_s(destFilePath, MAX_PATH, L"%s\\%s", destDirPath, wfd.cFileName);

		FILE_CONTEXT* fileContext = (FILE_CONTEXT*)calloc(1, sizeof(FILE_CONTEXT));
		if (fileContext == NULL) {
			printf("Error: malloc exit with error\n");
			ExitProcess(-1);
		}
		fileContext->hSourceFile = CreateFileW(
			sourceFilePath,
			GENERIC_READ,
			FILE_SHARE_READ,
			NULL,
			OPEN_EXISTING,
			FILE_FLAG_OVERLAPPED,
			NULL
		);
		if (fileContext->hSourceFile == INVALID_HANDLE_VALUE) {
			printf("Error: CreateFile exit with error\n");
			ExitProcess(-1);
		}

		fileContext->opType = READ_OP;
		fileContext->overlapped.Offset = 0;
		fileContext->overlapped.OffsetHigh = 0;

		if (!GetFileSizeEx(fileContext->hSourceFile, &fileContext->fileSize)) {
			printf("Error: GetFileSizeEx exit with error\n");
			ExitProcess(-1);
		}

		fileContext->hDestFile = CreateFileW(
			destFilePath,
			GENERIC_READ | GENERIC_WRITE,
			FILE_SHARE_READ,
			NULL,
			CREATE_ALWAYS,
			FILE_FLAG_OVERLAPPED,
			NULL
		);
		if (fileContext->hDestFile == INVALID_HANDLE_VALUE) {
			printf("Error: CreateFile exit with error\n");
			ExitProcess(-1);
		}

		fileContext->buf = VirtualAlloc(
			NULL,
			(SIZE_T)BLOCK_SIZE,
			MEM_COMMIT,
			PAGE_READWRITE
		);

		if (fileContext->buf == NULL) {
			printf("Error: VirtualAlloc exit with error\n");
			ExitProcess(-1);
		}

		if (CreateIoCompletionPort(
			fileContext->hSourceFile,
			hIoPort,
			(ULONG_PTR)fileContext,
			0) == NULL) {
			printf("Error: CreateIoCompletionPort for source file exit with error\n");
			ExitProcess(-1);
		}

		if (CreateIoCompletionPort(
			fileContext->hDestFile,
			hIoPort,
			(ULONG_PTR)fileContext,
			0) == NULL) {
			printf("Error: CreateIoCompletionPort for source file exit with error\n");
			ExitProcess(-1);
		}

		DWORD rdB;
		if (fileContext->fileSize.QuadPart > BLOCK_SIZE) {
			rdB = BLOCK_SIZE;
		}
		else {
			rdB = fileContext->fileSize.QuadPart;
		}
		if (!ReadFile(
			fileContext->hSourceFile,
			fileContext->buf,
			rdB,
			NULL,
			&fileContext->overlapped
		)) {
			if (GetLastError() != ERROR_IO_PENDING) {
				printf("Error: ReadFile exit with error %d\n", GetLastError());
				ExitProcess(-1);
			}
		}

	} while (FindNextFileW(hFindFile, &wfd));

	printf("\n\n");
	FindClose(hFindFile);

	while (countOfUsedFiles) {
		if (allBytesToCopy) {
			double curPercent = (double)(allCopiedBytes * 100) / allBytesToCopy;
			int countLoadSym = curPercent / 4;
			printf("Copying: [");
			for (int i = 0; i < countLoadSym; i++) {
				printf("=");
			}
			for (int i = 0; i < 25 - countLoadSym; i++) {
				printf(".");
			}
			printf("] %.2f\n", curPercent);
		}
		Sleep(100);
		system("cls");
	}

	for (int i = 0; i < COUNT_OF_THREAD; i++) {
		PostQueuedCompletionStatus(hIoPort, 0, 0, NULL);
	}
	WaitForMultipleObjects(COUNT_OF_THREAD, threads, TRUE, INFINITE);

	CloseHandle(hIoPort);
	ExitProcess(0);
}