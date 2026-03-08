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

void* Lab_05xL(void* parm) {
  int cur_nice = atoi((char*)parm);
  pid_t processId = getpid();
  pid_t threadId = syscall(SYS_gettid);
  setpriority(PRIO_PROCESS, threadId, cur_nice);
  pthread_t threadId2 = pthread_self();
  int nice;
  unsigned int cpu, node;
  if ((nice = getpriority(PRIO_PROCESS, 0)) == -1) {
    printf("Error: getpriority exit with error!\n");
    exit(EXIT_FAILURE);
  }
  clock_t start, end;
  start = clock();
  for (int i = 0; i < 1000000; i++) {
    if ((i + 1) % 1000 == 0) {
      printf("Current iteration number: %d\n", i + 1);
      printf("Current process PID: %d\n", processId);
      printf("Current thread TID: %d\n", threadId);
      printf("Current thread pthread_self(): %ld\n", threadId2);
      printf("Nice: %d\n", nice);
      getcpu(&cpu, &node);
      printf("Number of processors for current thread: %d\n\n", cpu);
      usleep(200000);
    }
  }
  end = clock();
  printf("Time: %f seconds\n", ((float)end - start) / CLOCKS_PER_SEC);
}

int main(int argc, char* argv[])
{
  if (argc < 4) {
    printf("Error: you must set affinity mask, priority class for first and second child process!\n");
    exit(EXIT_FAILURE);
  }

  printf("Parms:\n");
  printf("Affinity mask: %s\n", argv[1]);
  printf("Priority class for first thread: %s\n", argv[2]);
  printf("Priority class for second thread: %s\n", argv[3]);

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

  if (sched_setaffinity(getpid(), sizeof(affinityMask), &affinityMask) == -1) {
    printf("Error: sched_getaffinity exit with error!\n");
    exit(EXIT_FAILURE);
  }

  pthread_t firstThread;
  if (pthread_create(&firstThread, NULL, Lab_05xL, argv[2]) != 0) {
    printf("Error: pthread_create exit with error!\n");
    return 1;
  }

  pthread_t secondThread;
  if (pthread_create(&secondThread, NULL, Lab_05xL, argv[3]) != 0) {
    printf("Error: pthread_create exit with error!\n");
    return 1;
  }

  int code;

  if (firstThread) {
    pthread_join(firstThread, NULL);
  }

  if (secondThread) {
    pthread_join(secondThread, NULL);
  }

  getchar();
  exit(EXIT_SUCCESS);
}