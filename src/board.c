#include "board.h"
#include "board-struct.h"
#include "memory.h"
#include "helpers.h"
#include "log.h"
#include "wrappers.h"
#include "error.h"
#include "config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

p_board init_board(void)
{
        LOG("init_board");

        p_board board = p_malloc(sizeof(struct p_board_struct));

        set_board(board, STARTPOS_FEN);

        return board;
}

#define DELIM " \t\r\n"

void set_board(p_board board, char *fen)
{
        LOG("init_board");

        if (board == NULL) {
                LOG("set_board received NULL board");
                return;
        }
        if (fen == NULL) {
                LOG("set_board received NULL fen");
                return;
        }

        char fen_copy[256];
        const size_t fen_length = strlen(fen);
        if (fen_length + 1 > sizeof(fen_copy)) {
                LOG("set_board received fen over max length");
                return;
        }
        memcpy(fen_copy, fen, fen_length + 1);

        char *strtok_ptr;

        const char *segment_1 = p_strtok_r(fen_copy, DELIM, &strtok_ptr); // Piece placement
        if (segment_1 == NULL) {
                LOG("set_board received fen with a missing first segment");
                return;
        }
        const size_t segment_1_length = strlen(segment_1);

        for (p_square s = 0; s < 64; s++)
        {
                board->mailbox[s] = EMPTY;
        }
        for (size_t i = 0; i < 12; i++)
        {
                board->bitboards[i] = 0ULL;
        }
        board->occupied[0] = 0ULL;
        board->occupied[1] = 0ULL;
        board->all_occupied = 0ULL;

        size_t index = 0;
        for (p_square s = 0; s < 64; s++)
        {

segment_1_loop:

                if (index >= segment_1_length) {
                        LOG("set_board received fen with too long first segment");
                        return;
                }

                p_piece piece;
                const char letter = segment_1[index++];
                switch (letter) {
                        case 'P': piece = W_PAWN; break;
                        case 'N': piece = W_KNIGHT; break;
                        case 'B': piece = W_BISHOP; break;
                        case 'R': piece = W_ROOK; break;
                        case 'Q': piece = W_QUEEN; break;
                        case 'K': piece = W_KING; break;
                        case 'p': piece = B_PAWN; break;
                        case 'n': piece = B_KNIGHT; break;
                        case 'b': piece = B_BISHOP; break;
                        case 'r': piece = B_ROOK; break;
                        case 'q': piece = B_QUEEN; break;
                        case 'k': piece = B_KING; break;

                        case '/': goto segment_1_loop;
                        case '\0': LOG("set_board received fen with a truncated first segment"); return;

                        default: {
                                if (letter >= '1' && letter <= '8') {
                                        s += letter - '1';
                                        continue;
                                } else {
                                        LOG("set_board received fen with an unrecognized character in first segment");
                                        return;
                                }
                        }
                }

                board->mailbox[invert_square(s)] = piece;
                BITBOARD_ADD_BIT(board->bitboards[piece], invert_square(s));
                BITBOARD_ADD_BIT(board->occupied[COLOR_OF(piece)], invert_square(s));
                BITBOARD_ADD_BIT(board->all_occupied, invert_square(s));
        }

        const char *segment_2 = p_strtok_r(NULL, DELIM, &strtok_ptr); // Side to move
        if (segment_2 == NULL) {
                LOG("set_board received fen with a missing second segment");
                return;
        }

        const char letter = segment_2[0];
        if (letter == 'w') {
                board->stm = WHITE;
        } else if (letter == 'b') {
                board->stm = BLACK;
        } else {
                LOG("set_board received fen witha an unrecognized second segment");
                return;
        }

        const char *segment_3 = p_strtok_r(NULL, DELIM, &strtok_ptr); // Castling rights
        if (segment_3 == NULL) {
                LOG("set_board received fen with a missing third segment");
                return;
        }
        const size_t segment_3_length = strlen(segment_3);

        board->castling_rights = 0;

        for (size_t i = 0; i < MIN(4, segment_3_length); i++) {
                switch (segment_3[i]) {
                        case 'k': board->castling_rights |= RIGHTS_BK; break;
                        case 'q': board->castling_rights |= RIGHTS_BQ; break;
                        case 'K': board->castling_rights |= RIGHTS_WK; break;
                        case 'Q': board->castling_rights |= RIGHTS_WQ; break;

                        case '\0': goto segment_4;

                        default: LOG("set_board received fen with an unrecognized character in third segment"); return;
                }
        }

segment_4:

        const char *segment_4 = p_strtok_r(NULL, DELIM, &strtok_ptr); // EP square
        if (segment_4 == NULL) {
                LOG("set_board received fen with a missing fourth segment");
                return;
        }

        if (segment_4[0] == '-') {
                board->eps = NO_SQUARE;
        } else {
                if (strlen(segment_4) < 2) {
                        LOG("set_board received fen with a truncated fourth segment");
                        return;
                }

                const p_square file = segment_4[0] - 'a';
                const p_square rank = segment_4[1] - '1';
                if (file > 7 || rank > 7) {
                        LOG("set_board received fen with an unrecognized character in fourth segment");
                        return;
                }
                board->eps = file_rank_square(file, rank);
        }

        const char *segment_5 = p_strtok_r(NULL, DELIM, &strtok_ptr); // Halfmove clock
        if (segment_5 == NULL) {
                LOG("set_board received fen with a missing fifth segment");
                return;
        }

        char *endptr;
        board->halfmoves = strtoull(segment_5, &endptr, 10);
        if (endptr == segment_5) {
                LOG("set_board received fen with an unrecognized fifth segment");
                return;
        }

        const char *segment_6 = p_strtok_r(NULL, DELIM, &strtok_ptr); // Fullmove counter
        if (segment_6 == NULL) {
                LOG("set_board received fen with a missing sixth segment");
                return;
        }

        board->fullmoves = strtoull(segment_6, &endptr, 10);
        if (endptr == segment_6) {
                LOG("set_board received fen with an unrecognized sixth segment");
                return;
        }
}

void clean_board(p_board board)
{
        LOG("clean_board");

        free(board);
}

#if LOG_MOVE_MAKING

#define M_LOG(MESSAGE) LOG(MESSAGE)
#define M_LOG_BITBOARD(BITBOARD) LOG_BITBOARD(BITBOARD)

#else

#define M_LOG(MESSAGE)
#define M_LOG_BITBOARD(BITBOARD)

#endif

static constexpr int BEHIND[2] = { -8, 8 };

#define LONG_CASTLE_MASK 0x0900000000000009
#define SHORT_CASTLE_MASK 0xA0000000000000A0
static constexpr p_square LONG_CASTLE_ROOK_BEFORE[2] = { 0, 56 };
static constexpr p_square LONG_CASTLE_ROOK_AFTER[2] = { 3, 59 };
static constexpr p_square SHORT_CASTLE_ROOK_BEFORE[2] = { 7, 63 };
static constexpr p_square SHORT_CASTLE_ROOK_AFTER[2] = { 5, 61 };

p_unmake make_move(p_board board, p_move move)
{
        LOG("make_move (unfinished)");

        const p_piece from = board->mailbox[MOVE_FROM(move)];
        const p_piece to = board->mailbox[MOVE_TO(move)];

        const p_unmake data = (p_unmake){
                .captured = to,
                .eps = board->eps
        };

        BITBOARD_REMOVE_BIT(board->bitboards[from], MOVE_FROM(move));
        BITBOARD_ADD_BIT(board->bitboards[from], MOVE_TO(move));
        if (to != EMPTY) {
                BITBOARD_REMOVE_BIT(board->bitboards[to], MOVE_TO(move));
        }

        BITBOARD_REMOVE_BIT(board->occupied[board->stm], MOVE_FROM(move));
        BITBOARD_ADD_BIT(board->occupied[board->stm], MOVE_TO(move));
        BITBOARD_REMOVE_BIT(board->occupied[!board->stm], MOVE_TO(move));

        BITBOARD_REMOVE_BIT(board->all_occupied, MOVE_FROM(move));
        BITBOARD_ADD_BIT(board->all_occupied, MOVE_TO(move));

        board->mailbox[MOVE_FROM(move)] = EMPTY;
        board->mailbox[MOVE_TO(move)] = from;

        switch (MOVE_FLAG(move)) {
                case MOVE_FLAG_NORMAL: break;

                case MOVE_FLAG_PROMOTION: {
                        const p_piece piece = PIECE_WITH(MOVE_PROMOTION(move), board->stm);

                        BITBOARD_REMOVE_BIT(board->bitboards[from], MOVE_TO(move));
                        BITBOARD_ADD_BIT(board->bitboards[piece], MOVE_TO(move));
                        board->mailbox[MOVE_TO(move)] = piece;
                } break;
                case MOVE_FLAG_EN_PASSANT: {
                        const p_square square = board->eps + BEHIND[board->stm];
                        const p_piece piece = PIECE_WITH(PAWN, !board->stm);

                        BITBOARD_REMOVE_BIT(board->bitboards[piece], square);
                        board->mailbox[square] = EMPTY;
                } break;
                case MOVE_FLAG_CASTLING: {

#if CHESS960

                        // TODO maybe

#else
                        const p_piece rook = PIECE_WITH(ROOK, board->stm);

                        if (FILE_OF(MOVE_FROM(move)) > FILE_OF(MOVE_TO(move))) {
                                board->bitboards[rook] ^= LONG_CASTLE_MASK;
                                board->mailbox[LONG_CASTLE_ROOK_BEFORE[board->stm]] = EMPTY;
                                board->mailbox[LONG_CASTLE_ROOK_AFTER[board->stm]] = rook;
                        } else {
                                board->bitboards[rook] ^= SHORT_CASTLE_MASK;
                                board->mailbox[SHORT_CASTLE_ROOK_BEFORE[board->stm]] = EMPTY;
                                board->mailbox[SHORT_CASTLE_ROOK_AFTER[board->stm]] = rook;
                        }

#endif

                } break;

                default: LOG("unknown move flag"); ERROR(ERROR_GENERAL);
        }

        board->stm ^= 1;

        return data;
}

void unmake_move(p_board board, p_move move, p_unmake data)
{
        LOG("unmake_move (unfinished)");

        board->stm ^= 1;

        board->eps = data.eps;

        p_piece from = board->mailbox[MOVE_TO(move)];
        const p_piece to = data.captured;

        switch (MOVE_FLAG(move)) {
                case MOVE_FLAG_NORMAL: break;

                case MOVE_FLAG_PROMOTION: {
                        from = PIECE_WITH(PAWN, board->stm);

                        const p_piece piece = PIECE_WITH(MOVE_PROMOTION(move), board->stm);

                        board->mailbox[MOVE_TO(move)] = from;
                        BITBOARD_REMOVE_BIT(board->bitboards[piece], MOVE_TO(move));
                        BITBOARD_ADD_BIT(board->bitboards[from], MOVE_TO(move));
                } break;
                case MOVE_FLAG_EN_PASSANT: {
                        const p_square square = board->eps + BEHIND[board->stm];
                        const p_piece piece = PIECE_WITH(PAWN, !board->stm);

                        board->mailbox[square] = piece;
                        BITBOARD_ADD_BIT(board->bitboards[piece], square);
                } break;
                case MOVE_FLAG_CASTLING: {

#if CHESS960

                        //TODO maybe

#else

                        const p_piece rook = PIECE_WITH(ROOK, board->stm);

                        if (FILE_OF(MOVE_FROM(move)) > FILE_OF(MOVE_TO(move))) {
                                board->mailbox[LONG_CASTLE_ROOK_BEFORE[board->stm]] = rook;
                                board->mailbox[LONG_CASTLE_ROOK_AFTER[board->stm]] = EMPTY;
                                board->bitboards[rook] ^= LONG_CASTLE_MASK;
                        } else {
                                board->mailbox[SHORT_CASTLE_ROOK_BEFORE[board->stm]] = rook;
                                board->mailbox[SHORT_CASTLE_ROOK_AFTER[board->stm]] = EMPTY;
                                board->bitboards[rook] ^= SHORT_CASTLE_MASK;
                        }

#endif

                } break;

                default: LOG("unknown move flag"); ERROR(ERROR_GENERAL);
        }

        board->mailbox[MOVE_TO(move)] = to;
        board->mailbox[MOVE_FROM(move)] = from;
        if (to != EMPTY) {
                BITBOARD_ADD_BIT(board->bitboards[to], MOVE_TO(move));
                BITBOARD_ADD_BIT(board->occupied[!board->stm], MOVE_TO(move));
        } else {
                BITBOARD_REMOVE_BIT(board->all_occupied, MOVE_TO(move));
        }

        BITBOARD_ADD_BIT(board->all_occupied, MOVE_FROM(move));

        BITBOARD_REMOVE_BIT(board->occupied[board->stm], MOVE_TO(move));
        BITBOARD_ADD_BIT(board->occupied[board->stm], MOVE_FROM(move));

        BITBOARD_REMOVE_BIT(board->bitboards[from], MOVE_TO(move));
        BITBOARD_ADD_BIT(board->bitboards[from], MOVE_FROM(move));
}

static inline p_square parse_square(char *string) {
        return file_rank_square(string[0] - 'a', string[1] - '1');
}

p_move parse_move(p_board board, char *string)
{
        LOG("parse_move");

        const size_t size = strlen(string);
        if (size != 4 && size != 5) {
                LOG("parse_move received unrecognized input");
                ERROR(ERROR_GENERAL);
        }

        const p_square from = parse_square(string);
        const p_square to = parse_square(string + 2);
        uint8_t flag = MOVE_FLAG_NORMAL;
        p_piece_type promotion = KNIGHT;

        if (size == 5) {
                flag = MOVE_FLAG_PROMOTION;
                switch (string[4]) {
                        case 'n': promotion = KNIGHT; break;
                        case 'b': promotion = BISHOP; break;
                        case 'r': promotion = ROOK; break;
                        case 'q': promotion = QUEEN; break;

                        default: LOG("parse_move received unrecognized promotion piece"); ERROR(ERROR_GENERAL);
                }
        } else if (PIECE_OF(board->mailbox[from]) == PAWN && PIECE_OF(board->mailbox[to]) == EMPTY && FILE_OF(from) != FILE_OF(to)) {
                flag = MOVE_FLAG_EN_PASSANT;
        } else if (PIECE_OF(board->mailbox[from]) == KING && (p_square)(FILE_OF(from) - FILE_OF(to) + 1 > 2)) {
                flag = MOVE_FLAG_CASTLING;
        }

        return BUILD_MOVE(from, to, flag, promotion);
}

bool is_move_legal(p_board board, p_move move) // TODO
{
        LOG("is_move_legal (stub)");

        (void)board;
        (void)move;

        return true;
}

static constexpr char piece_characters[12] = { 'P', 'N', 'B', 'R', 'Q', 'K', 'p', 'n', 'b', 'r', 'q', 'k' };

static inline void get_fen(p_board board, char *fen)
{
        fen[0] = '\0';
        size_t length = 0;

        bool is_empty = false;
        size_t empty_count = 0;
        for (p_square s = 0; s < 64; s++)
        {
                const p_square square = invert_square(s);
                const p_piece piece = board->mailbox[square];

                if (piece == EMPTY) {
                        is_empty = true;
                        empty_count++;
                } else {
                        if (is_empty) {
                                sprintf(fen + length++, "%zu", empty_count);
                                is_empty = false;
                                empty_count = 0;
                        }
                        sprintf(fen + length++, "%c", piece_characters[piece]);
                }

                if (s % 8 == 7) {
                        if (is_empty) {
                                sprintf(fen + length++, "%zu", empty_count);
                                is_empty = false;
                                empty_count = 0;
                        }
                        if (s != 63) {
                                sprintf(fen + length++, "/");
                        }
                }
        }

        if (board->stm == WHITE) {
                sprintf(fen + length, " w ");
                length += 3;
        } else {
                sprintf(fen + length, " b ");
                length += 3;
        }


        if (board->castling_rights == 0) {
                sprintf(fen + length++, "-");
        } else {
                if (board->castling_rights & RIGHTS_BK) {
                        sprintf(fen + length++, "K");
                }
                if (board->castling_rights & RIGHTS_BK) {
                        sprintf(fen + length++, "Q");
                }
                if (board->castling_rights & RIGHTS_BK) {
                        sprintf(fen + length++, "k");
                }
                if (board->castling_rights & RIGHTS_BK) {
                        sprintf(fen + length++, "q");
                }
        }

        if (board->eps == NO_SQUARE) {
                sprintf(fen + length, " - ");
                length += 3;
        } else {
                sprintf(fen + length, " %c%c ", '1' + FILE_OF(board->eps), 'a' + RANK_OF(board->eps));
                length += 4;
        }

        sprintf(fen + length, "%zu %zu", board->halfmoves, board->fullmoves);
}

static const char *piece_strings[6] = { "♟ ", "♞ ", "♝ ", "♜ ", "♛ ", "♚ " };

#define LIGHT_SQUARE "\033[48;5;179m"
#define DARK_SQUARE "\033[48;5;130m"
#define LIGHT_PIECE "\033[38;5;253m"
#define DARK_PIECE "\033[38;5;234m"

static inline void draw_square(p_piece piece, p_color square_color)
{
        square_color == WHITE ? printf(LIGHT_SQUARE) : printf(DARK_SQUARE);
        COLOR_OF(piece) == WHITE ? printf(LIGHT_PIECE) : printf(DARK_PIECE);

        if (piece == EMPTY) {
                printf("  \033[0m");
                return;
        }

        printf("%s\033[0m", piece_strings[PIECE_OF(piece)]);
}

void draw_board(p_board board)
{
        for (p_square s = 0; s < 64; s++)
        {
                if (s % 8 == 0) {
                        printf("%d ", 8 - s / 8);
                }

                const p_square square = invert_square(s);
                draw_square(board->mailbox[square], SQUARE_COLOR(square));

                if (s % 8 == 7) {
                        printf("\n");
                }
        }
        if (board->stm == WHITE) {
                printf("WM");
        } else {
                printf("BM");
        }
        printf(" A B C D E F G H\n");

        char fen[256] = "";
        get_fen(board, fen);
        printf("FEN: %s\n", fen);
}



