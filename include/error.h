#ifndef ERROR_H
#define ERROR_H

#include <stdio.h>
#include <stdlib.h>

#define ERROR_ZERO_IN 0
#define ERROR_ZERO_OUT 1
#define ERROR_NULL_IN 2
#define ERROR_NULL_OUT 3
#define ERROR_NONZ_OUT 4
#define ERROR_GENERAL 5

#define ERRORS ERROR_X(ERROR_ZERO_IN) ERROR_X(ERROR_ZERO_OUT) ERROR_X(ERROR_NULL_IN) ERROR_X(ERROR_NULL_OUT) ERROR_X(ERROR_NONZ_OUT) ERROR_X(ERROR_GENERAL)
#define ERROR_X(ERROR) case ERROR: fprintf(stderr, "ERROR (%s:%d): " #ERROR "\n", __FILE__, __LINE__); break;

#define ERROR(MESSAGE) do { \
        switch (MESSAGE) { \
                ERRORS \
        } \
        exit(EXIT_FAILURE); \
} while (0)

#endif

