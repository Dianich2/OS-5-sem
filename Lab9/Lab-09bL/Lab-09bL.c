#include<unistd.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<fcntl.h>
#include<sys/stat.h>
#include <time.h>
#include<sys/types.h>
#include<sys/sysmacros.h>
#define BUF_SIZE 1024
#define TRUE 1
#define FALSE 0

int fd = -1;
char* buf = NULL;
char* newRow = NULL;
char* filePath = NULL;
int pos = 0;

void OpenFile_(char* filePath) {
	fd = open(filePath, O_RDWR);

	if (fd == -1) {
		printf("Error: open exit with error\n");
		return;
	}

	buf = (char*)malloc(5000);
	newRow = (char*)malloc(220);

	printf("Open exit with success\n");
}

void AddRow(char* row, int pos) {

	if (fd == -1) {
		printf("Error: invalid descriptor\n");
		return;
	}

	if (row == NULL) {
		printf("Error: newRow is NULL\n");
		return;
	}

	if (pos < -1) {
		printf("Error: pos must be greater than -1\n");
		return;
	}

	struct stat fst;

	if (stat(filePath, &fst) < 0) {
		printf("Error: stat exit with error\n");
		exit(EXIT_FAILURE);
	}

	if (fst.st_size == -1) {
		printf("Error: failed to get file size\n");
		return;
	}

	if (pos == 0) {
		lseek(fd, 0, SEEK_SET);
		read(fd, buf, fst.st_size);
		lseek(fd, 0, SEEK_SET);
		write(fd, row, strlen(row));
		write(fd, "\n", 1);
		write(fd, buf, fst.st_size);
		printf("Row add successful\n");
		return;
	}

	if (pos == -1) {
		write(fd, row, strlen(row));
		write(fd, "\n", 1);
		printf("Row add successful\n");
		return;
	}

	int curLine = 1;
	lseek(fd, 0, SEEK_SET);
	off_t posForStart = 0;
	char curChar;

	while (curLine < pos && posForStart < fst.st_size) {
		read(fd, &curChar, 1);
		if (curChar == '\n') {
			curLine++;
		}
		posForStart++;
	}

	if (curLine != pos) {
		printf("Error: pos out of range\n");
		return;
	}

	lseek(fd, posForStart, SEEK_SET);
	read(fd, buf, fst.st_size - posForStart);

	lseek(fd, posForStart, SEEK_SET);
	write(fd, row, strlen(row));
	write(fd, "\n", 1);
	write(fd, buf, fst.st_size - posForStart);

	printf("Row add successful\n");
	return;
}

void RemRow(int pos) {
	if (fd == -1) {
		printf("Error: invalid descriptor\n");
		return;
	}

	if (pos < -1) {
		printf("Error: pos must be greater than -1\n");
		return;
	}

	struct stat fst;

	if (stat(filePath, &fst) < 0) {
		printf("Error: stat exit with error\n");
		exit(EXIT_FAILURE);
	}

	if (fst.st_size == -1) {
		printf("Error: failed to get file size\n");
		return;
	}

	lseek(fd, 0, SEEK_SET);
	read(fd, buf, fst.st_size);

	int curLine = 1;
	off_t posForStart = 0, posForEnd = 0, curPosStart = 0;
	int isFound = FALSE;

	if (pos == 0) {
		while (posForEnd < fst.st_size && buf[posForEnd] != '\n') {
			posForEnd++;
		}
		if (posForEnd < fst.st_size) {
			posForEnd++;
		}
		isFound = TRUE;
	}
	else if (pos == -1) {
		posForStart = fst.st_size - 2;
		while (posForStart > 0 && buf[posForStart] != '\n') {
			posForStart--;
		}
		if (buf[posForStart] == '\n') {
			posForStart++;
		}
		posForEnd = fst.st_size;
		isFound = 1;
	}
	else {
		for (posForStart = 0; posForStart < fst.st_size; posForStart++) {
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


	off_t sizeForRec = fst.st_size - posForEnd;
	if (pos != -1 && pos != 0) {
		memmove(buf + curPosStart, buf + posForEnd, sizeForRec);
		lseek(fd, 0, SEEK_SET);
		write(fd, buf, fst.st_size - (posForEnd - curPosStart));
		ftruncate(fd, fst.st_size - (posForEnd - curPosStart));
	}
	else {
		memmove(buf + posForStart, buf + posForEnd, sizeForRec);
		lseek(fd, 0, SEEK_SET);
		write(fd, buf, fst.st_size - (posForEnd - posForStart));
		ftruncate(fd, fst.st_size - (posForEnd - posForStart));
	}

	printf("Row remove successful\n");
	return;
}

void PrintRow(int pos) {
	if (fd == -1) {
		printf("Error: invalid descriptor\n");
		return;
	}

	if (pos < -1) {
		printf("Error: pos must be greater than -1\n");
		return;
	}

	struct stat fst;

	if (stat(filePath, &fst) < 0) {
		printf("Error: stat exit with error\n");
		exit(EXIT_FAILURE);
	}

	if (fst.st_size == -1) {
		printf("Error: failed to get file size\n");
		return;
	}

	lseek(fd, 0, SEEK_SET);
	read(fd, buf, fst.st_size);
	buf[fst.st_size] = '\0';

	int curLine = 1;

	off_t posForStart = 0, posForEnd = 0;
	int isFound = 0;

	if (pos == 0) {
		while (buf[posForEnd] != '\n' && posForEnd < fst.st_size) {
			posForEnd++;
		}
		if (posForEnd >= 0) {
			strncpy(newRow, buf, posForEnd);
			newRow[posForEnd] = '\0';
			printf("%s\n", newRow);
		}
		else {
			printf("File is empty\n");
		}
		return;
	}

	if (pos == -1) {
		posForStart = fst.st_size - 2;
		while (buf[posForStart] != '\n' && posForStart > 0) {
			posForStart--;
		}
		if (buf[posForStart] == '\n') {
			posForStart++;
		}


		if (fst.st_size - posForStart > 0) {
			strncpy(newRow, buf + posForStart, fst.st_size - posForStart);
			newRow[fst.st_size - posForStart] = '\0';
			printf("%s\n", newRow);
			return;
		}
		else {
			printf("Error\n");
		}
		return;
	}

	off_t curPosStart = 0;

	for (posForStart = 0; posForStart < fst.st_size; posForStart++) {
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

	off_t lineLength = posForEnd - curPosStart;
	strncpy(newRow, buf + curPosStart, lineLength);
	newRow[lineLength] = '\0';
	printf("%s\n", newRow);
	return;
}

void PrintRows() {

	if (fd == -1) {
		printf("Error: invalid descriptor\n");
		return;
	}

	lseek(fd, 0, SEEK_SET);
	ssize_t nB;

	while ((nB = read(fd, buf, BUF_SIZE)) > 0) {
		write(STDOUT_FILENO, buf, nB);
	}
	if (nB == -1) {
		printf("Error: read exit with error\n");
		exit(EXIT_FAILURE);
	}

	printf("\n");
	return;
}

void CloseFile() {

	if (fd == -1) {
		printf("Error: invalid descriptor\n");
		return;
	}

	close(fd);
	fd = -1;

	if (buf) {
		free(buf);
	}
	if (newRow) {
		free(newRow);
	}
	printf("File successfully closed\n");
}

int main() {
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
	return 0;
}