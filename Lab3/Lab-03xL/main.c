#include<stdio.h>
#include<stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char* argv[]) {
	int kol = -1;

	if (argc < 2) {
		char* buf = getenv("ITER_NUM");
		if (buf != NULL) {
			kol = atoi(buf);
		}
		else {
			perror("Error: you does not set count of iteration\n");
			exit(1);
		}
	}
	else {
		kol = atoi(argv[1]);
	}

	if (kol < 0) {
		perror("Error: count won\'t be negative\n");
		exit(1);
	}

	printf("Count of iteration = %d\n", kol);

	for (int i = 0; i < kol; i++) {
		printf("Number of current iteration = %d\n", i + 1);
		printf("PID process = %d\n", getpid());
		usleep(500 * 1000);
	}

	exit(0);
}
