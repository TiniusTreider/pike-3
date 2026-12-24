#ifndef LOG_H
#define LOG_H

#ifdef LOGGING

#include <stdio.h>
#include <inttypes.h>
#define LOG(MESSAGE) do { fprintf(stderr, "LOG: " MESSAGE "\n"); } while (0)
#define LOG_BITBOARD(NAME, BITBOARD) do { fprintf(stderr, "LOG: " NAME ": %016" PRIX64 "\n", BITBOARD); } while (0)

#else

#define LOG(MESSAGE)
#define LOG_BITBOARD(NAME, BITBOARD)

#endif

#endif

