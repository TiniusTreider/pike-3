#define _POSIX_C_SOURCE 200809L

#include "wrappers.h"
#include "error.h"
#include "log.h"

#include <string.h>

#ifdef _WIN32

#error windows support unfinished

#else

#include "errno.h"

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

void init_semaphore(p_semaphore *sem) {
        LOG("init_semaphore");

        if (sem_init(sem, 0, 0) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void clean_semaphore(p_semaphore *sem) {
        LOG("clean_semaphore");

        if (sem_destroy(sem) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void post_semaphore(p_semaphore *sem) {
        LOG("post_semaphore");

        if (sem_post(sem) != 0) {
                error(ERROR_NONZ_OUT);
        }
}

void wait_semaphore(p_semaphore *sem) {
        LOG("wait_semaphore");

        while (sem_wait(sem) != 0)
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

#endif

