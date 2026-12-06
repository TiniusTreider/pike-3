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

#endif

