#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<pthread.h>
#include<unistd.h>
#include <sys/times.h>
#include <time.h>

_Bool isPrime(int num) {
	if (num <= 1) {
		return 0;
	}
	for (int i = 2; i * i <= num; i++) {
		if (num % i == 0) return 0;
	}
	return 1;
}

int globS = 0;
int* globAr = NULL;
pthread_once_t key = PTHREAD_ONCE_INIT;
pthread_key_t indexForTls;

void createNewKey() {
	pthread_key_create(&indexForTls, NULL);
}

void* L4Thread(void* lpParms) {
	int* parms = (int*)lpParms;
	int lower = *(parms);
	int upper = *(parms + 1);


	pthread_once(&key, createNewKey);

	int* bufInTLS = (int*)malloc((upper - lower + 1) * sizeof(int));

	pthread_setspecific(indexForTls, bufInTLS);

	int col = 0;
	for (int i = lower; i <= upper; i++) {
		if (isPrime(i)) {
			bufInTLS[col++] = i;
		}
	}

	int* bufFromTLS = (int*)pthread_getspecific(indexForTls);

	for (int i = 0; i < col; i++) {
		globAr[globS++] = bufFromTLS[i];
	}

	pthread_setspecific(indexForTls, NULL);
	free(bufInTLS);
	free(parms);
	return 0;
}

int forCompare(const void* a, const void* b) {
	return (*(const int*)a - *(const int*)b);
}

int main(int argc, char* argv[]) {
	if (argc < 4) {
		perror("We must set count of thread and lower and upper bound\n");
		exit(EXIT_FAILURE);
	}

	int countOfThreads = atoi(argv[1]);
	int lower = atoi(argv[2]);
	int upper = atoi(argv[3]);

	if (countOfThreads <= 0) {
		perror("Count of threads must be greater than 0\n");
		exit(EXIT_FAILURE);
	}

	if (lower > upper) {
		perror("Lower bound must be less than upper bound\n");
		exit(EXIT_FAILURE);
	}


	globAr = (int*)calloc((upper - lower + 1), sizeof(int));

	int range = (upper - lower + 1);
	if (range < countOfThreads) {
		countOfThreads = range;
	}

	int perThread = range / countOfThreads;
	int ost = range % countOfThreads;

	pthread_t* allThreads = (pthread_t*)malloc(countOfThreads * sizeof(pthread_t));


	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);

	for (int i = 0; i < countOfThreads; i++) {
		int cur_lower = lower + i * perThread + (i < ost ? i : ost);
		int cur_upper = cur_lower + perThread - 1 + (i < ost ? 1 : 0);

		int* parms = (int*)malloc(sizeof(int) * 2);
		parms[0] = cur_lower;
		parms[1] = cur_upper;

		pthread_create(&allThreads[i], NULL, L4Thread, parms);
	}

	for (int i = 0; i < countOfThreads; i++) {
		pthread_join(allThreads[i], NULL);
	}
	clock_gettime(CLOCK_MONOTONIC, &end);

	qsort(globAr, globS, sizeof(int), forCompare);

	//for (int i = 0; i < globS; i++) {
	//	printf("%d ", globAr[i]);
	//}

	printf("\n");

	long long start_ms = start.tv_sec * 1000LL + start.tv_nsec / 1000000LL;
	long long end_ms = end.tv_sec * 1000LL + end.tv_nsec / 1000000LL;
	double real_time_ms = (double)(end_ms - start_ms);

	printf("Time: %.2f milliseconds\n", real_time_ms);

	free(globAr);
	free(allThreads);
	pthread_key_delete(indexForTls);
	return 0;
}