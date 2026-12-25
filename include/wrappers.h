#ifndef WRAPPERS_H
#define WRAPPERS_H

#ifdef _WIN32

#include <windows.h>
#include <process.h>

typedef HANDLE p_thread;
typedef CRITICAL_SECTION p_mutex;
typedef HANDLE p_semaphore;

#else

#include <pthread.h>
#include <semaphore.h>

typedef pthread_t p_thread;
typedef pthread_mutex_t p_mutex;
typedef sem_t p_semaphore;

#endif

void init_thread(p_thread *restrict thread, void *(*function)(void*), void *restrict arg);
void clean_thread(p_thread *thread);

void init_mutex(p_mutex *mutex);
void clean_mutex(p_mutex *mutex);
void lock_mutex(p_mutex *mutex);
void unlock_mutex(p_mutex *mutex);

void init_semaphore(p_semaphore *semaphore);
void clean_semaphore(p_semaphore *semaphore);
void post_semaphore(p_semaphore *semaphore);
void wait_semaphore(p_semaphore *semaphore);

char *p_strtok_r(char *string, char *delim, char **saveptr);

size_t get_time(void);

#define MS_IN_S 1000

#endif

