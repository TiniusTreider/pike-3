#include "movegen.h"
#include "log.h"
#include "board-struct.h"
#include "helpers.h"

static inline size_t generate_quiet_moves(p_board board, p_move *moves)
{
        LOG("generate_quiet_moves");

        size_t move_count = 0;

        const int backward = board->stm == WHITE ? -8 : 8;

        LOG("generating pawn pushes");

        p_bitboard pawns = board->bitboards[PIECE_WITH(PAWN, board->stm)];
        p_bitboard pushed_pawns = board->stm == WHITE ? pawns << 8 : pawns >> 8;
        BITBOARD_REMOVE_MASK(pushed_pawns, board->all_occupied);

        p_bitboard push_pawns = pushed_pawns & ~(RANK_1 | RANK_8);
        while (push_pawns != 0ULL) {
                const p_square square = CTZ(push_pawns);
                BITBOARD_REMOVE_BIT(push_pawns, square);

                moves[move_count++] = BUILD_MOVE(square + backward, square, MOVE_FLAG_NORMAL, KNIGHT);
        }

        p_bitboard promotion_pawns = pushed_pawns & (RANK_1 | RANK_8);
        while (promotion_pawns != 0ULL) {
                const p_square square = CTZ(promotion_pawns);
                BITBOARD_REMOVE_BIT(promotion_pawns, square);

                for (int i = 0; i < 4; i++) {
                        moves[move_count++] = BUILD_MOVE(square + backward, square, MOVE_FLAG_PROMOTION, i);
                }
        }

        p_bitboard double_pushed_pawns = board->stm == WHITE ? (pushed_pawns & RANK_3) << 8 : (pushed_pawns & RANK_6) >> 8;
        BITBOARD_REMOVE_MASK(double_pushed_pawns, board->all_occupied);

        while (double_pushed_pawns != 0ULL) {
                const p_square square = CTZ(double_pushed_pawns);
                BITBOARD_REMOVE_BIT(double_pushed_pawns, square);

                moves[move_count++] = BUILD_MOVE(square + backward * 2, square, MOVE_FLAG_NORMAL, KNIGHT);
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

