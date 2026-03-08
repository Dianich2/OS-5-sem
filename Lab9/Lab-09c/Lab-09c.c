#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <tchar.h>

int main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("Error: you must set path to directory\n");
		ExitProcess(-1);
	}

	wchar_t dirPath[MAX_PATH];
	MultiByteToWideChar(CP_ACP, 0, argv[1], -1, dirPath, MAX_PATH);

	DWORD attributes = GetFileAttributesW(dirPath);
	if (attributes == INVALID_FILE_ATTRIBUTES) {
		printf("Error: GetFileAttributes exit with error\n");
		ExitProcess(-1);
	}

	if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
		printf("Error: this is not directory\n");
		ExitProcess(-1);
	}

	HANDLE hFindFile;
	WIN32_FIND_DATA wfd;

	wchar_t patternToSearch[MAX_PATH];
	swprintf_s(patternToSearch, MAX_PATH, L"%s\\*", dirPath);

	hFindFile = FindFirstFileW(patternToSearch, &wfd);
	if (hFindFile == INVALID_HANDLE_VALUE) {
		printf("Not file found\n");
	}

	do {
		if (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
			wprintf(L"Directory: %s\n", wfd.cFileName);
		}
		else {
			wprintf(L"File: %s\n", wfd.cFileName);
		}
	} while (FindNextFileW(hFindFile, &wfd));

	printf("\n\n");
	FindClose(hFindFile);

	hFindFile = CreateFileW(
		dirPath,
		FILE_LIST_DIRECTORY,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		OPEN_EXISTING,
		FILE_FLAG_BACKUP_SEMANTICS,
		NULL
	);

	if (hFindFile == INVALID_HANDLE_VALUE) {
		printf("Error: CreateFile exit with error\n");
		ExitProcess(-1);
	}

	wchar_t buf[4096];
	DWORD retB;

	while (TRUE) {
		if (ReadDirectoryChangesW(
			hFindFile,
			buf,
			sizeof(buf),
			FALSE,
			FILE_NOTIFY_CHANGE_FILE_NAME |
			FILE_NOTIFY_CHANGE_DIR_NAME |
			FILE_NOTIFY_CHANGE_SIZE |
			FILE_NOTIFY_CHANGE_LAST_WRITE |
			FILE_NOTIFY_CHANGE_ATTRIBUTES |
			FILE_NOTIFY_CHANGE_CREATION |
			FILE_NOTIFY_CHANGE_SECURITY,
			&retB,
			NULL,
			NULL
		)) {
			FILE_NOTIFY_INFORMATION* nI = (FILE_NOTIFY_INFORMATION*)buf;
			do {
				switch (nI->Action) {
				case FILE_ACTION_ADDED:
					wprintf(L"Added: ");
					break;
				case FILE_ACTION_REMOVED:
					wprintf(L"Deleted: ");
					break;
				case FILE_ACTION_MODIFIED:
					wprintf(L"Edited: ");
					break;
				case FILE_ACTION_RENAMED_OLD_NAME:
					wprintf(L"Renamed (old): ");
					break;
				case FILE_ACTION_RENAMED_NEW_NAME:
					wprintf(L"Renamed (new): ");
					break;
				}
				wprintf(L"%.*s\n", (unsigned int)(nI->FileNameLength / sizeof(wchar_t)), nI->FileName);

				if (nI->NextEntryOffset == 0) {
					break;
				}
				nI = nI->NextEntryOffset ? (FILE_NOTIFY_INFORMATION*)((BYTE*)nI + nI->NextEntryOffset) : NULL;
			} while (TRUE);
		}
	}

	CloseHandle(hFindFile);
	ExitProcess(0);
}