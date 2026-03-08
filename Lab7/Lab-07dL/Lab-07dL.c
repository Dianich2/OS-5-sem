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
#include <stdbool.h>

int main(int argc, char* argv[]) {
	pid_t pi1, pi2;
	char firstTime[] = "60";
	pi1 = fork();
	if (pi1 == 0) {
		char* cmd_p[] = { "/mnt/c/OS/Lab7/Lab-07xL/build/Lab-07xL", firstTime, NULL };
		execv(cmd_p[0], cmd_p);
		perror("Execute error\n");
		exit(1);
	}
	else if (pi1 < 0) {
		perror("Error create first child process\n");
		exit(1);
	}

	char secondTime[] = "120";
	pi2 = fork();
	if (pi2 == 0) {
		char* cmd_p[] = { "/mnt/c/OS/Lab7/Lab-07xL/build/Lab-07xL", secondTime, NULL };
		execv(cmd_p[0], cmd_p);
		perror("Execute error\n");
		exit(1);
	}
	else if (pi2 < 0) {
		perror("Error create second child process\n");
		exit(1);
	}

	int cod;

	waitpid(pi1, &cod, 0);
	printf("Process %d exit with code %d\n", pi1, WEXITSTATUS(cod));
	waitpid(pi2, &cod, 0);
	printf("Process %d exit with code %d\n", pi2, WEXITSTATUS(cod));
	exit(EXIT_SUCCESS);
}
