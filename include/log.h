#ifndef LOG_H
#define LOG_H

#ifdef LOGGING

#include <stdio.h>
#include <inttypes.h>
#define LOG(MESSAGE) do { fprintf(stderr, "LOG: " MESSAGE "\n"); } while (0)
#define LOG_BITBOARD(BITBOARD) do { fprintf(stderr, "LOG: " #BITBOARD ": %016" PRIX64 "\n", BITBOARD); } while (0)

#else

#define LOG(MESSAGE)
#define LOG_BITBOARD(BITBOARD)

#endif

#endif

