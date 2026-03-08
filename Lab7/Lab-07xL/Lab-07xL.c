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

#define NANOSECOND 1000000000.0
#define TRUE 1
#define FALSE 0

int countOfNums = 0;
struct timespec beginRealTime, endRealTime;

bool isPrime(long long num) {
	if (num <= 1) {
		return FALSE;
	}
	for (int i = 2; i * i <= num; i++) {
		if (num % i == 0) return FALSE;
	}
	return TRUE;
}

void Primes() {
	long long int i = 1;
	while (TRUE) {
		if (isPrime(i)) {
			printf("%lld: %ld    ", ++countOfNums, i);
		}
		i++;
	}
	return;
}

void TimerFunc(int sign) {
	clock_gettime(CLOCK_MONOTONIC, &endRealTime);
	double diffRealTime = (endRealTime.tv_sec - beginRealTime.tv_sec) + (endRealTime.tv_nsec - beginRealTime.tv_nsec) / NANOSECOND;
	printf("\n\nTime: %.3f\n", diffRealTime);
	getchar();
	exit(EXIT_SUCCESS);
}

int main(int argc, char* argv[]) {
	long seconds = atoi(argv[1]);
	signal(SIGALRM, TimerFunc);
	timer_t timerId;
	struct sigevent SE = { 0 };
	SE.sigev_notify = SIGEV_SIGNAL;
	SE.sigev_signo = SIGALRM;

	timer_create(CLOCK_MONOTONIC, &SE, &timerId);

	struct itimerspec ITS = { 0 };
	ITS.it_interval.tv_sec = 0;
	ITS.it_value.tv_sec = seconds;

	timer_settime(timerId, 0, &ITS, NULL);
	clock_gettime(CLOCK_MONOTONIC, &beginRealTime);
	Primes();
	exit(EXIT_SUCCESS);
}
