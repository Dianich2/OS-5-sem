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

int main(int argc, char* argv[]) {
	const char* nameOFSemaphore = "/hsemaphore";

	sem_t* hsemaphore = sem_open(nameOFSemaphore, O_CREAT | O_EXCL, 0644, 1);

	if (hsemaphore == SEM_FAILED) {
		sem_unlink(nameOFSemaphore);
		printf("Error: sem_open exit with error\n");
		exit(EXIT_FAILURE);
	}

	int countOfIteration = 90;

	pid_t pi1;
	pi1 = fork();
	if (pi1 == 0) {
		char* cmd_p[] = { "/mnt/c/OS/Lab6/bufForLab-06bLProc/build/bufForLab-06bLProc", "A", "90", nameOFSemaphore, NULL };
		execv(cmd_p[0], cmd_p);
		perror("Execute error\n");
		exit(1);
	}
	else if (pi1 < 0) {
		perror("Error create first process A\n");
		exit(1);
	}

	pid_t pi2;
	pi2 = fork();
	if (pi2 == 0) {
		char* cmd_p[] = { "/mnt/c/OS/Lab6/bufForLab-06bLProc/build/bufForLab-06bLProc", "B", "90", nameOFSemaphore, NULL };
		execv(cmd_p[0], cmd_p);
		perror("Execute error\n");
		exit(1);
	}
	else if (pi2 < 0) {
		perror("Error create second process B\n");
		exit(1);
	}

	const char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Count of iteration = %d\n", countOfIteration);
	printf("  NAME  -  ¹iteration  - userLetter \n");

	for (int i = 0; i < countOfIteration; i++) {
		if (i == 29) {
			sem_wait(hsemaphore);
		}
		printf("%5s   - %7d     - %5c\n", "main", i + 1, username[i % usernameLength]);
		usleep(100000);
		if (i == 59) {
			sem_post(hsemaphore);
		}
	}
	int code;
	waitpid(pi1, &code, 0);
	waitpid(pi2, &code, 0);

	sem_close(hsemaphore);
	sem_unlink(nameOFSemaphore);

	getchar();
	exit(EXIT_SUCCESS);
}


