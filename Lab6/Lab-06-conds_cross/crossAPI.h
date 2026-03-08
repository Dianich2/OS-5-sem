#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#define _GNU_SOURCE
#include <unistd.h>
#include <sys/types.h>
#include <pthread.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sched.h>
#include <stddef.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdbool.h>
#include <stdatomic.h>
#endif

#define INFINITE 0xFFFFFFFF
#define TRUE 1
#define FALSE 0

typedef struct {
#ifdef _WIN32
	CONDITION_VARIABLE CV;
#else
	pthread_cond_t PCT;
#endif
} CONDVAR;

typedef struct {
#ifdef _WIN32
	CRITICAL_SECTION CS;
#else
	pthread_mutex_t MUT;
#endif
} SYNCMECHANISM;

typedef struct {
#ifdef _WIN32
	HANDLE H;
#else
	pthread_t PT;
#endif
} THREAD;

typedef struct {
#ifdef _WIN32
	SYNCHRONIZATION_BARRIER SB;
#else
	pthread_barrier_t PBT;
#endif
} SYNCBARRIER;

#ifdef _WIN32
	typedef DWORD(WINAPI* ThreadFunc)(LPVOID);
#else
	typedef void* (*ThreadFunc)(void*);
#endif


#ifdef _WIN32
	typedef BOOL booleans;
	typedef volatile long atomLong;
#else
	typedef bool booleans;
	typedef atomic_long atomLong;
#endif 


void exitProc(int code);

void createThread(THREAD* t, ThreadFunc tf, void* parms);
void waitThread(THREAD* t, unsigned int time);
void killThread(THREAD* t);

void initSyncMechanism(SYNCMECHANISM* sm);
void deleteSyncMechanism(SYNCMECHANISM* sm);
void lockSyncMechanism(SYNCMECHANISM* sm);
void unlockSyncMechanism(SYNCMECHANISM* sm);

void initCondVar(CONDVAR* cv);
void deleteCondVar(CONDVAR* cv);
void waitSignalForCondVar(CONDVAR* cv, SYNCMECHANISM* sm, unsigned int time);
void wakeCondVar(CONDVAR* cv);

void sleeps(int milliseconds);

void initSyncBarrier(SYNCBARRIER* sb, unsigned int count, unsigned int spinCount);
void waitSyncBarrier(SYNCBARRIER* sb);
void deleteSyncBarrier(SYNCBARRIER* sb);

void atomAdd(atomLong* al, long l);