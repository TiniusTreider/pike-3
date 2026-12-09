#ifndef MOVEGEN_H
#define MOVEGEN_H

#include "board.h"
#include "move.h"

#include <stddef.h>

size_t generate_quiet_moves(p_board board, p_move *buffer);
size_t generate_capture_moves(p_board board, p_move *buffer);

#endif

