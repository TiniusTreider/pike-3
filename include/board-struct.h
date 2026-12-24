#ifndef BOARD_STRUCT_H
#define BOARD_STRUCT_H

#include "def.h"

#include <stddef.h>

struct p_board_struct {
        p_piece mailbox[64];
        p_bitboard bitboards[12];
        p_bitboard occupied[2];
        p_bitboard all_occupied;

        p_color stm;

        p_rights castling_rights;

        p_square eps;

        size_t halfmoves;

        size_t fullmoves;
};

#endif

