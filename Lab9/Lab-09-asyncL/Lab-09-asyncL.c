#include<unistd.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<fcntl.h>
#include<sys/stat.h>
#include <time.h>
#include<sys/types.h>
#include<sys/sysmacros.h>
#include<dirent.h>
#include <sys/inotify.h>
#include <aio.h>
#include <stdatomic.h>
#include <sys/mman.h>
#include <signal.h>
#include <errno.h>

#define TRUE 1
#define BLOCK_SIZE 1024 * 64
#define READ_OP 0
#define WRITE_OP 1
#define COUNT_OF_THREAD 3
#define MAX_PATH 260

atomic_long allCopiedBytes = 0;
atomic_long allBytesToCopy = 0;
atomic_int countOfUsedFiles = 0;


typedef struct FILE_CONTEXT {
	struct aiocb cb;
	long long countOfCopiedBytes;
	long long fileSize;
	int opType;
	int hSourceFile;
	int hDestFile;
	void* buf;
	int finished;
} FILE_CONTEXT;

void handler(FILE_CONTEXT* fileContext) {
	int error_status = aio_error(&fileContext->cb);
	if (error_status == EINPROGRESS) {
		return;
	}

	long long getB = aio_return(&fileContext->cb);

	if (getB <= 0 && fileContext->fileSize > 0) {
		fileContext->finished = 1;
		atomic_fetch_sub(&countOfUsedFiles, 1);
		return;
	}

	if (fileContext->opType == READ_OP) {
		fileContext->opType = WRITE_OP;
		fileContext->cb.aio_fildes = fileContext->hDestFile;
		fileContext->cb.aio_nbytes = getB;

		if (aio_write(&fileContext->cb) == -1) {
			printf("Error:aio_write exit with error\n");
			fileContext->finished = 1;
			atomic_fetch_sub(&countOfUsedFiles, 1);
		}
	}
	else {
		atomic_fetch_add(&allCopiedBytes, getB);
		fileContext->countOfCopiedBytes += getB;
		if (fileContext->countOfCopiedBytes >= fileContext->fileSize) {
			close(fileContext->hSourceFile);
			close(fileContext->hDestFile);
			munmap(fileContext->buf, BLOCK_SIZE);
			fileContext->finished = 1;
			atomic_fetch_sub(&countOfUsedFiles, 1);
		}
		else {
			fileContext->opType = READ_OP;
			fileContext->cb.aio_fildes = fileContext->hSourceFile;
			fileContext->cb.aio_offset = fileContext->countOfCopiedBytes;

			long long ost = fileContext->fileSize - fileContext->countOfCopiedBytes;
			if (ost > BLOCK_SIZE) {
				fileContext->cb.aio_nbytes = BLOCK_SIZE;
			}
			else {
				fileContext->cb.aio_nbytes = ost;
			}

			if (aio_read(&fileContext->cb) == -1) {
				printf("Error:aio_read exit with error\n");
				fileContext->finished = 1;
				atomic_fetch_sub(&countOfUsedFiles, 1);
			}
		}
	}
}

int main(int argc, char* argv[]) {
	if (argc < 3) {
		printf("Error: you must set path to source directory and dest directory\n");
		exit(EXIT_FAILURE);
	}

	DIR* sourceDir = opendir(argv[1]);
	if (!sourceDir) {
		printf("Error: opendir exit with error\n");
		exit(EXIT_FAILURE);
	}
	struct dirent* dr;

	FILE_CONTEXT* fileContexts[50];
	int countOfFileContexts = 0;

	while ((dr = readdir(sourceDir)) != NULL) {
		if (strcmp(dr->d_name, ".") == 0 || strcmp(dr->d_name, "..") == 0) {
			continue;
		}

		char sourceFilePath[MAX_PATH];
		sprintf(sourceFilePath, "%s/%s", argv[1], dr->d_name);

		char destFilePath[MAX_PATH];
		sprintf(destFilePath, "%s/%s", argv[2], dr->d_name);

		int hSourceFile = open(sourceFilePath, O_RDONLY);
		if (hSourceFile == -1) {
			printf("Error: open for source file exit with error\n");
			exit(EXIT_FAILURE);
		}

		int hDestFile = open(destFilePath, O_RDWR | O_CREAT | O_TRUNC, 0666);
		if (hDestFile == -1) {
			printf("Error: open for dest file exit with error\n");
			exit(EXIT_FAILURE);
		}

		struct stat fileStat;
		if (fstat(hSourceFile, &fileStat)) {
			printf("Error: fstat exit with error\n");
			exit(EXIT_FAILURE);
		}

		FILE_CONTEXT* fileContext = (FILE_CONTEXT*)calloc(1, sizeof(FILE_CONTEXT));
		fileContext->hSourceFile = hSourceFile;
		fileContext->hDestFile = hDestFile;
		fileContext->fileSize = fileStat.st_size;
		fileContext->opType = READ_OP;
		fileContext->buf = mmap(NULL, BLOCK_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
		fileContext->finished = 0;

		fileContext->cb.aio_fildes = hSourceFile;
		fileContext->cb.aio_buf = fileContext->buf;
		fileContext->cb.aio_offset = 0;
		if (fileStat.st_size > BLOCK_SIZE) {
			fileContext->cb.aio_nbytes = BLOCK_SIZE;
		}
		else {
			fileContext->cb.aio_nbytes = fileStat.st_size;
		}

		atomic_fetch_add(&allBytesToCopy, fileStat.st_size);
		atomic_fetch_add(&countOfUsedFiles, 1);

		if (aio_read(&fileContext->cb) == -1) {
			printf("Error: aio_read exit with error\n");
			free(fileContext);
			exit(EXIT_FAILURE);
		}

		fileContexts[countOfFileContexts++] = fileContext;
	}
	closedir(sourceDir);

	while (countOfUsedFiles) {
		for (int i = 0; i < countOfFileContexts; i++) {
			if (fileContexts[i] != NULL && !fileContexts[i]->finished) {
				if (aio_error(&fileContexts[i]->cb) != EINPROGRESS) {
					handler(fileContexts[i]);
				}
			}
		}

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
			fflush(stdout);
		}
		usleep(100000);
		system("clear");
	}

	exit(EXIT_SUCCESS);
}