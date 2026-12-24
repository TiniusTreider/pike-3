#ifndef DEF_H
#define DEF_H

#include <stdint.h>

typedef enum {
        WHITE, BLACK, NO
} p_color;
typedef enum {
        W_PAWN, W_KNIGHT, W_BISHOP, W_ROOK, W_QUEEN, W_KING,
        B_PAWN, B_KNIGHT, B_BISHOP, B_ROOK, B_QUEEN, B_KING,
        EMPTY
} p_piece;
typedef enum {
        PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} p_piece_type;

#define PIECE_OF(PIECE) ((PIECE) % 6)
#define COLOR_OF(PIECE) ((PIECE) / 6)

#define PIECE_WITH(PIECE, COLOR) ((PIECE) + (COLOR) * 6)

#define FILE_OF(SQUARE) ((SQUARE) % 8)
#define RANK_OF(SQUARE) ((SQUARE) / 8)
#define SQUARE_COLOR(SQUARE) ((FILE_OF(SQUARE) + RANK_OF(SQUARE)) % 2)

typedef uint64_t p_bitboard;

#define RIGHTS_WK 0b00000001
#define RIGHTS_WQ 0b00000010
#define RIGHTS_BK 0b00000100
#define RIGHTS_BQ 0b00001000
typedef uint8_t p_rights;

#define NO_SQUARE 64
typedef uint8_t p_square;

#define FILE_A 0x0101010101010101ULL
#define FILE_B FILE_A >> 1
#define FILE_C FILE_B >> 1
#define FILE_D FILE_C >> 1
#define FILE_E FILE_D >> 1
#define FILE_F FILE_E >> 1
#define FILE_G FILE_F >> 1
#define FILE_H FILE_G >> 1

#define RANK_1 0xFFULL
#define RANK_2 RANK_1 >> 8
#define RANK_3 RANK_2 >> 8
#define RANK_4 RANK_3 >> 8
#define RANK_5 RANK_4 >> 8
#define RANK_6 RANK_5 >> 8
#define RANK_7 RANK_6 >> 8
#define RANK_8 RANK_7 >> 8

#endif

