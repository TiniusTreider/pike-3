#ifndef MOVEGEN_H
#define MOVEGEN_H

#include "board.h"
#include "move.h"

#include <stddef.h>

typedef enum {
        CAPTURE, QUIET, EVASION, ALL
} p_move_type;

size_t generate_moves(p_board board, p_move_type type, p_move *moves);

#endif

