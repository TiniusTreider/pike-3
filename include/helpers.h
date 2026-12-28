#ifndef HELPERS_H
#define HELPERS_H

#include "def.h"

#define MAX(A, B) ((A) > (B) ? (A) : (B))
#define MIN(A, B) ((A) < (B) ? (A) : (B))

#define ELEMENTS_OF(ARRAY) (sizeof(ARRAY) / sizeof(ARRAY[0]))

#define BITBOARD_ADD_BIT(BITBOARD, BIT) do { BITBOARD |= 1ULL << (BIT); } while (0)
#define BITBOARD_REMOVE_BIT(BITBOARD, BIT) do { BITBOARD &= ~(1ULL << (BIT)); } while (0)
#define BITBOARD_ADD_MASK(BITBOARD, MASK) do { BITBOARD |= (MASK); } while (0)
#define BITBOARD_REMOVE_MASK(BITBOARD, MASK) do { BITBOARD &= ~(MASK); } while (0)

p_square invert_square(p_square square);
p_square file_rank_square(p_square file, p_square rank);

#define CTZ(ULL) __builtin_ctzll(ULL)
#define CLZ(ULL) __builtin_clzll(ULL)
#define POP(ULL) __builtin_popcountll(ULL)

#endif

