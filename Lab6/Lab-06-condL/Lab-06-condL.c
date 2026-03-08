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
#include <stdbool.h>

#define MY_USERNAME "User-661da6e7"
#define MIN_VALUE -222
#define MAX_VALUE 222
#define TIME_PERIOD 5000

int countOfPlacesInTheBuffer;
int lowerBoundOfDelaysForProducer;
int upperBoundOfDelaysForProducer;
int lowerBoundOfDelaysForConsumer;
int upperBoundOfDelaysForConsumer;

int currentBufferSize = 0;
int* buffer;
int currentDelayOfProducer;
int currentDelayOfConsumer;

int lastAddedElement;
int lastExtractElement;

pthread_cond_t condVarForProducer;
pthread_cond_t condVarForConsumer;
pthread_mutex_t hmutex;

clock_t curTime;
int totalProducedElems = 0;
int totalConsumedElems = 0;
int countOfProducedElemsForPeriod = 0;
double avgTimeBetweenProduce = 0;
double totalProduceTime = 0;
int countOfConsumedElemsForPeriod = 0;
double avgTimeProcessingElements = 0;
double totalConsumeTime = 0;

double lastProduceTime = 0;
double lastConsumeTime = 0;
double totalTimeBetweenProduce = 0;
double totalTimeProcessingElements = 0;

void printEventMessage(char* mode) {
	if (strcmp(mode, "add") == 0) {
		printf("Success: producer add new element %d\n", lastAddedElement);
	}
	else if (strcmp(mode, "extract") == 0) {
		printf("Success: consumer extract element %d\n", lastExtractElement);
	}
	else if (strcmp(mode, "block_p") == 0) {
		printf("Block: producer is blocked\n");
	}
	else if (strcmp(mode, "block_c") == 0) {
		printf("Block: consumer is blocked\n");
	}
	else if (strcmp(mode, "resume_p") == 0) {
		printf("Resume: producer is resumed\n");
	}
	else if (strcmp(mode, "resume_c") == 0) {
		printf("Resume: consumer is resumed\n");
	}
	else {
		printf("Error: invalid mode\n");
	}
}

void generateDelays(char mode) {
	if (mode == 'p') {
		currentDelayOfProducer = lowerBoundOfDelaysForProducer + rand() % (upperBoundOfDelaysForProducer - lowerBoundOfDelaysForProducer + 1);
	}
	if (mode == 'c') {
		currentDelayOfConsumer = lowerBoundOfDelaysForConsumer + rand() % (upperBoundOfDelaysForConsumer - lowerBoundOfDelaysForConsumer + 1);
	}
}

void printStartInf() {
	printf("Username: %s\n", MY_USERNAME);
	printf("Current buffer size: %d\n", currentBufferSize);
	printf("Max buffer size: %d\n\n", countOfPlacesInTheBuffer);
}

void printStatistics() {
	printf("\nCurrent application work time = %.2f seconds\n", (double)(clock() - curTime) / 1000);
	printf("Total count of produced elements = %d\n", totalProducedElems);
	printf("Total count of consumed elements = %d\n", totalConsumedElems);
	printf("Current count of elements in buffer = %d\n", currentBufferSize);
	printf("Buffer fill percent = %.2f\n", (double)currentBufferSize / countOfPlacesInTheBuffer * 100);
	printf("Count of produced elements for period = %d\n", countOfProducedElemsForPeriod);
	if (avgTimeBetweenProduce != 0 && totalProducedElems != 0) {
		printf("Average time between produce elements = %.2f milliseconds\n", avgTimeBetweenProduce / totalProducedElems);
	}
	else {
		printf("Average time between produce elements = 0 milliseconds\n");
	}
	if (countOfProducedElemsForPeriod != 0) {
		printf("Current produce velocity = %.2f elem per second\n", (double)countOfProducedElemsForPeriod / TIME_PERIOD * 1000);
	}
	else {
		printf("Current produce velocity = 0 elem per second\n");
	}
	printf("Total work time of producer = %.2f milliseconds\n", totalProduceTime);
	printf("Count of consumed elements for period = %d\n", countOfConsumedElemsForPeriod);
	if (avgTimeProcessingElements != 0 && totalConsumedElems != 0) {
		printf("Average time processing elements = %.2f milliseconds\n", avgTimeProcessingElements / totalConsumedElems);
	}
	else {
		printf("Average time processing elements = 0 milliseconds\n");
	}
	if (countOfConsumedElemsForPeriod != 0) {
		printf("Current consume velocity = %.2f elem per second\n", (double)countOfConsumedElemsForPeriod / TIME_PERIOD * 1000);
	}
	else {
		printf("Current consume velocity = 0 elem per second\n");
	}
	printf("Total work time of consumer = %.2f milliseconds\n\n", totalConsumeTime);
}


void* ProducerFunc(void* parm) {
	int curValue;
	bool isBlock = false;
	clock_t start, end = 0;
	while (true) {
		generateDelays('p');
		pthread_mutex_lock(&hmutex);
		while (currentBufferSize >= countOfPlacesInTheBuffer) {
			if (isBlock == false) {
				isBlock = true;
				printEventMessage((char*)"block_p");
			}
			pthread_cond_wait(&condVarForProducer, &hmutex);
		}
		if (isBlock) {
			printEventMessage((char*)"resume_p");
			isBlock = false;
		}
		curValue = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE + 1);
		start = clock();
		avgTimeBetweenProduce += (double)start - end;
		buffer[currentBufferSize] = curValue;
		lastAddedElement = curValue;
		currentBufferSize++;
		totalProducedElems++;
		countOfProducedElemsForPeriod++;
		printEventMessage((char*)"add");
		end = clock();
		totalProduceTime += (double)end - start;
		pthread_cond_signal(&condVarForConsumer);
		pthread_mutex_unlock(&hmutex);
		usleep(currentDelayOfProducer * 1000);
	}
	return 0;
}

void* ConsumerFunc(void* parm) {
	bool isBlock = false;
	while (true) {
		generateDelays('c');
		pthread_mutex_lock(&hmutex);
		while (currentBufferSize <= 0) {
			if (isBlock == false) {
				isBlock = true;
				printEventMessage((char*)"block_c");
			}
			pthread_cond_wait(&condVarForConsumer, &hmutex);
		}
		if (isBlock) {
			printEventMessage((char*)"resume_c");
			isBlock = false;
		}
		clock_t start = clock();
		lastExtractElement = buffer[currentBufferSize - 1];
		currentBufferSize--;
		totalConsumedElems++;
		countOfConsumedElemsForPeriod++;
		printEventMessage((char*)"extract");
		clock_t end = clock();
		totalConsumeTime += (double)end - start;
		avgTimeProcessingElements += (double)end - start;
		pthread_cond_signal(&condVarForProducer);
		pthread_mutex_unlock(&hmutex);
		usleep(currentDelayOfConsumer * 1000);
	}
	return 0;
}

int main(int argc, char* argv[]) {
	srand(time(NULL));

	if (argc < 6) {
		printf("You must set count of places in the buffer, lower bound of delays for producer, upper bound of delays for producer, lower bound of delays for consumer, upper bound of delays for consumer\n");
		exit(EXIT_FAILURE);
	}

	countOfPlacesInTheBuffer = atoi(argv[1]);
	lowerBoundOfDelaysForProducer = atoi(argv[2]);
	upperBoundOfDelaysForProducer = atoi(argv[3]);
	lowerBoundOfDelaysForConsumer = atoi(argv[4]);
	upperBoundOfDelaysForConsumer = atoi(argv[5]);

	if (lowerBoundOfDelaysForProducer >= upperBoundOfDelaysForProducer) {
		printf("Error: lower bound must be less then upper bound\n");
		exit(EXIT_FAILURE);
	}

	if (lowerBoundOfDelaysForConsumer >= upperBoundOfDelaysForConsumer) {
		printf("Error: lower bound must be less then upper bound\n");
		exit(EXIT_FAILURE);
	}

	printStartInf();

	buffer = (int*)calloc(countOfPlacesInTheBuffer, sizeof(int));
	pthread_mutex_init(&hmutex, NULL);
	pthread_cond_init(&condVarForProducer, NULL);
	pthread_cond_init(&condVarForConsumer, NULL);

	curTime = clock();

	pthread_t producer;
	if (pthread_create(&producer, NULL, ProducerFunc, NULL) != 0) {
		printf("Error: pthread_create exit with error\n");
		exit(EXIT_FAILURE);
	}

	pthread_t consumer;
	if (pthread_create(&consumer, NULL, ConsumerFunc, NULL) != 0) {
		printf("Error: pthread_create exit with error\n");
		exit(EXIT_FAILURE);
	}

	while (true) {
		printStatistics();
		countOfProducedElemsForPeriod = 0;
		countOfConsumedElemsForPeriod = 0;
		usleep(TIME_PERIOD * 1000);
	}


	pthread_mutex_destroy(&hmutex);
	pthread_cond_destroy(&condVarForConsumer);
	pthread_cond_destroy(&condVarForProducer);

	free(buffer);

	exit(EXIT_SUCCESS);
}


