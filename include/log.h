#ifndef LOG_H
#define LOG_H

#define LOGGING 1

#if LOGGING

#include <stdio.h>
#define LOG(MESSAGE) do { fprintf(stderr, "LOG: " MESSAGE "\n"); } while (0)

#else

#define LOG(MESSAGE)

#endif

#endif

