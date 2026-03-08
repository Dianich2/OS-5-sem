#include "crossAPI.h"

void exitProc(int code) {
#ifdef _WIN32
	ExitProcess(code);
#else
	exit(code);
#endif 
}

void createThread(THREAD* t, ThreadFunc tf, void* parms) {
	#ifdef _WIN32
		t->H = CreateThread(NULL, 0, tf, parms, 0, NULL);
	#else
		pthread_create(t, NULL, tf, parms);
	#endif 
}

void waitThread(THREAD* t, unsigned int time) {
	#ifdef _WIN32
		WaitForSingleObject(t->H, time);
	#else
		pthread_join(t->PT, NULL);
	#endif
}

void killThread(THREAD* t) {
	#ifdef _WIN32
		CloseHandle(t->H);
	#else
	#endif
}

void initSyncMechanism(SYNCMECHANISM* sm) {
	#ifdef _WIN32
		InitializeCriticalSection(sm);
	#else
		pthread_mutex_init(sm, NULL);
	#endif
}

void deleteSyncMechanism(SYNCMECHANISM* sm) {
	#ifdef _WIN32
		DeleteCriticalSection(sm);
	#else
		pthread_mutex_destroy(sm);
	#endif
}


void lockSyncMechanism(SYNCMECHANISM* sm) {
	#ifdef _WIN32
		EnterCriticalSection(sm);
	#else
		pthread_mutex_lock(sm);
	#endif
}

void unlockSyncMechanism(SYNCMECHANISM* sm) {
	#ifdef _WIN32
		LeaveCriticalSection(sm);
	#else
		pthread_mutex_unlock(sm);
	#endif
}


void initCondVar(CONDVAR* cv) {
	#ifdef _WIN32
		InitializeConditionVariable(cv);
	#else
		pthread_cond_init(cv, NULL);
	#endif
}

void deleteCondVar(CONDVAR* cv) {
	#ifdef _WIN32
	#else
		pthread_cond_destroy(cv);
	#endif
}

void waitSignalForCondVar(CONDVAR* cv, SYNCMECHANISM* sm, unsigned int time) {
	#ifdef _WIN32
		SleepConditionVariableCS(cv, sm, time);
	#else
		pthread_cond_wait(cv, sm);
	#endif
}

void wakeCondVar(CONDVAR* cv) {
	#ifdef _WIN32
		WakeConditionVariable(cv);
	#else
		pthread_cond_signal(cv);
	#endif
}


void sleeps(int milliseconds) {
	#ifdef _WIN32
		Sleep(milliseconds);
	#else
		usleep(milliseconds * 1000);
	#endif
}


void initSyncBarrier(SYNCBARRIER* sb, unsigned int count, unsigned int spinCount) {
	#ifdef _WIN32
		InitializeSynchronizationBarrier(sb, count, spinCount);
	#else
		pthread_barrier_init(sb, NULL, count);
	#endif
}

void waitSyncBarrier(SYNCBARRIER* sb) {
	#ifdef _WIN32
		EnterSynchronizationBarrier(sb, 0);
	#else
		pthread_barrier_wait(sb);
	#endif
}

void deleteSyncBarrier(SYNCBARRIER* sb) {
	#ifdef _WIN32
		DeleteSynchronizationBarrier(sb);
	#else
		pthread_barrier_destroy(sb);
	#endif
}

void atomAdd(atomLong* al, long l) {
	#ifdef _WIN32
		InterlockedAdd(al, l);
	#else
		atomic_fetch_add(al, l);
	#endif
	}