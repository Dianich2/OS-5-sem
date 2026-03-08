#include<windows.h>
#include<stdio.h>
#include<stdlib.h>

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	STARTUPINFO si;
	ZeroMemory(&si, sizeof(si));
	GetStartupInfoA(&si);
	char* messageFromParent = si.lpReserved;
	printf("Полученное сообщение: %s\n", messageFromParent);
	system("pause");
	ExitProcess(0);
}