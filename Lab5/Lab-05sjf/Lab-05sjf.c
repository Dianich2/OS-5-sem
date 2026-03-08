#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h> 

#define CU 500

FILE* file;
int countOfTasks;
int currentTime = 0;

int* timeOfEntry;
int* durations;
int* priority;
short* taskStates;

int* waitTime;
int* taskOrder;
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
		if (timeOfEntry[i] <= currentTime && taskStates[i] != 2) {
			taskStates[i] = 1;
		}
	}
}

int chooseNextTask() {
	int taskIndex = 0;
	int curMinExecutionTime = INT_MAX;
	for (int i = 0; i < countOfTasks; i++) {
		if (taskStates[i] == 1 && durations[i] < curMinExecutionTime) {
			taskIndex = i;
			curMinExecutionTime = durations[i];
		}
	}
	return taskIndex;
}

void executeTask(int taskIndex) {
	currentTime += durations[taskIndex];
	taskStates[taskIndex] = 2;
	if (currentTime <= CU) {
		bandWidth++;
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
	bandWidth /= CU;
}


int main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("Error: you must set filename!\n");
		ExitProcess(1);
	}

	file = fopen(argv[1], "r");
	if (file == NULL) {
		printf("Error: fopen exit with error!\n");
		ExitProcess(1);
	}

	fscanf(file, "%d", &countOfTasks);
	timeOfEntry = (int*)malloc(countOfTasks * sizeof(int));
	durations = (int*)malloc(countOfTasks * sizeof(int));
	priority = (int*)malloc(countOfTasks * sizeof(int));

	readMas(timeOfEntry);
	readMas(durations);
	readMas(priority);

	for (int i = 0; i < countOfTasks; i++) {
		printf("%d %d %d\n", timeOfEntry[i], durations[i], priority[i]);
	}
	fclose(file);

	taskStates = (short*)malloc(countOfTasks * sizeof(short));
	waitTime = (int*)malloc(countOfTasks * sizeof(int));
	taskOrder = (int*)malloc(countOfTasks * sizeof(int));

	int countOfExecutedTasks = 0;
	int indexOfNextTask = 0;

	while (countOfExecutedTasks != countOfTasks) {
		formQueue();
		indexOfNextTask = chooseNextTask();
		taskOrder[countOfExecutedTasks] = indexOfNextTask + 1;
		waitTime[indexOfNextTask] = currentTime - timeOfEntry[indexOfNextTask];
		executeTask(indexOfNextTask);
		countOfExecutedTasks++;
	}

	calculateStatistics();

	printf("\nTask order: ");
	for (int i = 0; i < countOfTasks; i++) {
		printf("%d ", taskOrder[i]);
	}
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
	free(taskOrder);

	ExitProcess(0);
}
