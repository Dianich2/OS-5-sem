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

int main(int argc, char* argv[])
{
  pid_t processId = getpid();
  pid_t threadId = syscall(SYS_gettid);
  pthread_t threadId2 = pthread_self();
  int processPriority;
  if ((processPriority = getpriority(PRIO_PROCESS, processId)) == -1) {
    printf("Error: getpriority exit with error!\n");
    exit(EXIT_FAILURE);
  }
  struct sched_param threadParms;
  if (sched_getparam(threadId, &threadParms) != 0) {
    printf("Error: sched_getparam exit with error!\n");
    exit(EXIT_FAILURE);
  }
  printf("Current process PID: %d\n", processId);
  printf("Current thread TID: %d\n", threadId);
  printf("Current thread pthread_self(): %ld\n", threadId2);
  printf("Process priority class: %d\n", processPriority);
  printf("Thread priority class: %d\n", threadParms.sched_priority);
  cpu_set_t affinityMask;
  CPU_ZERO(&affinityMask);
  if (sched_getaffinity(processId, sizeof(affinityMask), &affinityMask) == -1) {
    printf("Error: sched_getaffinity exit with error!\n");
    exit(EXIT_FAILURE);
  }
  printf("Affinity mask: ");
  for (int i = 0; i < CPU_SETSIZE; i++) {
    if (CPU_ISSET_S(i, sizeof(affinityMask), &affinityMask)) {
      printf("%d", 1);
    }
  }
  printf("\n");

  int countOfAvailableProcessorsForProcess = CPU_COUNT(&affinityMask);
  printf("Count of available processors for process: %d\n", countOfAvailableProcessorsForProcess);
  unsigned int cpu, node;
  if (getcpu(&cpu, 0) != 0) {
    printf("Error: getcpu exit with error!\n");
    exit(EXIT_FAILURE);
  }
  printf("Number of processors for current thread: %d\n", cpu);
  exit(EXIT_SUCCESS);
}