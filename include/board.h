#ifndef BOARD_H
#define BOARD_H

#include "move.h"
#include "def.h"

struct p_board_struct;
typedef struct p_board_struct *p_board;

#define STARTPOS_FEN "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
#define KIWIPETE_FEN "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"

p_board init_board(void);
void clean_board(p_board board);

void set_board(p_board restrict board, char *restrict fen);

typedef struct {
        p_piece captured;
        p_square eps;
} p_unmake;
p_unmake make_move(p_board board, p_move move);
void unmake_move(p_board board, p_move move, p_unmake data);

p_move parse_move(p_board board, char *string);
bool is_move_legal(p_board board, p_move move);

void draw_board(p_board board);

#endif

