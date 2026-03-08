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

int main(int argc, char* argv[]) {
	if (argc < 4) {
		printf("You must set name of process, count of iteration and semaphore name\n");
		exit(EXIT_FAILURE);
	}

	sem_t* hsemaphore = sem_open(argv[3], 0);

	if (hsemaphore == SEM_FAILED) {

		printf("Error: sem_open exit with error\n");
		exit(EXIT_FAILURE);
	}

	int countOfIterations = atoi(argv[2]);
	if (countOfIterations < 1) {
		printf("Error: count of iteration must be positive!\n");
		exit(EXIT_FAILURE);
	}

	const char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Count of iteration = %d\n", countOfIterations);
	printf("  NAME  -  ¹iteration  - userLetter \n");

	for (int i = 0; i < countOfIterations; i++) {
		if (i == 29) {
			sem_wait(hsemaphore);
		}
		printf("%5s   - %7d     - %5c\n", argv[1], i + 1, username[i % usernameLength]);
		usleep(100000);
		if (i == 59) {
			sem_post(hsemaphore);
		}
	}

	sem_close(hsemaphore);
	exit(EXIT_SUCCESS);
}