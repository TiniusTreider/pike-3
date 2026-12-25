#ifndef MOVE_H
#define MOVE_H

#include <stdint.h>

#define MOVE_FLAG_NORMAL 0b00
#define MOVE_FLAG_PROMOTION 0b01
#define MOVE_FLAG_EN_PASSANT 0b10
#define MOVE_FLAG_CASTLING 0b11
typedef uint16_t p_move; // [ 15-10 from ][ 9-8 flags ][ 7-6 promotion ][ 5-0 to ]

#define MOVE_FROM(MOVE) ((MOVE) >> 10)
#define MOVE_FLAG(MOVE) (((MOVE) & 0000001100000000) >> 8)
#define MOVE_PROMOTION(MOVE) ((((MOVE) & 0b0000000011000000) >> 6) + KNIGHT)
#define MOVE_TO(MOVE) ((MOVE) & 0b0000000000111111)

#define NULL_MOVE 0b0000000000000000
#define BUILD_MOVE(FROM, TO, FLAG, PROMOTION) (((FROM) << 10) | (TO) | ((FLAG) << 8) | ((PROMOTION - KNIGHT) << 6))

char *move_string(p_move move);

#endif

