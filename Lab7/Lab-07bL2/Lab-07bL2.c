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
#define COUNT_OF_OUTPUT 3

#define FIVE_SECONDS 5.0
#define TEN_SECONDS 10.0
#define FIFTEEN_SECONDS 15.0

volatile unsigned long long iterCount = 0;
short countOutput = 0;
struct timespec beginRealTime, endRealTime;
struct timespec beginProcTime, endProcTime;
bool isFive = FALSE, isTen = FALSE;


int main(int argc, char* argv[]) {
	clock_gettime(CLOCK_REALTIME, &beginRealTime);
	clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &beginProcTime);

	while (TRUE) {
		iterCount++;
		clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &endProcTime);
		double diffProcTime = (endProcTime.tv_sec - beginProcTime.tv_sec) + (endProcTime.tv_nsec - beginProcTime.tv_nsec) / NANOSECOND;
		if (!isFive && diffProcTime >= FIVE_SECONDS) {
			printf("%lld\n", iterCount);
			isFive = TRUE;
		}

		if (!isTen && diffProcTime >= TEN_SECONDS) {
			printf("%lld\n", iterCount);
			isTen = TRUE;
		}

		if (diffProcTime >= FIFTEEN_SECONDS) {
			printf("%lld\n", iterCount);
			clock_gettime(CLOCK_REALTIME, &endRealTime);
			double diffRealTime = (endRealTime.tv_sec - beginRealTime.tv_sec) + (endRealTime.tv_nsec - beginRealTime.tv_nsec) / NANOSECOND;
			printf("RealTime: %.3f\n", diffRealTime);
			exit(EXIT_SUCCESS);
		}
	}

	exit(EXIT_SUCCESS);
}
