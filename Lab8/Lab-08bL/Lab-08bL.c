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

#define COUNT_OF_PAGE 256

int main(int argc, char* argv[]) {
	long long int pageSize = sysconf(_SC_PAGESIZE);

	size_t halfPartSize = COUNT_OF_PAGE / 2 * pageSize;
	size_t allSize = COUNT_OF_PAGE * pageSize;
	void* baseAddress = mmap(
		NULL,
		allSize,
		PROT_NONE,
		MAP_ANONYMOUS | MAP_PRIVATE,
		-1,
		0
	);

	if (baseAddress == MAP_FAILED) {
		printf("Error: mmap exit with error\n");
		exit(EXIT_FAILURE);
	}

	printf("%-15s %-16p", "BaseAddress:", baseAddress);
	getchar();

	void* secondPartAddress = (char*)baseAddress + halfPartSize;
	if (mprotect(secondPartAddress, halfPartSize, PROT_READ | PROT_WRITE) == -1) {
		printf("Error: mprotect with exit with error\n");
		munmap(baseAddress, allSize);
		exit(EXIT_FAILURE);
	}

	printf("%-15s %-16p", "secondPartAddress:", secondPartAddress);
	getchar();

	int* nums = (int*)secondPartAddress;
	int numCount = halfPartSize / sizeof(int);

	for (int i = 0; i < numCount; i++) {
		nums[i] = i;
	}

	printf("Nums fill");
	getchar();
	//////////

	if (mprotect(secondPartAddress, halfPartSize, PROT_READ)) {
		printf("Error: mprotect with exit with error\n");
		munmap(baseAddress, allSize);
		exit(EXIT_FAILURE);
	}

	printf("Change protect attribute");
	getchar();
	//////////

	if (munmap(secondPartAddress, halfPartSize) == -1) {
		printf("Error: munmap exit with error\n");
		exit(EXIT_FAILURE);
	}

	printf("Release physical memory");
	getchar();
	//////////
	if (munmap(baseAddress, allSize) == -1) {
		printf("Error: munmap exit with error\n");
		exit(EXIT_FAILURE);
	}

	printf("Release virtual memory");
	getchar();

	exit(EXIT_SUCCESS);
}
