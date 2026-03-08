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


int main(int argc, char* argv[]) {
	time_t worldTime = time(NULL);;

	struct tm worldTimeTM;
	struct tm localTimeTM;

	gmtime_r(&worldTime, &worldTimeTM);
	localtime_r(&worldTime, &localTimeTM);

	char strWorldTime[100];
	strftime(strWorldTime, sizeof(strWorldTime), "%Y-%m-%dT%H:%M:%S", &worldTimeTM);

	char strLocalTime[100];
	strftime(strLocalTime, sizeof(strLocalTime), "%Y-%m-%dT%H:%M:%S", &localTimeTM);

	printf("SYSTEMTIME: %s\n", strWorldTime);
	printf("LOCALTIME: %s\n", strLocalTime);

	long diffTime = difftime(mktime(&localTimeTM), mktime(&worldTimeTM));
	
	diffTime /= 3600;

	printf("Time zone: +%02ld\n", diffTime);

	printf("Format datetime: %s+%02ld\n", strLocalTime, diffTime);

	exit(EXIT_SUCCESS);
}
