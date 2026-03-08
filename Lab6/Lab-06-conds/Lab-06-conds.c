#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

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

CONDITION_VARIABLE condVarForProducer;
CONDITION_VARIABLE condVarForConsumer;
CRITICAL_SECTION critSection;

clock_t curTime;
int totalProducedElems = 0;
int totalConsumedElems = 0;
int countOfProducedElemsForPeriod = 0;
double avgTimeBetweenProduce = 0;
double totalProduceTime = 0;
int countOfConsumedElemsForPeriod = 0;
double avgTimeProcessingElements = 0;
double totalConsumeTime = 0;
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


DWORD WINAPI ProducerFunc(LPVOID parm) {
	int curValue;
	BOOL isBlock = FALSE;
	clock_t start, end = 0;
	while (TRUE) {
		generateDelays('p');
		while (currentBufferSize >= countOfPlacesInTheBuffer) {
			if (isBlock == FALSE) {
				isBlock = TRUE;
				printEventMessage((char*)"block_p");
			}
			SleepConditionVariableCS(&condVarForProducer, &critSection, INFINITE);
		}
		if (isBlock) {
			printEventMessage((char*)"resume_p");
			isBlock = FALSE;
		}
		curValue = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE + 1);
		start = clock();
		avgTimeBetweenProduce += (double)start - end;
		EnterCriticalSection(&critSection);
		buffer[currentBufferSize] = curValue;
		lastAddedElement = curValue;
		currentBufferSize++;
		totalProducedElems++;
		countOfProducedElemsForPeriod++;
		printEventMessage((char*)"add");
		LeaveCriticalSection(&critSection);
		end = clock();
		totalProduceTime += (double)end - start;
		WakeConditionVariable(&condVarForConsumer);
		Sleep(currentDelayOfProducer);
	}
	return 0;
}

DWORD WINAPI ConsumerFunc(LPVOID parm) {
	BOOL isBlock = FALSE;
	while (TRUE) {
		generateDelays('c');
		while (currentBufferSize <= 0) {
			if (isBlock == FALSE) {
				isBlock = TRUE;
				printEventMessage((char*)"block_c");
			}
			SleepConditionVariableCS(&condVarForConsumer, &critSection, INFINITE);
		}
		if (isBlock) {
			printEventMessage((char*)"resume_c");
			isBlock = FALSE;
		}
		clock_t start = clock();
		EnterCriticalSection(&critSection);
		lastExtractElement = buffer[currentBufferSize - 1];
		currentBufferSize--;
		totalConsumedElems++;
		countOfConsumedElemsForPeriod++;
		printEventMessage((char*)"extract");
		LeaveCriticalSection(&critSection);
		clock_t end = clock();
		totalConsumeTime += (double)end - start;
		avgTimeProcessingElements += (double)end - start;
		WakeConditionVariable(&condVarForProducer);
		Sleep(currentDelayOfConsumer);
	}
	return 0;
}

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	srand(time(NULL));

	if (argc < 6) {
		printf("You must set count of places in the buffer, lower bound of delays for producer, upper bound of delays for producer, lower bound of delays for consumer, upper bound of delays for consumer\n");
		ExitProcess(-1);
	}

	countOfPlacesInTheBuffer = atoi(argv[1]);
	lowerBoundOfDelaysForProducer = atoi(argv[2]);
	upperBoundOfDelaysForProducer = atoi(argv[3]);
	lowerBoundOfDelaysForConsumer = atoi(argv[4]);
	upperBoundOfDelaysForConsumer = atoi(argv[5]);

	if (lowerBoundOfDelaysForProducer >= upperBoundOfDelaysForProducer) {
		printf("Error: lower bound must be less then upper bound\n");
		ExitProcess(-1);
	}

	if (lowerBoundOfDelaysForConsumer >= upperBoundOfDelaysForConsumer) {
		printf("Error: lower bound must be less then upper bound\n");
		ExitProcess(-1);
	}

	printStartInf();

	buffer = (int*)calloc(countOfPlacesInTheBuffer, sizeof(int));
	InitializeCriticalSection(&critSection);
	InitializeConditionVariable(&condVarForProducer);
	InitializeConditionVariable(&condVarForConsumer);

	curTime = clock();

	HANDLE producer = CreateThread(
		NULL,
		0,
		ProducerFunc,
		NULL,
		0,
		NULL
	);

	if (producer == NULL) {
		printf("Error: CreateThread exit with error\n");
		ExitProcess(-1);
	}

	HANDLE consumer = CreateThread(
		NULL,
		0,
		ConsumerFunc,
		NULL,
		0,
		NULL
	);

	if (consumer == NULL) {
		printf("Error: CreateThread exit with error\n");
		ExitProcess(-1);
	}

	while (TRUE) {
		printStatistics();
		countOfProducedElemsForPeriod = 0;
		countOfConsumedElemsForPeriod = 0;
		Sleep(TIME_PERIOD);
	}

	CloseHandle(producer);
	CloseHandle(consumer);
	DeleteCriticalSection(&critSection);

	free(buffer);

	ExitProcess(0);
}