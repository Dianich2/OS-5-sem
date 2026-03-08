#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/times.h>
#include <time.h>

#define max_process_count 15

int main(int argc, char* argv[]) {
	if (argc < 4) {
		perror("You must set count of processes, lower and upper bound for search prime numbers\n");
		exit(EXIT_FAILURE);
	}

	int countOfProcesses = atoi(argv[1]);
	int lower = atoi(argv[2]);
	int upper = atoi(argv[3]);

	if (countOfProcesses <= 0) {
		perror("Count of processes must be greater than 0\n");
		exit(EXIT_FAILURE);
	}
	if (lower > upper) {
		perror("Lower bound must be less than upper bound\n");
		exit(EXIT_FAILURE);
	}

	int range = (upper - lower + 1);
	if (range < countOfProcesses) {
		countOfProcesses = range;
	}
	int perProcess = range / countOfProcesses;
	int ost = range % countOfProcesses;
	pid_t pids[max_process_count];
	int pi[max_process_count][2];

	struct timespec start, end;
	clock_gettime(CLOCK_MONOTONIC, &start);
	
	for (int i = 0; i < countOfProcesses; i++) {
		if (pipe(pi[i]) == -1) {
			perror("pipe failed");
			return 1;
		}
		int cur_lower = lower + i * perProcess + (i < ost ? i : ost);
		int cur_upper = cur_lower + perProcess - 1 + (i < ost ? 1 : 0);

		pids[i] = fork();
		if (pids[i] == 0) {
			close(pi[i][0]);
			dup2(pi[i][1], STDOUT_FILENO);
			close(pi[i][1]);
			char lower_str[16], upper_str[16];
			snprintf(lower_str, sizeof(lower_str), "%d", cur_lower);
			snprintf(upper_str, sizeof(upper_str), "%d", cur_upper);

			execl("/mnt/c/OS/Lab3/Lab-03d-clientL/build/Lab-03d-clientL", "Lab-03d-clientL", lower_str, upper_str, NULL);
			perror("execl failed");
			exit(1);
		}
		else if (pids[i] < 0) {
			perror("fork failed");
			close(pi[i][0]);
			close(pi[i][1]);
			continue;
		}
		else {
			close(pi[i][1]);
		}
	}


	for (int i = 0; i < countOfProcesses; i++) {
		int count = 0;
		size_t bytes_read;
		bytes_read = read(pi[i][0], &count, sizeof(count));
		if (bytes_read != sizeof(count)) {
			perror("Error reading count from process\n");
			close(pi[i][0]);
			return 1;
		}
		if (count > 0) {
			int nums[count];
			bytes_read = read(pi[i][0], nums, count * sizeof(int));
			if (bytes_read == count * sizeof(int)) {
				/*for (int j = 0; j < count; j++) {
					printf("%d ", nums[j]);
				}*/
			}
			else {
				perror("Error reading nums from process\n");
				return 1;
			}
		}
		else {
			printf("Process does not find nums");
		}
		printf("\n\n");
		close(pi[i][0]);
	}

	for (int i = 0; i < countOfProcesses; i++) {
		waitpid(pids[i], NULL, 0);
	}

	clock_gettime(CLOCK_MONOTONIC, &end);

	long long start_ms = start.tv_sec * 1000LL + start.tv_nsec / 1000000LL;
	long long end_ms = end.tv_sec * 1000LL + end.tv_nsec / 1000000LL;
	double real_time_ms = (double)(end_ms - start_ms);

	printf("Time: %.2f milliseconds\n", real_time_ms);

	printf("\n");

	return 0;
}
