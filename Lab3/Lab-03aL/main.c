#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <spawn.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
	if (argc < 2) {
		perror("You must define count of iteration for first process\n");
		exit(1);
	}

	pid_t pi1, pi2;
	pi1 = fork();
	if (pi1 == 0) {
		char* cmd_p[] = { "/mnt/c/OS/Lab3/Lab-03xL/build/Lab-03xL", argv[1], NULL};
		execv(cmd_p[0], cmd_p);
		perror("Execute error\n");
		exit(1);
	}
	else if (pi1 < 0) {
		perror("Error create first child process\n");
		exit(1);
	}

	setenv("ITER_NUM", "100", 1);

	pi2 = fork();
	if (pi2 == 0) {
		char* cmd_p[] = { "/mnt/c/OS/Lab3/Lab-03xL/build/Lab-03xL", NULL };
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
	exit(0);
}
