#define _XOPEN_SOURCE 700
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<pthread.h>
#include<unistd.h>
#include <sys/times.h>
#include <math.h>
#include <ucontext.h>
#include <signal.h>

#define M_PI 3.141592653589793115997963468544185161590576171875
#define STACK_SIZE 5120

long long numSum = 0;
double allSum = 0.0;
long long countOfMembers = 0;
long long numCurContext = 0;
long long portionSizePerContext = 50000;
long long countOfContexts = 0;
struct tms start, end;
clock_t real_start, real_end;


ucontext_t* contexts = NULL;
ucontext_t main_context;
ucontext_t manager_context;
char** stacks = NULL;
char manager_stack[STACK_SIZE];

static volatile __sig_atomic_t stop_signal = 0;

static void sigintHandler(int signal) {
	stop_signal = 1;
}

void contextCalc() {
	while (!stop_signal) {
		for (int i = 0; i < portionSizePerContext && !stop_signal; i++) {
			double nextMember = 1.0 / (2 * numSum + 1);

			if (numSum % 2 == 0) {
				allSum += nextMember;
			}
			else {
				allSum -= nextMember;
			}

			countOfMembers++;
			numSum++;
		}
		swapcontext(&contexts[numCurContext], &manager_context);
	}
}

void manageContext() {
	real_start = times(&start);
	while (!stop_signal) {
		swapcontext(&manager_context, &contexts[numCurContext]);
		numCurContext = (numCurContext + 1) % countOfContexts;
	}
	real_end = times(&end);

	double cur_pi = allSum * 4.0;
	double diff = fabs(cur_pi - M_PI);
	double real_time = (double)(real_end - real_start) / sysconf(_SC_CLK_TCK);

	printf("\nSum number = %lld\nNumber of members = %lld\nCurrent approximation = %.48f\nDifference with original = %.48f\n\n", numSum, countOfMembers, cur_pi, diff);
	printf("Time: %f seconds\n", real_time);

	setcontext(&main_context);
}


int main(int argc, char* argv[]) {
	struct sigaction sa;
	sa.sa_handler = sigintHandler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGINT, &sa, NULL) == -1) {
		exit(EXIT_FAILURE);
	}

	if (argc < 2) {
		printf("Error: you must define count of contexts\n");
		exit(EXIT_FAILURE);
	}

	countOfContexts = atoll(argv[1]);

	if (countOfContexts < 0) {
		printf("Error: number of contexts must be positive\n");
		exit(EXIT_FAILURE);
	}

	if (getcontext(&manager_context) == -1) {
		printf("Error: getcontext exit with error\n");
		exit(EXIT_FAILURE);
	}

	manager_context.uc_stack.ss_sp = manager_stack;
	manager_context.uc_stack.ss_size = STACK_SIZE;
	manager_context.uc_link = &main_context;
	makecontext(&manager_context, manageContext, 0);

	contexts = (ucontext_t*)malloc(countOfContexts * sizeof(ucontext_t));
	stacks = (char**)malloc(countOfContexts * sizeof(char*));

	for (int i = 0; i < countOfContexts; i++) {
		stacks[i] = (char*)malloc(STACK_SIZE);
		if (getcontext(&contexts[i]) == -1) {
			printf("Error: getcontext exit with error\n");
			exit(EXIT_FAILURE);
		}
		contexts[i].uc_stack.ss_sp = stacks[i];
		contexts[i].uc_stack.ss_size = STACK_SIZE;
		contexts[i].uc_link = &manager_context;
		makecontext(&contexts[i], contextCalc, 0);
	}

	swapcontext(&main_context, &manager_context);

	for (int i = 0; i < countOfContexts; i++) {
		free(stacks[i]);
	}

	free(stacks);
	free(contexts);

	exit(EXIT_SUCCESS);
}