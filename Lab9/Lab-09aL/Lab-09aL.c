#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <pthread.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sched.h>
#include <stddef.h>
#include <time.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdatomic.h>
#include <sys/mman.h>


void PrintInfo(char* FileName) {
	printf("========== PrintInfo ==========\n");
	printf("File name: %s\n", FileName);

	struct stat fileStat;
	if (stat(FileName, &fileStat)) {
		printf("Error: stat exit with error\n");
		return;
	}

	printf("File size: %ld b, %.3f kib, %.5f mib\n", fileStat.st_size, (double)fileStat.st_size / 1024, (double)fileStat.st_size / (1024 * 1024));

	printf("File Type: ");
	if (S_ISREG(fileStat.st_mode))  printf("File\n");
	if (S_ISDIR(fileStat.st_mode))  printf("Directory\n");
	if (S_ISLNK(fileStat.st_mode))  printf("Symbolic link\n");
	if (S_ISCHR(fileStat.st_mode))  printf("Symbolic device\n");
	if (S_ISBLK(fileStat.st_mode))  printf("Block device\n");
	if (S_ISFIFO(fileStat.st_mode)) printf("FIFO/pipe\n");
	if (S_ISSOCK(fileStat.st_mode)) printf("Socket\n");

	struct tm* tm_info;
	char tBuf[100];

	tm_info = localtime(&fileStat.st_ctime);
	strftime(tBuf, sizeof(tBuf), "%d/%m/%Y %H:%M", tm_info);
	printf("File creation time: %s\n", tBuf);

	tm_info = localtime(&fileStat.st_atime);
	strftime(tBuf, sizeof(tBuf), "%d/%m/%Y %H:%M", tm_info);
	printf("File last access time: %s\n", tBuf);

	tm_info = localtime(&fileStat.st_mtime);
	strftime(tBuf, sizeof(tBuf), "%d/%m/%Y %H:%M", tm_info);
	printf("File last modify time: %s\n", tBuf);
	return;
}

void PrintText(char* FileName) {

	char* ext = strstr(FileName, ".txt");

	if (ext == NULL) {
		printf("\nFile is not txt\n");
		return;
	}

	int fd;
	fd = open(FileName, O_RDONLY);
	if (fd == -1) {
		printf("Error: open exit with error\n");
		exit(EXIT_FAILURE);
	}

	printf("\n========== PrintText ==========\n\n");
	char buf[2048];
	ssize_t nB;

	while ((nB = read(fd, buf, 2048)) > 0) {
		write(STDOUT_FILENO, buf, nB);
	}
	if (nB == -1) {
		printf("Error: read exit with error\n");
		exit(EXIT_FAILURE);
	}
	printf("\n");
	close(fd);
}

int main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("Error: you must set filename\n");
		exit(EXIT_FAILURE);
	}

	PrintInfo(argv[1]);
	PrintText(argv[1]);

	exit(EXIT_SUCCESS);
}
