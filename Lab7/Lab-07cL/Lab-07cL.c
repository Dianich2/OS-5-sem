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

#define NANOSECOND 1000000000.0
#define TRUE 1
#define COUNT_OF_OUTPUT 5

volatile unsigned long long iterCount = 0;
short countOutput = 0;

void TimerFunc(int sign) {
	printf("%lld\n", iterCount);
	countOutput++;
	if (countOutput == COUNT_OF_OUTPUT) {
		exit(EXIT_SUCCESS);
	}
}

int main(int argc, char* argv[]) {
	signal(SIGALRM, TimerFunc);
	timer_t timerId;
	struct sigevent SE = { 0 };
	SE.sigev_notify = SIGEV_SIGNAL;
	SE.sigev_signo = SIGALRM;

	timer_create(CLOCK_MONOTONIC, &SE, &timerId);

	struct itimerspec ITS = { 0 };
	ITS.it_interval.tv_sec = 3;
	ITS.it_value.tv_sec = 3;

	timer_settime(timerId, 0, &ITS, NULL);

	while (TRUE) {
		iterCount++;
	}

	exit(EXIT_SUCCESS);
}
