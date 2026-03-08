#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h> 

typedef struct node {
	int processNum;
	struct node* next;
} node;

typedef struct processQueue {
	node* front;
	node* back;
} processQueue;

void initializeProcessQueue(processQueue* pq) {
	pq->front = pq->back = NULL;
}

int isProcessQueueEmpty(processQueue* pq) {
	return pq->front == NULL;
}

void insertIntoProcessQueue(struct processQueue* pq, int processNum) {
	node* newProcess = (node*)malloc(sizeof(node));
	newProcess->processNum = processNum;
	newProcess->next = NULL;

	if (isProcessQueueEmpty(pq)) {
		pq->front = pq->back = newProcess;
	}
	else {
		pq->back->next = newProcess;
		pq->back = newProcess;
	}
}

int deleteFromProcessQueue(struct processQueue* pq) {
	if (isProcessQueueEmpty(pq)) {
		return -1;
	}
	node* buf = pq->front;
	int curProcessNum = buf->processNum;
	pq->front = pq->front->next;
	if (pq->front == NULL) {
		pq->back = NULL;
	}
	free(buf);
	return curProcessNum;
}


FILE* file;
int countOfTasks;
int currentTime = 0;
int curIndexTask = 0;
int quantum = 0;
int curCountEndedTask = 0;

int* timeOfEntry;
int* durations;
int* durationsBuf;
int* priority;
short* taskStates;
int* lastExecTime;

processQueue* curProcessQueue;

int* waitTime;
short* isProcessUsed;
double avgWaitTime;
double avgExecutionTime;
double avgTurnAroundTime;
double bandWidth;


void readMas(int* mas) {
	for (int i = 0; i < countOfTasks; i++) {
		fscanf(file, "%d", &mas[i]);
	}
}

void formQueue() {
	for (int i = 0; i < countOfTasks; i++) {
		if (timeOfEntry[i] <= currentTime && taskStates[i] != 1 && taskStates[i] != 2) {
			taskStates[i] = 1;
			insertIntoProcessQueue(curProcessQueue, i);
		}
	}
}

void getNextTask() {
	curIndexTask = deleteFromProcessQueue(curProcessQueue);
	printf("%d ", curIndexTask + 1);
}


void executeTask(int taskIndex) {
	int curQuantum = min(quantum, durationsBuf[taskIndex]);
	currentTime += curQuantum;
	durationsBuf[taskIndex] -= curQuantum;
	if (durationsBuf[taskIndex] <= 0) {
		taskStates[taskIndex] = 2;
		curCountEndedTask++;
		curIndexTask = -1;
	}
}

void calculateStatistics() {
	for (int i = 0; i < countOfTasks; i++) {
		avgWaitTime += waitTime[i];
		avgExecutionTime += durations[i];
	}
	avgTurnAroundTime += avgWaitTime + avgExecutionTime;
	avgWaitTime /= countOfTasks;
	avgExecutionTime /= countOfTasks;
	avgTurnAroundTime /= countOfTasks;
	bandWidth = (double)countOfTasks / currentTime;
}


int main(int argc, char* argv[]) {
	if (argc < 3) {
		printf("Error: you must set filename, quantum!\n");
		ExitProcess(1);
	}

	file = fopen(argv[1], "r");
	if (file == NULL) {
		printf("Error: fopen exit with error!\n");
		ExitProcess(1);
	}

	quantum = atoi(argv[2]);

	fscanf(file, "%d", &countOfTasks);
	timeOfEntry = (int*)malloc(countOfTasks * sizeof(int));
	durations = (int*)malloc(countOfTasks * sizeof(int));
	priority = (int*)malloc(countOfTasks * sizeof(int));
	durationsBuf = (int*)malloc(countOfTasks * sizeof(int));
	lastExecTime = (int*)calloc(countOfTasks, sizeof(int));

	readMas(timeOfEntry);
	readMas(durations);
	readMas(priority);

	for (int i = 0; i < countOfTasks; i++) {
		durationsBuf[i] = durations[i];
	}

	for (int i = 0; i < countOfTasks; i++) {
		printf("%d %d %d\n", timeOfEntry[i], durations[i], priority[i]);
	}
	fclose(file);

	taskStates = (short*)calloc(countOfTasks, sizeof(short));
	waitTime = (int*)calloc(countOfTasks, sizeof(int));
	isProcessUsed = (short*)calloc(countOfTasks, sizeof(short));
	curProcessQueue = (processQueue*)malloc(sizeof(processQueue));
	initializeProcessQueue(curProcessQueue);

	printf("Order task: ");
	int bufCurIndexTask = 0;
	formQueue();

	while (curCountEndedTask != countOfTasks) {
		getNextTask();
		bufCurIndexTask = curIndexTask;
		if (!isProcessUsed[bufCurIndexTask]) {
			waitTime[bufCurIndexTask] = currentTime - timeOfEntry[bufCurIndexTask];
			isProcessUsed[bufCurIndexTask] = 1;
		}
		else {
			waitTime[bufCurIndexTask] += (currentTime - lastExecTime[bufCurIndexTask]);
		}
		executeTask(curIndexTask);
		lastExecTime[bufCurIndexTask] = currentTime;
		formQueue();
		if (curIndexTask != -1) {
			insertIntoProcessQueue(curProcessQueue, curIndexTask);
		}
	}

	calculateStatistics();

	printf("\n\n");

	printf("Average wait time: %.2f\n", avgWaitTime);
	printf("Average execution time: %.2f\n", avgExecutionTime);
	printf("Average turnaround time: %.2f\n", avgTurnAroundTime);
	printf("BandWidth: %.2f\n", bandWidth);

	free(timeOfEntry);
	free(durations);
	free(priority);
	free(taskStates);
	free(waitTime);
	free(durationsBuf);
	free(isProcessUsed);
	free(curProcessQueue);

	ExitProcess(0);
}
