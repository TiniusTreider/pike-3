#include "error.h"

#include <stdlib.h>
#include <stdio.h>

#define ERRORS X(ERROR_ZERO_IN) X(ERROR_ZERO_OUT) X(ERROR_NULL_IN) X(ERROR_NULL_OUT) X(ERROR_NONZ_OUT) X(ERROR_GENERAL)

void error(int code)
{
        switch (code) {

#define X(ERROR) case ERROR: fprintf(stderr, "ERROR: " #ERROR "\n"); break;

                ERRORS

#undef ERRORS

        }

        exit(EXIT_FAILURE);
}

#undef ERRORS

