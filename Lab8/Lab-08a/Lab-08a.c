#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

void func() {
	printf("FUNC\n");
}

int globalNoInitVar;
int globalInitVar = 2;

static int globalStaticNoInitVar;
static int globalStaticInitVar = 2;

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int localNoInitVar;
	int localInitVar = 2;

	static int localStaticNoInitVar;
	static int localStaticInitVar = 2;

	printf("%-30s %-8p\n", "Address func:", &func);

	printf("%-30s %-8p\n", "Address globalNoInitVar:", &globalNoInitVar);
	printf("%-30s %-8p\n", "Address globalInitVar:", &globalInitVar);

	printf("%-30s %-8p\n", "Address globalStaticNoInitVar:", &globalStaticNoInitVar);
	printf("%-30s %-8p\n", "Address globalStaticInitVar:", &globalStaticInitVar);

	printf("%-30s %-8p\n", "Address localNoInitVar:", &localNoInitVar);
	printf("%-30s %-8p\n", "Address localInitVar:", &localInitVar);

	printf("%-30s %-8p\n", "Address localStaticNoInitVar:", &localStaticNoInitVar);
	printf("%-30s %-8p\n", "Address localStaticInitVar:", &localStaticInitVar);

	printf("%-30s %-8p\n", "Address argc:", &argc);
	printf("%-30s %-8p\n", "Address argv:", &argv);
	printf("%-30s %-8p\n", "Address main:", &main);

	getchar();
	ExitProcess(0);
}