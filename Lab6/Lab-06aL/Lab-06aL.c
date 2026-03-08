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

typedef struct {
	char* threadName;
	int countOfIterations;
} parms;

pthread_mutex_t hmut;

void* FuncForThread(void* parm) {
	parms* par = (parms*)parm;
	if (par->countOfIterations < 1) {
		printf("Error: count of iteration must be positive\n");
		return 0;
	}

	const char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Count of iteration = %d\n", par->countOfIterations);
	printf("  NAME  -  ¹iteration  - userLetter \n");

	for (int i = 0; i < par->countOfIterations; i++) {
		if (i == 29) {
			pthread_mutex_lock(&hmut);
		}
		printf("%5s   - %7d     - %5c\n", par->threadName, i + 1, username[i % usernameLength]);
		usleep(100000);
		if (i == 59) {
			pthread_mutex_unlock(&hmut);
		}
	}
	return 0;
}

int main(int argc, char* argv[]) {
	pthread_mutex_init(&hmut, NULL);

	pthread_t A;
	parms parms1;
	parms1.threadName = (char*)"A";
	parms1.countOfIterations = 90;

	if (pthread_create(&A, NULL, FuncForThread, &parms1) != 0) {
		printf("Error: pthread_create exit with error for thread A\n");
	}

	pthread_t B;
	parms parms2;
	parms2.threadName = (char*)"B";
	parms2.countOfIterations = 90;

	if (pthread_create(&B, NULL, FuncForThread, &parms2) != 0) {
		printf("Error: pthread_create exit with error for thread B\n");
	}

	parms parms3;
	parms3.threadName = (char*)"main";
	parms3.countOfIterations = 90;
	FuncForThread(&parms3);

	pthread_join(A, NULL);
	pthread_join(B, NULL);

	pthread_mutex_destroy(&hmut);
}