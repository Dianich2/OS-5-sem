#define _XOPEN_SOURCE 700
#include <sys/stat.h>
#include <signal.h>
#include<sys/types.h>
#include<unistd.h>
#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include <time.h>
#include <stdarg.h>
#include<string.h>
#include<sys/sysmacros.h>
#include<dirent.h>

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable : 4996)

static volatile sig_atomic_t termReceived = 0;
static volatile sig_atomic_t intReceived = 0;
static volatile sig_atomic_t usr1Received = 0;
static volatile sig_atomic_t usr2Received = 0;

static void
sigtermHandler(int sig)
{
	termReceived = 1;
}

static void
sigintHandler(int sig)
{
	intReceived = 1;
}

static void
sigusr1Handler(int sig)
{
	usr1Received = 1;
}

static void
sigusr2Handler(int sig)
{
	usr2Received = 1;
}

int main(int argc, char* argv[]) {
	struct sigaction sa;
	sa.sa_handler = sigtermHandler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGTERM, &sa, NULL) == -1) {
		exit(EXIT_FAILURE);
	}

	sa.sa_handler = sigintHandler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGINT, &sa, NULL) == -1) {
		exit(EXIT_FAILURE);
	}

	sa.sa_handler = sigusr1Handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGUSR1, &sa, NULL) == -1) {
		exit(EXIT_FAILURE);
	}

	sa.sa_handler = sigusr2Handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGUSR2, &sa, NULL) == -1) {
		exit(EXIT_FAILURE);
	}

	printf("Program running with PID %d\n\n", getpid());

	while (!termReceived) {
		if (intReceived) {
			intReceived = 0;
			continue;
		}
		if (usr1Received) {
			printf("Received USR1 signal\n");
			usr1Received = 0;
			continue;
		}
		if (usr2Received) {
			printf("Received USR2 signal\n");
			usr2Received = 0;
			continue;
		}
	}
	return 0;
}