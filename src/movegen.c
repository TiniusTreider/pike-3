#include "movegen.h"
#include "log.h"
#include "board-struct.h"
#include "helpers.h"
#include "tables.h"
#include "config.h"

#include <stdio.h>

#if LOG_MOVEGEN

#define M_LOG(MESSAGE) LOG(MESSAGE)
#define M_LOG_BITBOARD(MESSAGE) LOG_BITBOARD(MESSAGE)

#else

#define M_LOG(MESSAGE)
#define M_LOG_BITBOARD(MESSAGE)

#endif

static inline p_bitboard get_bishop_moves(p_bitboard blockers, p_square square)
{
        const size_t index = ((blockers & BISHOP_MOVE_TABLE[square]) * BISHOP_MAGIC_NUMBERS[square]) >> BISHOP_MAGIC_SHIFTS[square];

        return BISHOP_MAGIC_TABLE[BISHOP_FANCY_TABLE[square] + index];
}

static inline p_bitboard get_rook_moves(p_bitboard blockers, p_square square)
{
        const size_t index = ((blockers & ROOK_MOVE_TABLE[square]) * ROOK_MAGIC_NUMBERS[square]) >> ROOK_MAGIC_SHIFTS[square];

        return ROOK_MAGIC_TABLE[ROOK_FANCY_TABLE[square] + index];
}

static inline size_t generate_quiet_moves(p_board board, p_move *moves)
{
        M_LOG("generate_quiet_moves (unfinished)");

        size_t move_count = 0;

        const int backward = board->stm == WHITE ? -8 : 8;

        M_LOG("generating pawn pushes");

        const p_bitboard pawns = board->bitboards[PIECE_WITH(PAWN, board->stm)];
        p_bitboard pushed_pawns = board->stm == WHITE ? pawns << 8 : pawns >> 8;
        BITBOARD_REMOVE_MASK(pushed_pawns, board->all_occupied);

        p_bitboard push_pawns = pushed_pawns & ~(RANK_1 | RANK_8);
        while (push_pawns != 0ULL)
        {
                const p_square square = CTZ(push_pawns);
                BITBOARD_REMOVE_BIT(push_pawns, square);

                moves[move_count++] = BUILD_MOVE(square + backward, square, MOVE_FLAG_NORMAL, KNIGHT);
                M_LOG("generated move");
        }

        p_bitboard promotion_pawns = pushed_pawns & (RANK_1 | RANK_8);
        while (promotion_pawns != 0ULL)
        {
                const p_square square = CTZ(promotion_pawns);
                BITBOARD_REMOVE_BIT(promotion_pawns, square);

                for (int i = 0; i < 4; i++)
                {
                        moves[move_count++] = BUILD_MOVE(square + backward, square, MOVE_FLAG_PROMOTION, KNIGHT + i);
                        M_LOG("generated move");
                }
        }

        p_bitboard double_pushed_pawns = board->stm == WHITE ? (pushed_pawns & RANK_3) << 8 : (pushed_pawns & RANK_6) >> 8;
        BITBOARD_REMOVE_MASK(double_pushed_pawns, board->all_occupied);

        while (double_pushed_pawns != 0ULL)
        {
                const p_square square = CTZ(double_pushed_pawns);
                BITBOARD_REMOVE_BIT(double_pushed_pawns, square);

                moves[move_count++] = BUILD_MOVE(square + backward * 2, square, MOVE_FLAG_NORMAL, KNIGHT);
                M_LOG("generated move");
        }

        M_LOG("generating knight hops");

        p_bitboard knights = board->bitboards[PIECE_WITH(KNIGHT, board->stm)];
        while (knights != 0ULL)
        {
                const p_square from = CTZ(knights);
                BITBOARD_REMOVE_BIT(knights, from);

                p_bitboard knight_hops = KNIGHT_MOVE_TABLE[from];
                BITBOARD_REMOVE_MASK(knight_hops, board->all_occupied);
                M_LOG_BITBOARD(knight_hops);
                while (knight_hops != 0ULL)
                {
                        const p_square to = CTZ(knight_hops);
                        BITBOARD_REMOVE_BIT(knight_hops, to);

                        moves[move_count++] = BUILD_MOVE(from, to, MOVE_FLAG_NORMAL, KNIGHT);
                        M_LOG("generated move");
                }
        }

        M_LOG("generating bishop / queen moves");

        const p_bitboard queens = board->bitboards[PIECE_WITH(QUEEN, board->stm)];
        p_bitboard bishops = board->bitboards[PIECE_WITH(BISHOP, board->stm)] | queens;
        while (bishops != 0ULL)
        {
                const p_square from = CTZ(bishops);
                BITBOARD_REMOVE_BIT(bishops, from);

                p_bitboard bishop_moves = get_bishop_moves(board->all_occupied, from);
                BITBOARD_REMOVE_MASK(bishop_moves, board->all_occupied);
                M_LOG_BITBOARD(board->all_occupied & BISHOP_MOVE_TABLE[from]);
                M_LOG_BITBOARD(bishop_moves);
                while (bishop_moves != 0ULL)
                {
                        const p_square to = CTZ(bishop_moves);
                        BITBOARD_REMOVE_BIT(bishop_moves, to);

                        moves[move_count++] = BUILD_MOVE(from, to, MOVE_FLAG_NORMAL, KNIGHT);
                        M_LOG("generated move");
                }
        }

        M_LOG("generating rook / queen moves");

        p_bitboard rooks = board->bitboards[PIECE_WITH(ROOK, board->stm)] | queens;
        while (rooks != 0ULL)
        {
                const p_square from = CTZ(rooks);
                BITBOARD_REMOVE_BIT(rooks, from);

                p_bitboard rook_moves = get_rook_moves(board->all_occupied, from);
                BITBOARD_REMOVE_MASK(rook_moves, board->all_occupied);
                M_LOG_BITBOARD(board->all_occupied & ROOK_MOVE_TABLE[from]);
                M_LOG_BITBOARD(rook_moves);
                while (rook_moves != 0ULL)
                {
                        const p_square to = CTZ(rook_moves);
                        BITBOARD_REMOVE_BIT(rook_moves, to);

                        moves[move_count++] = BUILD_MOVE(from, to, MOVE_FLAG_NORMAL, KNIGHT);
                        M_LOG("generated move");
                }
        }

        return move_count;
}

static inline size_t generate_capture_moves(p_board board, p_move *moves)
{
        M_LOG("generate_capture_moves (unfinished)");

        size_t move_count = 0;

        const int backward = board->stm == WHITE ? -8 : 8;

        const p_bitboard enemy = board->occupied[!board->stm];

        M_LOG("generating pawn captures");

        const p_bitboard pawns = board->bitboards[PIECE_WITH(PAWN, board->stm)];
        p_bitboard left_pawns = board->stm == WHITE ? pawns << 7 : pawns >> 9;
        BITBOARD_REMOVE_MASK(left_pawns, FILE_H | ~enemy);
        p_bitboard right_pawns = board->stm == WHITE ? pawns << 9 : pawns >> 7;
        BITBOARD_REMOVE_MASK(right_pawns, FILE_A | ~enemy);

        p_bitboard left_pawns_normal = left_pawns & ~(RANK_1 | RANK_8);
        while (left_pawns_normal != 0ULL)
        {
                const p_square square = CTZ(left_pawns_normal);
                BITBOARD_REMOVE_BIT(left_pawns_normal, square);

                moves[move_count++] = BUILD_MOVE(square + backward + 1, square, MOVE_FLAG_NORMAL, KNIGHT);
                M_LOG("generated move");
        }

        p_bitboard left_pawns_promotion = left_pawns & (RANK_1 | RANK_8);
        while (left_pawns_promotion != 0ULL)
        {
                const p_square square = CTZ(left_pawns_promotion);
                BITBOARD_REMOVE_BIT(left_pawns_promotion, square);

                for (int i = 0; i < 4; i++)
                {
                        moves[move_count++] = BUILD_MOVE(square + backward + 1, square, MOVE_FLAG_PROMOTION, KNIGHT + i);
                        M_LOG("generated move");
                }
        }

        p_bitboard right_pawns_normal = right_pawns & ~(RANK_1 | RANK_8);
        while (right_pawns_normal != 0ULL)
        {
                const p_square square = CTZ(right_pawns_normal);
                BITBOARD_REMOVE_BIT(right_pawns_normal, square);

                moves[move_count++] = BUILD_MOVE(square + backward - 1, square, MOVE_FLAG_NORMAL, KNIGHT);
                M_LOG("generated move");
        }

        p_bitboard right_pawns_promotion = right_pawns & (RANK_1 | RANK_8);
        while (right_pawns_promotion != 0ULL)
        {
                const p_square square = CTZ(right_pawns_promotion);
                BITBOARD_REMOVE_BIT(right_pawns_promotion, square);

                for (int i = 0; i < 4; i++)
                {
                        moves[move_count++] = BUILD_MOVE(square + backward - 1, square, MOVE_FLAG_PROMOTION, KNIGHT + i);
                        M_LOG("generated move");
                }
        }

        M_LOG("generating en passant");

        if (board->eps != NO_SQUARE) {
                p_bitboard ep_left = 1ULL << (board->eps + (board->stm == WHITE ? -9 : 7));
                BITBOARD_REMOVE_MASK(ep_left, FILE_A | ~pawns);
                if (ep_left != 0ULL) {
                        moves[move_count++] = BUILD_MOVE(CTZ(ep_left), board->eps, MOVE_FLAG_EN_PASSANT, KNIGHT);
                        M_LOG("generated move");
                }

                p_bitboard ep_right = 1ULL << (board->eps + (board->stm == WHITE ? -7 : 9));
                BITBOARD_REMOVE_MASK(ep_right, FILE_H | ~pawns);
                if (ep_right != 0ULL) {
                        moves[move_count++] = BUILD_MOVE(CTZ(ep_right), board->eps, MOVE_FLAG_EN_PASSANT, KNIGHT);
                        M_LOG("generated move");
                }
        }

        M_LOG("generating knight captures");

        p_bitboard knights = board->bitboards[PIECE_WITH(KNIGHT, board->stm)];
        while (knights != 0ULL)
        {
                const p_square from = CTZ(knights);
                BITBOARD_REMOVE_BIT(knights, from);

                p_bitboard knight_hops = KNIGHT_MOVE_TABLE[from];
                BITBOARD_REMOVE_MASK(knight_hops, ~enemy);
                M_LOG_BITBOARD(knight_hops);
                while (knight_hops != 0ULL)
                {
                        const p_square to = CTZ(knight_hops);
                        BITBOARD_REMOVE_BIT(knight_hops, to);

                        moves[move_count++] = BUILD_MOVE(from, to, MOVE_FLAG_NORMAL, KNIGHT);
                        M_LOG("generated move");
                }
        }

        M_LOG("generating bishop / queen captures");

        const p_bitboard queens = board->bitboards[PIECE_WITH(QUEEN, board->stm)];
        p_bitboard bishops = board->bitboards[PIECE_WITH(BISHOP, board->stm)] | queens;
        while (bishops != 0ULL)
        {
                const p_square from = CTZ(bishops);
                BITBOARD_REMOVE_BIT(bishops, from);

                p_bitboard bishop_moves = get_bishop_moves(board->all_occupied, from);
                bishop_moves &= enemy;
                M_LOG_BITBOARD(board->all_occupied & BISHOP_MOVE_TABLE[from]);
                M_LOG_BITBOARD(bishop_moves);
                while (bishop_moves != 0ULL)
                {
                        const p_square to = CTZ(bishop_moves);
                        BITBOARD_REMOVE_BIT(bishop_moves, to);

                        moves[move_count++] = BUILD_MOVE(from, to, MOVE_FLAG_NORMAL, KNIGHT);
                        M_LOG("generated move");
                }
        }

        M_LOG("generating rook / queen  captures");

        p_bitboard rooks = board->bitboards[PIECE_WITH(ROOK, board->stm)] | queens;
        while (rooks != 0ULL)
        {
                const p_square from = CTZ(rooks);
                BITBOARD_REMOVE_BIT(rooks, from);

                p_bitboard rook_moves = get_rook_moves(board->all_occupied, from);
                rook_moves &= enemy;
                M_LOG_BITBOARD(board->all_occupied & ROOK_MOVE_TABLE[from]);
                M_LOG_BITBOARD(rook_moves);
                while (rook_moves != 0ULL)
                {
                        const p_square to = CTZ(rook_moves);
                        BITBOARD_REMOVE_BIT(rook_moves, to);

                        moves[move_count++] = BUILD_MOVE(from, to, MOVE_FLAG_NORMAL, KNIGHT);
                        M_LOG("generated move");
                }
        }

        return move_count;
}

static inline size_t generate_evasion_moves(p_board board, p_move *moves)
{
        M_LOG("generate_evasion_moves (stub)");

        (void)board;
        (void)moves;

        size_t move_count = 0;

        return move_count;
}

size_t generate_moves(p_board board, p_move_type type, p_move *moves)
{
        M_LOG("generate_moves");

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

