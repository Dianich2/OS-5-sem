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

int main(int argc, char* argv[])
{
  if (argc < 4) {
    printf("Error: you must set affinity mask, priority class for first and second child process!\n");
    exit(EXIT_FAILURE);
  }

  printf("Parms:\n");
  printf("Affinity mask: %s\n", argv[1]);
  printf("Priority class for first process: %s\n", argv[2]);
  printf("Priority class for second process: %s\n", argv[3]);

  cpu_set_t affinityMask;
  CPU_ZERO(&affinityMask);

  int cpuCount = atoi(argv[1]);

  for (int i = 0; i < cpuCount; i++) {
    int cpu;
    do {
      cpu = rand() % 16;
    } while (CPU_ISSET(cpu, &affinityMask));

    CPU_SET(cpu, &affinityMask);
  }

  pid_t firstProcess;
  firstProcess = fork();
  if (firstProcess == 0) {
    nice(atoi(argv[2]));
    if (sched_setaffinity(getpid(), sizeof(affinityMask), &affinityMask) == -1) {
      printf("Error: sched_getaffinity exit with error!\n");
      exit(EXIT_FAILURE);
    }
    execl("/mnt/c/OS/Lab5/Lab-05xL/build/Lab-05xL", NULL);
    printf("Error: execl exit with error!\n");
    exit(EXIT_FAILURE);
  }
  else if (firstProcess < 0) {
    printf("Error: fork exit with error!\n");
    exit(EXIT_FAILURE);
  }

  pid_t secondProcess;
  secondProcess = fork();
  if (secondProcess == 0) {
    nice(atoi(argv[3]));
    if (sched_setaffinity(getpid(), sizeof(affinityMask), &affinityMask) == -1) {
      printf("Error: sched_getaffinity exit with error!\n");
      exit(EXIT_FAILURE);
    }
    execl("/mnt/c/OS/Lab5/Lab-05xL/build/Lab-05xL", NULL);
    printf("Error: execl exit with error!\n");
    exit(EXIT_FAILURE);
  }
  else if (secondProcess < 0) {
    printf("Error: fork exit with error!\n");
    exit(EXIT_FAILURE);
  }

  int code;

  waitpid(firstProcess, &code, 0);
  waitpid(secondProcess, &code, 0);
  getchar();
  exit(EXIT_SUCCESS);
}