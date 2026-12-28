#ifndef TABLES_H
#define TABLES_H

#include "def.h"

#include <stddef.h>

extern const p_bitboard KNIGHT_MOVE_TABLE[64];
extern const p_bitboard KING_MOVE_TABLE[64];
extern const p_bitboard BISHOP_MOVE_TABLE[64];
extern const p_bitboard ROOK_MOVE_TABLE[64];

extern const p_bitboard BISHOP_MAGIC_NUMBERS[64];
extern const p_square BISHOP_MAGIC_SHIFTS[64];
extern const p_bitboard ROOK_MAGIC_NUMBERS[64];
extern const p_square ROOK_MAGIC_SHIFTS[64];

extern size_t BISHOP_FANCY_TABLE[64];
extern p_bitboard *BISHOP_MAGIC_TABLE;
extern size_t ROOK_FANCY_TABLE[64];
extern p_bitboard *ROOK_MAGIC_TABLE;

void init_magics(void);
void clean_magics(void);

#endif

