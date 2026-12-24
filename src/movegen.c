#include "movegen.h"
#include "log.h"
#include "board-struct.h"
#include "helpers.h"

static inline size_t generate_quiet_moves(p_board board, p_move *moves)
{
        LOG("generate_quiet_moves");

        size_t move_count = 0;

        //const p_bitboard friendly = board->occupied[board->stm];
        //const p_bitboard enemy = board->occupied[!board->stm];

        const p_square backward = board->stm == WHITE ? (p_square)(-8) : 8;

        LOG("generating pawn pushes");

        p_bitboard pawns = board->bitboards[PIECE_WITH(PAWN, board->stm)];
        BITBOARD_REMOVE_MASK(pawns, RANK_1 | RANK_8);
        p_bitboard pushed_pawns = board->stm == WHITE ? pawns >> 8 : pawns << 8;
        BITBOARD_REMOVE_MASK(pushed_pawns, board->all_occupied);

        LOG_BITBOARD("pawns", pawns);
        LOG_BITBOARD("pawns", pushed_pawns);

        while (pushed_pawns != 0ULL) {
                const p_square square = CTZ(pushed_pawns);
                BITBOARD_REMOVE_BIT(pushed_pawns, square);

                moves[move_count++] = BUILD_MOVE(square + backward, square, MOVE_FLAG_NORMAL, 0);
        }

        return move_count;
}

static inline size_t generate_capture_moves(p_board board, p_move *moves)
{
        LOG("generate_capture_moves (stub)");

        (void)board;
        (void)moves;

        size_t move_count = 0;

        return move_count;
}

static inline size_t generate_evasion_moves(p_board board, p_move *moves)
{
        LOG("generate_evasion_moves (stub)");

        (void)board;
        (void)moves;

        size_t move_count = 0;

        return move_count;
}

size_t generate_moves(p_board board, p_move_type type, p_move *moves)
{
        LOG("generate_moves");

        size_t move_count = 0;

        if (type == QUIET || type == ALL) {
                move_count += generate_quiet_moves(board, moves);
        }
        if (type == CAPTURE || type == ALL) {
                move_count += generate_capture_moves(board, moves + move_count);
        }
        if (type == EVASION || type == ALL) {
                move_count += generate_evasion_moves(board, moves + move_count);
        }

        return move_count;
}

