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

void func() {
	printf("FUNC\n");
}

int globalNoInitVar;
int globalInitVar = 2;

static int globalStaticNoInitVar;
static int globalStaticInitVar = 2;

int main(int argc, char* argv[]) {
	int localNoInitVar;
	int localInitVar = 2;

	static int localStaticNoInitVar;
	static int localStaticInitVar = 2;

	printf("%-30s %-8p\n", "Address func:", &func);

	printf("%-30s %-8p\n", "Address globalNoInitVar:", &globalNoInitVar);
	printf("%-30s %-8p\n", "Address globalInitVar:", &globalInitVar);

	printf("%-30s %-8p\n", "Address globalStaticNoInitVar:", &globalStaticNoInitVar);
	printf("%-30s %-8p\n", "Address globalStaticInitVar:", &globalStaticInitVar);

	printf("%-30s %-8p\n", "Address localNoInitVar:", &localNoInitVar);
	printf("%-30s %-8p\n", "Address localInitVar:", &localInitVar);

	printf("%-30s %-8p\n", "Address localStaticNoInitVar:", &localStaticNoInitVar);
	printf("%-30s %-8p\n", "Address localStaticInitVar:", &localStaticInitVar);

	printf("%-30s %-8p\n", "Address argc:", &argc);
	printf("%-30s %-8p\n", "Address argv:", &argv);
	printf("%-30s %-8p\n", "Address main:", &main);

	getchar();
	exit(EXIT_SUCCESS);
}
