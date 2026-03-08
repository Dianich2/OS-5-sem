#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

HANDLE hFile = INVALID_HANDLE_VALUE;
char* filePath = NULL;
char* newRow;
int pos;
char* buf;

void OpenFile_(LPSTR FileName) {
	if (hFile != INVALID_HANDLE_VALUE) {
		CloseHandle(hFile);
		hFile = INVALID_HANDLE_VALUE;
	}

	hFile = CreateFileA(
		FileName,
		GENERIC_READ | GENERIC_WRITE,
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

	newRow = (char*)malloc(220);
	buf = (char*)malloc(5000);

	printf("OpenFile exit with success\n");
}

void AddRow(char* newRow, int pos) {
	if (hFile == INVALID_HANDLE_VALUE) {
		printf("Error: invalid handle\n");
		return;
	}

	if (newRow == NULL) {
		printf("Error: newRow is NULL\n");
		return;
	}

	if (pos < -1) {
		printf("Error: pos must be greater than -1\n");
		return;
	}

	LARGE_INTEGER fileSize;
	if (!GetFileSizeEx(hFile, &fileSize)) {
		printf("Error: GetFileSizeEx exit with error\n");
		return;
	}

	DWORD rdB, wrB;
	if (pos == 0) {
		SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
		if (!ReadFile(
			hFile,
			buf,
			fileSize.QuadPart,
			&rdB,
			NULL
		)) {
			printf("Error: ReadFile exit with error\n");
			return;
		}

		SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
		if (!WriteFile(
			hFile,
			newRow,
			strlen(newRow),
			&wrB,
			NULL
		)) {
			printf("Error: WriteFile exit with error\n");
			return;
		}

		if (!WriteFile(
			hFile,
			"\n",
			1,
			&wrB,
			NULL
		)) {
			printf("Error: WriteFile exit with error\n");
			return;
		}


		if (!WriteFile(
			hFile,
			buf,
			fileSize.QuadPart,
			&wrB,
			NULL
		)) {
			printf("Error: WriteFile exit with error\n");
			return;
		}

		printf("Row add successfully\n");
		return;
	}

	if (pos == -1) {
		if (fileSize.QuadPart > 0) {
			char lastChar;
			SetFilePointer(hFile, -1, NULL, FILE_END);
			if (!ReadFile(
				hFile,
				&lastChar,
				1,
				&rdB,
				NULL
			)) {
				printf("Error: ReadFile exit with error\n");
				return;
			}
			if (lastChar != '\n') {
				SetFilePointer(hFile, 0, NULL, FILE_END);
				if (!WriteFile(hFile,
					"\n",
					1,
					&wrB,
					NULL)) {
					fprintf(stderr, "Error: WriteFile exit with error\n");
					return;
				}
			}
		}
		if (!WriteFile(
			hFile,
			newRow,
			strlen(newRow),
			&wrB,
			NULL
		)) {
			printf("Error: WriteFile exit with error\n");
			return;
		}

		if (!WriteFile(
			hFile,
			"\n",
			1,
			&wrB,
			NULL
		)) {
			printf("Error: WriteFile exit with error\n");
			return;
		}

		printf("Row add successfully\n");
		return;
	}

	int curLine = 1;
	DWORD posForStart = 0;
	char curChar;
	SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
	while (curLine < pos && posForStart < fileSize.QuadPart) {
		if (!ReadFile(
			hFile,
			&curChar,
			1,
			&rdB,
			NULL
		)) {
			printf("Error: ReadFile exit with error\n");
			return;
		}
		if (curChar == '\n') {
			curLine++;
		}
		posForStart++;
	}

	if (curLine < pos) {
		printf("Error: pos out of range\n");
		return;
	}

	SetFilePointer(hFile, posForStart, NULL, FILE_BEGIN);
	if (!ReadFile(hFile,
		buf,
		fileSize.QuadPart - posForStart,
		&rdB,
		NULL)) {
		printf("Error: ReadFile exit with error\n");
		return;
	}

	SetFilePointer(hFile, posForStart, NULL, FILE_BEGIN);
	if (!WriteFile(hFile,
		newRow,
		strlen(newRow),
		&wrB,
		NULL)) {
		printf("Error: WriteFile exit with error\n");
		return;
	}
	if (!WriteFile(hFile,
		"\n",
		1,
		&wrB,
		NULL)) {
		printf("Error: WriteFile exit with error\n");
		return;
	}
	if (!WriteFile(hFile,
		buf,
		rdB,
		&wrB,
		NULL)) {
		printf("Error: WriteFile exit with error\n");
		return;
	}
	printf("Row add successful\n");
}

void RemRow(int pos) {
	if (hFile == INVALID_HANDLE_VALUE) {
		printf("Error: invalid handle\n");
		return;
	}

	if (pos < -1) {
		printf("Error: pos must be greater than -1\n");
		return;
	}

	LARGE_INTEGER fileSize;
	if (!GetFileSizeEx(hFile, &fileSize)) {
		printf("Error: GetFileSizeEx exit with error\n");
		return;
	}

	DWORD rdB, wrB;
	SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
	if (!ReadFile(hFile,
		buf,
		fileSize.QuadPart,
		&rdB,
		NULL)) {
		printf("Error: ReadFile exit with error\n");
		return;
	}

	int curLine = 1;
	DWORD posForStart = 0, posForEnd = 0, curPosStart = 0;
	BOOL isFound = FALSE;

	if (pos == 0) {
		while (posForEnd < fileSize.QuadPart && buf[posForEnd] != '\n') {
			posForEnd++;
		}
		if (posForEnd < fileSize.QuadPart) {
			posForEnd++;
		}
		isFound = TRUE;
	}
	else if (pos == -1) {
		posForStart = fileSize.QuadPart - 2;
		while (posForStart > 0 && buf[posForStart] != '\n') {
			posForStart--;
		}
		if (buf[posForStart] == '\n') {
			posForStart++;
		}
		posForEnd = fileSize.QuadPart;
		isFound = TRUE;
	}
	else {
		for (posForStart = 0; posForStart < fileSize.QuadPart; posForStart++) {
			if (buf[posForStart] == '\n') {
				if (curLine == pos) {
					posForEnd = posForStart + 1;
					isFound = TRUE;
					break;
				}
				curLine++;
				posForStart++;
				curPosStart = posForStart;
			}
		}
	}

	if (!isFound) {
		printf("Error: row is not found\n");
		return;
	}

	DWORD sizeForRec = fileSize.QuadPart - posForEnd;
	if (pos != -1 && pos != 0) {
		memmove(buf + curPosStart, buf + posForEnd, sizeForRec);
		SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
		if (!WriteFile(hFile,
			buf,
			fileSize.QuadPart - (posForEnd - curPosStart),
			&wrB,
			NULL)) {
			printf("Error: WriteFile exit with error\n");
			return;
		}

	}
	else {
		memmove(buf + posForStart, buf + posForEnd, sizeForRec);
		SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
		if (!WriteFile(hFile,
			buf,
			fileSize.QuadPart - (posForEnd - posForStart),
			&wrB,
			NULL)) {
			printf("Error: WriteFile exit with error\n");
			return;
		}
	}

	SetEndOfFile(hFile);
	printf("Row remove successful\n");
	return;
}

void PrintRow(int pos) {
	if (hFile == INVALID_HANDLE_VALUE) {
		printf("Error: invalid handle\n");
		return;
	}

	if (pos < -1) {
		printf("Error: pos must be greater than -1\n");
		return;
	}

	LARGE_INTEGER fileSize;
	if (!GetFileSizeEx(hFile, &fileSize)) {
		printf("Error: GetFileSizeEx exit with error\n");
		return;
	}

	DWORD rdB, wrB;
	SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
	if (!ReadFile(hFile,
		buf,
		fileSize.QuadPart,
		&rdB,
		NULL)) {
		printf("Error: ReadFile exit with error\n");
		return;
	}

	int curLine = 1;
	DWORD posForStart = 0, posForEnd = 0, curPosStart = 0;
	BOOL isFound = FALSE;

	if (pos == 0) {
		while (buf[posForEnd] != '\n' && posForEnd < fileSize.QuadPart) {
			posForEnd++;
		}
		if (posForEnd >= 0) {
			strncpy_s(newRow, posForEnd + 1, buf, posForEnd);
			newRow[posForEnd] = '\0';
			printf("%s\n", newRow);
		}
		else {
			printf("File is empty\n");
		}
		return;
	}

	if (pos == -1) {
		posForStart = fileSize.QuadPart - 2;
		while (buf[posForStart] != '\n' && posForStart > 0) {
			posForStart--;
		}

		if (buf[posForStart] == '\n') {
			posForStart++;
		}

		if (fileSize.QuadPart - posForStart > 0) {
			strncpy_s(newRow, fileSize.QuadPart - posForStart + 1, buf + posForStart, fileSize.QuadPart - posForStart);
			newRow[fileSize.QuadPart - posForStart] = '\0';
			printf("%s\n", newRow);
			return;
		}
		else {
			printf("Error\n");
		}
		return;
	}

	for (posForStart = 0; posForStart < fileSize.QuadPart; posForStart++) {
		if (buf[posForStart] == '\n') {
			if (curLine == pos) {
				posForEnd = posForStart;
				isFound = TRUE;
				break;
			}
			curLine++;
			posForStart++;
			curPosStart = posForStart;
		}
	}

	if (!isFound) {
		printf("Error: row is not found\n");
		return;
	}

	DWORD lineLength = posForEnd - curPosStart;
	strncpy_s(newRow, lineLength + 1, buf + curPosStart, lineLength);
	newRow[lineLength] = '\0';
	printf("%s\n", newRow);
	return;
}

void PrintRows() {
	if (hFile == INVALID_HANDLE_VALUE) {
		printf("Error: invalid handle\n");
		return;
	}

	SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
	while (TRUE)
	{
		DWORD rdB;
		char ch;

		if (!ReadFile(
			hFile,
			&ch,
			sizeof(ch),
			&rdB,
			NULL
		))
		{
			printf("Error: ReadFile exit with error\n");
			return;
		}
		if (rdB == 0)
			break;
		else
			printf("%c", ch);
	}
	printf("\n");
	return;
}

void CloseFile() {
	if (hFile == INVALID_HANDLE_VALUE) {
		printf("Error: invalid handle\n");
		return;
	}

	CloseHandle(hFile);
	hFile = INVALID_HANDLE_VALUE;

	if (buf) {
		free(buf);
	}
	if (newRow) {
		free(newRow);
	}
	printf("File successfully closed\n");
}

int main(int argc, char* argv[]) {
	char choice;
	while (TRUE) {
		printf("Please, choice executable operation:\n");
		printf("1.Open file\n");
		printf("2.Insert row\n");
		printf("3.Delete row\n");
		printf("4.Output row\n");
		printf("5.Output file\n");
		printf("6.Close file\n");
		printf("0.Exit\n");
		scanf(" %c", &choice);
		switch (choice) {
		case '1': {
			filePath = (char*)malloc(120);
			printf("Please, input path to file:\n");
			scanf("%s", filePath);
			OpenFile_(filePath);
			break;
		}
		case '2': {
			printf("Please, input new row\n");
			scanf("%s", newRow);
			printf("Please, input pos\n");
			scanf("%d", &pos);
			AddRow(newRow, pos);
			break;
		}
		case '3': {
			printf("Please, input pos\n");
			scanf("%d", &pos);
			RemRow(pos);
			break;
		}
		case '4': {
			printf("Please, input pos\n");
			scanf("%d", &pos);
			PrintRow(pos);
			break;
		}
		case '5': {
			PrintRows();
			break;
		}
		case '6': {
			CloseFile();
			break;
		}
		case '0': {
			break;
		}
		default: {
			printf("Invalid parm\nTry again\n\n");
		}
		}
		if (choice == '0') {
			break;
		}
	}

	ExitProcess(0);
}