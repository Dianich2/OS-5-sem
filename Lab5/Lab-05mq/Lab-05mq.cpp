#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h> 
#include <queue>
#include <vector>
#include <iostream>
#include <set>
#include <random>
#include <ctime>
#include <cstdlib>
#include <algorithm>

using namespace std;

#define MIN_PROCESS_ID 200
#define MAX_PROCESS_ID 10000
#define MIN_ENTER_TIME 0
#define MAX_ENTER_TIME 1000
#define MIN_EXEC_TIME 50
#define MAX_EXEC_TIME 200

#define COUNT_OF_QUEUES 3
#define MIN_QUANTUM_TO_Q0 10
#define MAX_QUANTUM_TO_Q0 20
#define MIN_QUANTUM_TO_Q1 40
#define MAX_QUANTUM_TO_Q1 80
#define MIN_QUANTUM_TO_Q2 100
#define MAX_QUANTUM_TO_Q2 200

#define NOT_IN_QUEUE -1
#define HIGH_PRIORITY 0
#define NORMAL_PRIORITY 1
#define LOW_PRIORITY 2

#define CPU_BOUND_TASK 0
#define I_O_BOUND_TASK 1

#define PROBABILITY_I_O_FOR_I_O_BOUND_TASK 25
#define PROBABILITY_I_O_FOR_CPU_BOUND_TASK 9

#define PROBABILITY_Q0 50
#define PROBABILITY_Q1 30
#define PROBABILITY_Q2 20

int startProcessId;
int countOfProcess;
int currentTime = 0;
int countOfEndedProcess = 0;
int totalCPUUseTime = 0;

typedef struct myProcess {
	int processId;
	int addToSystemTime;
	int allExecTime;
	int* execTimeInQueues;
	int* turnaroundTimeInQueues;
	int* waitTimeInQueues;
	int* countOfEntriesToQueues;
	int startTime;
	int endTime;
	short curQueueNum;
	short processType; // 0 - CPU-bound, 1 - I/O-bound

	bool operator< (const myProcess& process2) const {
		return addToSystemTime > process2.addToSystemTime;
	}

} myProcess;

queue<int> Q0;
queue<int> Q1;
queue<int> Q2;
int* quantum;

vector<myProcess> allProcesses;

void generateProcesses() {
	startProcessId = MIN_PROCESS_ID + rand() % (MAX_PROCESS_ID - MIN_PROCESS_ID + 1);
	for (int i = 0; i < countOfProcess; i++) {
		myProcess newProcess;
		newProcess.processId = startProcessId + i;
		newProcess.addToSystemTime = MIN_ENTER_TIME + rand() % (MAX_ENTER_TIME - MIN_ENTER_TIME + 1);
		newProcess.allExecTime = MIN_EXEC_TIME + rand() % (MAX_EXEC_TIME - MIN_EXEC_TIME + 1);
		newProcess.execTimeInQueues = (int*)calloc(COUNT_OF_QUEUES, sizeof(int));
		newProcess.turnaroundTimeInQueues = (int*)calloc(COUNT_OF_QUEUES, sizeof(int));
		newProcess.waitTimeInQueues = (int*)calloc(COUNT_OF_QUEUES, sizeof(int));
		newProcess.countOfEntriesToQueues = (int*)calloc(COUNT_OF_QUEUES, sizeof(int));
		newProcess.startTime = -1;
		newProcess.endTime = -1;
		newProcess.curQueueNum = NOT_IN_QUEUE;
		newProcess.processType = rand() % 2;
		allProcesses.push_back(newProcess);
	}
}

void printInfAboutProcess(int processNum) {
	printf("\nInformation about process: \n");
	printf("Process Id: %d\n", allProcesses[processNum].processId);
	printf("Add to system time: %d\n", allProcesses[processNum].addToSystemTime);
	printf("Total execution time: %d\n", allProcesses[processNum].execTimeInQueues[0] + allProcesses[processNum].execTimeInQueues[1] + allProcesses[processNum].execTimeInQueues[2]);
	for (int i = 0; i < COUNT_OF_QUEUES; i++) {
		printf("Execution time in queue%d: %d\n", i, allProcesses[processNum].execTimeInQueues[i]);
	}
	for (int i = 0; i < COUNT_OF_QUEUES; i++) {
		printf("Turnaround time in queue%d: %d\n", i, allProcesses[processNum].turnaroundTimeInQueues[i]);
	}
	for (int i = 0; i < COUNT_OF_QUEUES; i++) {
		printf("Wait time in queue%d: %d\n", i, allProcesses[processNum].waitTimeInQueues[i]);
	}
	for (int i = 0; i < COUNT_OF_QUEUES; i++) {
		printf("Count of entries to queue%d: %d\n", i, allProcesses[processNum].countOfEntriesToQueues[i]);
	}
	printf("Start time: %d\n", allProcesses[processNum].startTime);
	printf("End time: %d\n", allProcesses[processNum].endTime);
	printf("Process type: %d\n\n", allProcesses[processNum].processType);
}

void firstAddProcessToQueue(int processNum) {
	allProcesses[processNum].curQueueNum = HIGH_PRIORITY;
	allProcesses[processNum].countOfEntriesToQueues[HIGH_PRIORITY]++;
	Q0.push(processNum);
}

void decreasePriority(int processNum) {
	if (allProcesses[processNum].curQueueNum == NOT_IN_QUEUE) {
		return;
	}
	if (allProcesses[processNum].curQueueNum == LOW_PRIORITY) {
		return;
	}
	if (allProcesses[processNum].curQueueNum == NORMAL_PRIORITY) {
		allProcesses[processNum].curQueueNum = LOW_PRIORITY;
		allProcesses[processNum].countOfEntriesToQueues[LOW_PRIORITY]++;
	}
	if (allProcesses[processNum].curQueueNum == HIGH_PRIORITY) {
		allProcesses[processNum].curQueueNum = NORMAL_PRIORITY;
		allProcesses[processNum].countOfEntriesToQueues[NORMAL_PRIORITY]++;
	}
	return;
}

void increasePriority(int processNum) {
	if (allProcesses[processNum].curQueueNum == NOT_IN_QUEUE) {
		return;
	}
	if (allProcesses[processNum].curQueueNum == LOW_PRIORITY) {
		allProcesses[processNum].curQueueNum = NORMAL_PRIORITY;
		allProcesses[processNum].countOfEntriesToQueues[NORMAL_PRIORITY]++;
	}
	if (allProcesses[processNum].curQueueNum == NORMAL_PRIORITY) {
		allProcesses[processNum].curQueueNum = HIGH_PRIORITY;
		allProcesses[processNum].countOfEntriesToQueues[HIGH_PRIORITY]++;
	}
	if (allProcesses[processNum].curQueueNum == HIGH_PRIORITY) {
		return;
	}
	return;
}

void I_OOperation(int processNum) {
	if (allProcesses[processNum].processType == I_O_BOUND_TASK) {
		if (rand() % 100 < PROBABILITY_I_O_FOR_I_O_BOUND_TASK) {
			increasePriority(processNum);
		}
	}
	else {
		if (rand() % 100 < PROBABILITY_I_O_FOR_CPU_BOUND_TASK) {
			increasePriority(processNum);
		}
	}
}

void updateProcessWaitingTime(int processNum) {
	for (int i = 0; i < countOfProcess; i++) {
		if (allProcesses[i].allExecTime > 0 && i != processNum && allProcesses[i].addToSystemTime <= currentTime && allProcesses[i].curQueueNum != NOT_IN_QUEUE) {
			allProcesses[i].waitTimeInQueues[allProcesses[i].curQueueNum]++;
		}
	}
}

void choiceQueueAndAddProcessInQueue(int processNum) {
	if (allProcesses[processNum].curQueueNum == LOW_PRIORITY) {
		Q2.push(processNum);
		return;
	}
	if (allProcesses[processNum].curQueueNum == NORMAL_PRIORITY) {
		Q1.push(processNum);
		return;
	}
	if (allProcesses[processNum].curQueueNum == HIGH_PRIORITY) {
		Q0.push(processNum);
		return;
	}
}

short choiceCurQueue() {
	int allCurProbability = 0;

	if (Q0.size() == 0 && Q1.size() == 0 && Q2.size() == 0) {
		return NOT_IN_QUEUE;
	}

	if (Q0.size() == 0 && Q1.size() == 0 && Q2.size() != 0) {
		return LOW_PRIORITY;
	}
	if (Q0.size() == 0 && Q1.size() != 0 && Q2.size() == 0) {
		return NORMAL_PRIORITY;
	}
	if (Q0.size() != 0 && Q1.size() == 0 && Q2.size() == 0) {
		return HIGH_PRIORITY;
	}

	int randVal;
	if (Q0.size() != 0 && Q1.size() != 0) {
		allCurProbability = PROBABILITY_Q0 + PROBABILITY_Q1;
		randVal = rand() % allCurProbability;
		if (randVal < PROBABILITY_Q0) {
			return HIGH_PRIORITY;
		}
		return NORMAL_PRIORITY;
	}
	if (Q0.size() != 0 && Q2.size() != 0) {
		allCurProbability = PROBABILITY_Q0 + PROBABILITY_Q2;
		randVal = rand() % allCurProbability;
		if (randVal < PROBABILITY_Q0) {
			return HIGH_PRIORITY;
		}
		return LOW_PRIORITY;
	}
	if (Q1.size() != 0 && Q2.size() != 0) {
		allCurProbability = PROBABILITY_Q1 + PROBABILITY_Q2;
		randVal = rand() % allCurProbability;
		if (randVal < PROBABILITY_Q1) {
			return NORMAL_PRIORITY;
		}
		return LOW_PRIORITY;
	}

	if (Q0.size() != 0 && Q1.size() != 0 && Q2.size() != 0) {
		randVal = rand() % 100;
		if (randVal < PROBABILITY_Q0) {
			return HIGH_PRIORITY;
		}
		else if (randVal < PROBABILITY_Q0 + PROBABILITY_Q1) {
			return NORMAL_PRIORITY;
		}
		return LOW_PRIORITY;
	}
}

void execProcess() {
	int processNum = -1;
	short curNumQueue = choiceCurQueue();

	if (curNumQueue == HIGH_PRIORITY) {
		processNum = Q0.front();
		Q0.pop();
	}
	else if (curNumQueue == NORMAL_PRIORITY) {
		processNum = Q1.front();
		Q1.pop();
	}
	else if (curNumQueue == LOW_PRIORITY) {
		processNum = Q2.front();
		Q2.pop();
	}

	if (processNum == -1) {
		currentTime++;
		return;
	}

	if (allProcesses[processNum].startTime == -1) {
		allProcesses[processNum].startTime = currentTime;
	}

	int curTimeForProcess;

	if (curNumQueue == LOW_PRIORITY) {
		curTimeForProcess = allProcesses[processNum].allExecTime;
	}
	else {
		curTimeForProcess = min(allProcesses[processNum].allExecTime, quantum[curNumQueue]);
	}

	for (int i = 0; i < curTimeForProcess; i++) {
		currentTime++;
		totalCPUUseTime++;
		allProcesses[processNum].allExecTime--;
		allProcesses[processNum].execTimeInQueues[curNumQueue]++;

		updateProcessWaitingTime(processNum);

		if (i < curTimeForProcess - 1 && allProcesses[processNum].allExecTime > 0) {
			I_OOperation(processNum);
		}

		if (allProcesses[processNum].allExecTime <= 0) {
			allProcesses[processNum].endTime = currentTime;
			countOfEndedProcess++;
			break;
		}
	}

	allProcesses[processNum].turnaroundTimeInQueues[curNumQueue] += curTimeForProcess;

	if (allProcesses[processNum].allExecTime > 0) {
		if (curNumQueue == LOW_PRIORITY) {
			int choice = rand() % 2;
			if (choice == 0) {
				Q2.push(processNum);
			}
			else {
				increasePriority(processNum);
				choiceQueueAndAddProcessInQueue(processNum);
			}
		}
		else {
			if (curTimeForProcess >= quantum[curNumQueue]) {
				decreasePriority(processNum);
			}
			choiceQueueAndAddProcessInQueue(processNum);
		}
	}
}

void start() {
	while (countOfEndedProcess < countOfProcess) {
		for (int j = 0; j < countOfProcess; j++) {
			if (allProcesses[j].allExecTime > 0 && allProcesses[j].addToSystemTime <= currentTime && allProcesses[j].curQueueNum == NOT_IN_QUEUE) {
				firstAddProcessToQueue(j);
			}
		}
		execProcess();
	}
}

void printStatistics() {
	for (int i = 0; i < countOfProcess; i++) {
		for (int j = 0; j < COUNT_OF_QUEUES; j++) {
			allProcesses[i].turnaroundTimeInQueues[j] += allProcesses[i].waitTimeInQueues[j];
		}
	}

	printf("Total count of ended processes: %d\n", countOfEndedProcess);
	printf("Total execution time: %d\n", currentTime);
	printf("Total CPU use time: %.3f\n", (double)totalCPUUseTime / currentTime);

	double* avgWaitTime = (double*)calloc(COUNT_OF_QUEUES, sizeof(double));
	double* avgTurnaroundTime = (double*)calloc(COUNT_OF_QUEUES, sizeof(double));
	int* countOfUniqueProcessesInQueue = (int*)calloc(COUNT_OF_QUEUES, sizeof(int));
	for (int i = 0; i < countOfProcess; i++) {
		avgWaitTime[HIGH_PRIORITY] += allProcesses[i].waitTimeInQueues[HIGH_PRIORITY];
		avgWaitTime[NORMAL_PRIORITY] += allProcesses[i].waitTimeInQueues[NORMAL_PRIORITY];
		avgWaitTime[LOW_PRIORITY] += allProcesses[i].waitTimeInQueues[LOW_PRIORITY];
		avgTurnaroundTime[HIGH_PRIORITY] += allProcesses[i].turnaroundTimeInQueues[HIGH_PRIORITY];
		avgTurnaroundTime[NORMAL_PRIORITY] += allProcesses[i].turnaroundTimeInQueues[NORMAL_PRIORITY];
		avgTurnaroundTime[LOW_PRIORITY] += allProcesses[i].turnaroundTimeInQueues[LOW_PRIORITY];
		if (allProcesses[i].countOfEntriesToQueues[HIGH_PRIORITY] > 0) {
			countOfUniqueProcessesInQueue[HIGH_PRIORITY]++;
		}
		if (allProcesses[i].countOfEntriesToQueues[NORMAL_PRIORITY] > 0) {
			countOfUniqueProcessesInQueue[NORMAL_PRIORITY]++;
		}
		if (allProcesses[i].countOfEntriesToQueues[LOW_PRIORITY] > 0) {
			countOfUniqueProcessesInQueue[LOW_PRIORITY]++;
		}
	}

	printf("Average wait time queue0: %.3f\n", (double)avgWaitTime[HIGH_PRIORITY] / countOfUniqueProcessesInQueue[HIGH_PRIORITY]);
	printf("Average turnaround time queue0: %.3f\n", (double)avgTurnaroundTime[HIGH_PRIORITY] / countOfUniqueProcessesInQueue[HIGH_PRIORITY]);
	if (countOfUniqueProcessesInQueue[NORMAL_PRIORITY] > 0) {
		printf("Average wait time queue1: %.3f\n", (double)avgWaitTime[NORMAL_PRIORITY] / countOfUniqueProcessesInQueue[NORMAL_PRIORITY]);
		printf("Average turnaround time queue1: %.3f\n", (double)avgTurnaroundTime[NORMAL_PRIORITY] / countOfUniqueProcessesInQueue[NORMAL_PRIORITY]);
	}
	else {
		printf("Average wait time queue1: 0\n");
		printf("Average turnaround time queue1: 0\n");
	}
	if (countOfUniqueProcessesInQueue[LOW_PRIORITY] > 0) {
		printf("Average wait time queue2: %.3f\n", (double)avgWaitTime[LOW_PRIORITY] / countOfUniqueProcessesInQueue[LOW_PRIORITY]);
		printf("Average turnaround time queue2: %.3f\n", (double)avgTurnaroundTime[LOW_PRIORITY] / countOfUniqueProcessesInQueue[LOW_PRIORITY]);
	}
	else {
		printf("Average wait time queue2: 0\n");
		printf("Average turnaround time queue2: 0\n");
	}

	free(avgWaitTime);
	free(avgTurnaroundTime);
	free(countOfUniqueProcessesInQueue);
}

void initQuantum() {
	quantum = (int*)calloc(COUNT_OF_QUEUES, sizeof(int));
	quantum[HIGH_PRIORITY] = MIN_QUANTUM_TO_Q0 + rand() % (MAX_QUANTUM_TO_Q0 - MIN_QUANTUM_TO_Q0 + 1);
	quantum[NORMAL_PRIORITY] = MIN_QUANTUM_TO_Q1 + rand() % (MAX_QUANTUM_TO_Q1 - MIN_QUANTUM_TO_Q1 + 1);
	quantum[LOW_PRIORITY] = MIN_QUANTUM_TO_Q2 + rand() % (MAX_QUANTUM_TO_Q2 - MIN_QUANTUM_TO_Q2 + 1);
}

void freeMemory() {
	free(quantum);
	for (int i = 0; i < countOfProcess; i++) {
		free(allProcesses[i].execTimeInQueues);
		free(allProcesses[i].turnaroundTimeInQueues);
		free(allProcesses[i].waitTimeInQueues);
		free(allProcesses[i].countOfEntriesToQueues);
	}
}

int main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("Error: you must set count of process\n");
		ExitProcess(1);
	}
	srand(time(NULL));
	countOfProcess = atoi(argv[1]);

	generateProcesses();
	sort(allProcesses.begin(), allProcesses.end());

	initQuantum();

	start();
	printStatistics();

	for (int i = 0; i < countOfProcess; i++) {
		printInfAboutProcess(i);
	}

	freeMemory();
	ExitProcess(0);
}
