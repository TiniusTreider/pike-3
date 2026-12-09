#ifndef LOG_H
#define LOG_H

#ifdef LOGGING

#include <stdio.h>
#define LOG(MESSAGE) do { fprintf(stderr, "LOG: " MESSAGE "\n"); } while (0)

#else

#define LOG(MESSAGE)

#endif

#endif

