#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "wrappers.h"
#include "error.h"
#include "log.h"

#include <string.h>
#include <stdint.h>

#ifdef _WIN32

#include "memory.h"

#include <stdlib.h>
#include <limits.h>

typedef struct {
        void *(*function)(void *);
        void *arg;
} thread_args;

static unsigned __stdcall thread_entry(void *ptr)
{
        thread_args *args = ptr;
        void *(*function)(void *) = args->function;
        void *arg = args->arg;

        free(args);
        function(arg);

        return 0;
}

void init_thread(p_thread *thread, void *(*function)(void *), void *arg)
{
        LOG("init_thread");

        thread_args *args = p_malloc(sizeof(*args));

        args->function = function;
        args->arg = arg;

        *thread = (HANDLE)_beginthreadex(NULL, 0, thread_entry, args, 0, NULL);

        if (*thread == 0) {
                free(args);
                error(ERROR_ZERO_OUT);
        }
}

void clean_thread(p_thread *thread)
{
        LOG("clean_thread");

        if (WaitForSingleObject(*thread, INFINITE) != WAIT_OBJECT_0) {
                error(ERROR_GENERAL);
        }

        if (CloseHandle(*thread) == 0) {
                error(ERROR_ZERO_OUT);
        }
        *thread = NULL;
}

void init_mutex(p_mutex *mutex)
{
        LOG("init_mutex");

        if (InitializeCriticalSectionEx(mutex, 0, 0) == 0) {
                error(ERROR_ZERO_OUT);
        }
}

void clean_mutex(p_mutex *mutex)
{
        LOG("clean_mutex");

        DeleteCriticalSection(mutex);
}

void lock_mutex(p_mutex *mutex)
{
        LOG("lock_mutex");

        EnterCriticalSection(mutex);
}

void unlock_mutex(p_mutex *mutex)
{
        LOG("unlock_mutex");

        LeaveCriticalSection(mutex);
}

void init_semaphore(p_semaphore *semaphore)
{
        LOG("init_semaphore");

        *semaphore = CreateSemaphoreA(NULL, 0, LONG_MAX, NULL);
        if (*semaphore == 0) {
                error(ERROR_ZERO_OUT);
        }
}

void clean_semaphore(p_semaphore *semaphore)
{
        LOG("clean_semaphore");

        if (CloseHandle(*semaphore) == 0) {
                error(ERROR_ZERO_OUT);
        }
        *semaphore = NULL;
}

void post_semaphore(p_semaphore *semaphore)
{
        LOG("post_semaphore");

        if (ReleaseSemaphore(*semaphore, 1, NULL) == 0) {
                error(ERROR_ZERO_OUT);
        }
}

void wait_semaphore(p_semaphore *semaphore)
{
        LOG("wait_semaphore");

        if (WaitForSingleObject(*semaphore, INFINITE) != WAIT_OBJECT_0) {
                error(ERROR_GENERAL);
        }
}

char *p_strtok_r(char *string, char *delim, char **saveptr)
{
        return strtok_s(string, delim, saveptr);
}

uint64_t get_time(void)
{
        static LARGE_INTEGER frequency;
        LARGE_INTEGER counter;

        if (frequency.QuadPart == 0) {
                if (!QueryPerformanceFrequency(&frequency)) {
                        error(ERROR_ZERO_OUT);
                }
        }

        if (QueryPerformanceCounter(&counter) == 0) {
                error(ERROR_ZERO_OUT);
        }

        return (uint64_t)(
                (counter.QuadPart * 1000ULL) / frequency.QuadPart
        );
}

#else

#include "errno.h"
#include "time.h"

void init_thread(p_thread *restrict thread, void *(*function)(void*), void *restrict arg)
{
        LOG("init_thread");

        if (pthread_create(thread, NULL, function, arg) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void clean_thread(p_thread *thread)
{
        LOG("clean_thread");

        if (pthread_join(*thread, NULL) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void init_mutex(p_mutex *mutex) {
        LOG("init_mutex");

        if (pthread_mutex_init(mutex, NULL) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void clean_mutex(p_mutex *mutex) {
        LOG("clean_mutex");

        if (pthread_mutex_destroy(mutex) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void lock_mutex(p_mutex *mutex) {
        LOG("lock_mutex");

        if (pthread_mutex_lock(mutex) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void unlock_mutex(p_mutex *mutex) {
        LOG("unlock_mutex");

        if (pthread_mutex_unlock(mutex) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void init_semaphore(p_semaphore *semaphore) {
        LOG("init_semaphore");

        if (sem_init(semaphore, 0, 0) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void clean_semaphore(p_semaphore *semaphore) {
        LOG("clean_semaphore");

        if (sem_destroy(semaphore) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void post_semaphore(p_semaphore *semaphore) {
        LOG("post_semaphore");

        if (sem_post(semaphore) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void wait_semaphore(p_semaphore *semaphore) {
        LOG("wait_semaphore");

        while (sem_wait(semaphore) != 0)
        {
                if (errno != EINTR) {
                        error(ERROR_GENERAL);
                }
        }
}

char *p_strtok_r(char *string, char *delim, char **saveptr)
{
        return strtok_r(string, delim, saveptr);
}

uint64_t get_time(void)
{
        struct timespec ts;

        clock_gettime(CLOCK_MONOTONIC, &ts);

        return (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)ts.tv_nsec / 1000000ULL;
}

#endif

