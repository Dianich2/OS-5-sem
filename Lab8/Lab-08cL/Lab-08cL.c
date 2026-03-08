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

#define COUNT_OF_BLOCKS 10

int main(int argc, char* argv[]) {
	const size_t BLOCK_SIZE = 512 * 1024;
	void* blocks[COUNT_OF_BLOCKS] = { NULL };

	printf("Start address blocks %-p\n", blocks);
	getchar();

	for (int i = 0; i < COUNT_OF_BLOCKS; i++) {
		blocks[i] = (void*)calloc(1, BLOCK_SIZE);
		if (blocks[i] == NULL) {
			printf("Error: calloc exit with error\n");
			exit(EXIT_FAILURE);
		}
		printf("Calloc for block %d\n", i + 1);
		getchar();
	}
	//////////

	int countNum = BLOCK_SIZE / sizeof(int);

	for (int i = 0; i < COUNT_OF_BLOCKS; i++) {
		int* nums = (int*)blocks[i];
		for (int j = 0; j < countNum; j++) {
			nums[j] = j;
		}
	}

	printf("Nums fill\n");
	getchar();
	//////////

	for (int i = 0; i < COUNT_OF_BLOCKS; i++) {
		free(blocks[i]);
	}

	printf("Free memory\n");
	getchar();
	//////////
	
	exit(EXIT_SUCCESS);
}
