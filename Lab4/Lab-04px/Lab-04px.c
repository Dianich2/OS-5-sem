#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<pthread.h>
#include<unistd.h>
#include<time.h>
#include <sys/types.h>

void* Lab_04x(void* parm) {
	int count = *(int*)parm;
	if (count < 1) {
		printf("Error: count of iteration must be positive!\n");
		return NULL;
	}

	char* username = "User-661da6e7";
	int usernameLength = strlen(username);
	printf("Count of iterations = %d\n", count);
	printf("  PID  -        TID      -  iteration  - userLetter \n");

	for (int i = 0; i < count; i++) {
		printf(" %5d - %15ld - %7d     - %5c\n", getpid(), pthread_self(), i + 1, username[i % usernameLength]);
		usleep(300000);
	}
	return NULL;
}


int main(int argc, char* argv[]) {

	pthread_t firstThread;
	int firstparm = 50;
	if (pthread_create(&firstThread, NULL, Lab_04x, &firstparm) != 0) {
		printf("Error: pthread_create exit with error!\n");
		return 1;
	}

	int secondparm = 125;
	pthread_t secondThread;
	if (pthread_create(&secondThread, NULL, Lab_04x, &secondparm) != 0) {
		printf("Error: pthread_create exit with error!\n");
		return 1;
	}

	int thirdparm = 100;
	Lab_04x(&thirdparm);

	if (firstThread) {
		pthread_join(firstThread, NULL);
	}

	if (secondThread) {
		pthread_join(secondThread, NULL);
	}
	return 0;
}
