#include "tables.h"
#include "helpers.h"
#include "memory.h"
#include "log.h"
#include "error.h"

#include <string.h>
#include <stdlib.h>

const p_bitboard KNIGHT_MOVE_TABLE[64] = {
        0x0000000000020400ULL, 0x0000000000050800ULL, 0x00000000000A1100ULL, 0x0000000000142200ULL,
        0x0000000000284400ULL, 0x0000000000508800ULL, 0x0000000000A01000ULL, 0x0000000000402000ULL,
        0x0000000002040004ULL, 0x0000000005080008ULL, 0x000000000A110011ULL, 0x0000000014220022ULL,
        0x0000000028440044ULL, 0x0000000050880088ULL, 0x00000000A0100010ULL, 0x0000000040200020ULL,
        0x0000000204000402ULL, 0x0000000508000805ULL, 0x0000000A1100110AULL, 0x0000001422002214ULL,
        0x0000002844004428ULL, 0x0000005088008850ULL, 0x000000A0100010A0ULL, 0x0000004020002040ULL,
        0x0000020400040200ULL, 0x0000050800080500ULL, 0x00000A1100110A00ULL, 0x0000142200221400ULL,
        0x0000284400442800ULL, 0x0000508800885000ULL, 0x0000A0100010A000ULL, 0x0000402000204000ULL,
        0x0002040004020000ULL, 0x0005080008050000ULL, 0x000A1100110A0000ULL, 0x0014220022140000ULL,
        0x0028440044280000ULL, 0x0050880088500000ULL, 0x00A0100010A00000ULL, 0x0040200020400000ULL,
        0x0204000402000000ULL, 0x0508000805000000ULL, 0x0A1100110A000000ULL, 0x1422002214000000ULL,
        0x2844004428000000ULL, 0x5088008850000000ULL, 0xA0100010A0000000ULL, 0x4020002040000000ULL,
        0x0400040200000000ULL, 0x0800080500000000ULL, 0x1100110A00000000ULL, 0x2200221400000000ULL,
        0x4400442800000000ULL, 0x8800885000000000ULL, 0x100010A000000000ULL, 0x2000204000000000ULL,
        0x0004020000000000ULL, 0x0008050000000000ULL, 0x00110A0000000000ULL, 0x0022140000000000ULL,
        0x0044280000000000ULL, 0x0088500000000000ULL, 0x0010A00000000000ULL, 0x0020400000000000ULL
};

const p_bitboard KING_MOVE_TABLE[64] = {
        0x0000000000000302ULL, 0x0000000000000705ULL, 0x0000000000000E0AULL, 0x0000000000001C14ULL,
        0x0000000000003828ULL, 0x0000000000007050ULL, 0x000000000000E0A0ULL, 0x000000000000C040ULL,
        0x0000000000030203ULL, 0x0000000000070507ULL, 0x00000000000E0A0EULL, 0x00000000001C141CULL,
        0x0000000000382838ULL, 0x0000000000705070ULL, 0x0000000000E0A0E0ULL, 0x0000000000C040C0ULL,
        0x0000000003020300ULL, 0x0000000007050700ULL, 0x000000000E0A0E00ULL, 0x000000001C141C00ULL,
        0x0000000038283800ULL, 0x0000000070507000ULL, 0x00000000E0A0E000ULL, 0x00000000C040C000ULL,
        0x0000000302030000ULL, 0x0000000705070000ULL, 0x0000000E0A0E0000ULL, 0x0000001C141C0000ULL,
        0x0000003828380000ULL, 0x0000007050700000ULL, 0x000000E0A0E00000ULL, 0x000000C040C00000ULL,
        0x0000030203000000ULL, 0x0000070507000000ULL, 0x00000E0A0E000000ULL, 0x00001C141C000000ULL,
        0x0000382838000000ULL, 0x0000705070000000ULL, 0x0000E0A0E0000000ULL, 0x0000C040C0000000ULL,
        0x0003020300000000ULL, 0x0007050700000000ULL, 0x000E0A0E00000000ULL, 0x001C141C00000000ULL,
        0x0038283800000000ULL, 0x0070507000000000ULL, 0x00E0A0E000000000ULL, 0x00C040C000000000ULL,
        0x0302030000000000ULL, 0x0705070000000000ULL, 0x0E0A0E0000000000ULL, 0x1C141C0000000000ULL,
        0x3828380000000000ULL, 0x7050700000000000ULL, 0xE0A0E00000000000ULL, 0xC040C00000000000ULL,
        0x0203000000000000ULL, 0x0507000000000000ULL, 0x0A0E000000000000ULL, 0x141C000000000000ULL,
        0x2838000000000000ULL, 0x5070000000000000ULL, 0xA0E0000000000000ULL, 0x40C0000000000000ULL
};

const p_bitboard BISHOP_MOVE_TABLE[64] = {
        0x0040201008040200ULL, 0x0000402010080400ULL, 0x0000004020100A00ULL, 0x0000000040221400ULL,
        0x0000000002442800ULL, 0x0000000204085000ULL, 0x0000020408102000ULL, 0x0002040810204000ULL,
        0x0020100804020000ULL, 0x0040201008040000ULL, 0x00004020100A0000ULL, 0x0000004022140000ULL,
        0x0000000244280000ULL, 0x0000020408500000ULL, 0x0002040810200000ULL, 0x0004081020400000ULL,
        0x0010080402000200ULL, 0x0020100804000400ULL, 0x004020100A000A00ULL, 0x0000402214001400ULL,
        0x0000024428002800ULL, 0x0002040850005000ULL, 0x0004081020002000ULL, 0x0008102040004000ULL,
        0x0008040200020400ULL, 0x0010080400040800ULL, 0x0020100A000A1000ULL, 0x0040221400142200ULL,
        0x0002442800284400ULL, 0x0004085000500800ULL, 0x0008102000201000ULL, 0x0010204000402000ULL,
        0x0004020002040800ULL, 0x0008040004081000ULL, 0x00100A000A102000ULL, 0x0022140014224000ULL,
        0x0044280028440200ULL, 0x0008500050080400ULL, 0x0010200020100800ULL, 0x0020400040201000ULL,
        0x0002000204081000ULL, 0x0004000408102000ULL, 0x000A000A10204000ULL, 0x0014001422400000ULL,
        0x0028002844020000ULL, 0x0050005008040200ULL, 0x0020002010080400ULL, 0x0040004020100800ULL,
        0x0000020408102000ULL, 0x0000040810204000ULL, 0x00000A1020400000ULL, 0x0000142240000000ULL,
        0x0000284402000000ULL, 0x0000500804020000ULL, 0x0000201008040200ULL, 0x0000402010080400ULL,
        0x0002040810204000ULL, 0x0004081020400000ULL, 0x000A102040000000ULL, 0x0014224000000000ULL,
        0x0028440200000000ULL, 0x0050080402000000ULL, 0x0020100804020000ULL, 0x0040201008040200ULL
};

const p_bitboard ROOK_MOVE_TABLE[64] = {
        0x000101010101017EULL, 0x000202020202027CULL, 0x000404040404047AULL, 0x0008080808080876ULL,
        0x001010101010106EULL, 0x002020202020205EULL, 0x004040404040403EULL, 0x008080808080807EULL,
        0x0001010101017E00ULL, 0x0002020202027C00ULL, 0x0004040404047A00ULL, 0x0008080808087600ULL,
        0x0010101010106E00ULL, 0x0020202020205E00ULL, 0x0040404040403E00ULL, 0x0080808080807E00ULL,
        0x00010101017E0100ULL, 0x00020202027C0200ULL, 0x00040404047A0400ULL, 0x0008080808760800ULL,
        0x00101010106E1000ULL, 0x00202020205E2000ULL, 0x00404040403E4000ULL, 0x00808080807E8000ULL,
        0x000101017E010100ULL, 0x000202027C020200ULL, 0x000404047A040400ULL, 0x0008080876080800ULL,
        0x001010106E101000ULL, 0x002020205E202000ULL, 0x004040403E404000ULL, 0x008080807E808000ULL,
        0x0001017E01010100ULL, 0x0002027C02020200ULL, 0x0004047A04040400ULL, 0x0008087608080800ULL,
        0x0010106E10101000ULL, 0x0020205E20202000ULL, 0x0040403E40404000ULL, 0x0080807E80808000ULL,
        0x00017E0101010100ULL, 0x00027C0202020200ULL, 0x00047A0404040400ULL, 0x0008760808080800ULL,
        0x00106E1010101000ULL, 0x00205E2020202000ULL, 0x00403E4040404000ULL, 0x00807E8080808000ULL,
        0x007E010101010100ULL, 0x007C020202020200ULL, 0x007A040404040400ULL, 0x0076080808080800ULL,
        0x006E101010101000ULL, 0x005E202020202000ULL, 0x003E404040404000ULL, 0x007E808080808000ULL,
        0x7E01010101010100ULL, 0x7C02020202020200ULL, 0x7A04040404040400ULL, 0x7608080808080800ULL,
        0x6E10101010101000ULL, 0x5E20202020202000ULL, 0x3E40404040404000ULL, 0x7E80808080808000ULL
};

const p_bitboard BISHOP_MAGIC_NUMBERS[64] = {
        0 // TODO find complete set of best
};

const p_square BISHOP_MAGIC_SHIFTS[64] = {
        0
};

const p_bitboard ROOK_MAGIC_NUMBERS[64] = {
        0
};

const p_square ROOK_MAGIC_SHIFTS[64] = {
        0
};

extern size_t BISHOP_FANCY_TABLE[64];
extern p_bitboard *BISHOP_MAGIC_TABLE;
extern size_t ROOK_FANCY_TABLE[64];
extern p_bitboard *ROOK_MAGIC_TABLE;

static inline p_bitboard distribute_to_mask(p_bitboard data, p_bitboard mask)
{
        p_bitboard result = 0ULL;
        p_square index = 0;

        while (mask != 0ULL)
        {
                const p_square bit = CTZ(mask);
                BITBOARD_REMOVE_BIT(mask, bit);

                result |= (p_bitboard)!!(data & (1ULL << index++)) << bit;
        }

        return result;
}

#define DUMB7(SQUARE, EMPTY, SHIFT, RESULT) do { \
        p_bitboard flood = 1ULL << (SQUARE); \
        flood |= SHIFT(flood) & EMPTY; \
        flood |= SHIFT(flood) & EMPTY; \
        flood |= SHIFT(flood) & EMPTY; \
        flood |= SHIFT(flood) & EMPTY; \
        flood |= SHIFT(flood) & EMPTY; \
        flood |= SHIFT(flood) & EMPTY; \
        RESULT |= SHIFT(flood); \
} while (0)

#define NE(X) (((X) & ~FILE_H) << 9)
#define SE(X) (((X) & ~FILE_H) >> 7)
#define SW(X) (((X) & ~FILE_A) >> 9)
#define NW(X) (((X) & ~FILE_A) << 7)

static inline p_bitboard get_bishop_moves(p_square square, p_bitboard blockers)
{
        p_bitboard result = 0ULL;

        DUMB7(square, ~blockers, NE, result);
        DUMB7(square, ~blockers, SE, result);
        DUMB7(square, ~blockers, SW, result);
        DUMB7(square, ~blockers, NW, result);

        return result;
}

#undef NE
#undef SE
#undef SW
#undef NW

size_t BISHOP_FANCY_TABLE[64];
p_bitboard *BISHOP_MAGIC_TABLE;

static inline void init_bishop_magics(void)
{
        LOG("init_bishop_magics");

        size_t size = 0;
        for (p_square s = 0; s < 64; s++)
        {
                const p_bitboard mask = BISHOP_MOVE_TABLE[s];

                size_t max = 0;
                for (p_bitboard i = 0; i < 1ULL << POP(mask); i++)
                {
                        const p_bitboard blockers = distribute_to_mask(i, mask);
                        const size_t index = (blockers * BISHOP_MAGIC_NUMBERS[s]) >> BISHOP_MAGIC_SHIFTS[s];
                        if (index > max) {
                                max = index;
                        }
                }
                size += max + 1;
        }

        BISHOP_MAGIC_TABLE = p_malloc(size * sizeof(p_bitboard));
        memset(BISHOP_MAGIC_TABLE, 0, size * sizeof(p_bitboard));

        size_t length = 0;
        for (p_square s = 0; s < 64; s++)
        {
                BISHOP_FANCY_TABLE[s] = length;

                const p_bitboard mask = BISHOP_MOVE_TABLE[s];

                size_t max = 0;
                for (p_bitboard i = 0; i < 1ULL << POP(mask); i++)
                {
                        const p_bitboard blockers = distribute_to_mask(i, mask);
                        const size_t index = (blockers * BISHOP_MAGIC_NUMBERS[s]) >> BISHOP_MAGIC_SHIFTS[s];
                        if (index > max) {
                                max = index;
                        }

                        p_bitboard *entry = BISHOP_MAGIC_TABLE + length + index;
                        if (*entry == 0ULL) {
                                *entry = get_bishop_moves(s, blockers);
                        } else if (*entry != get_bishop_moves(s, blockers)) {
                                LOG("init_bishop_magics received invalid magic number / shift");
                                error(ERROR_GENERAL);
                        }
                }
                length += max + 1;
        }
}

#define N(X) ((X) << 8)
#define E(X) (((X) & ~FILE_H) << 1)
#define S(X) ((X) >> 8)
#define W(X) (((X) & ~FILE_A) >> 1)

static inline p_bitboard get_rook_moves(p_square square, p_bitboard blockers)
{
        p_bitboard result = 0ULL;

        DUMB7(square, ~blockers, N, result);
        DUMB7(square, ~blockers, E, result);
        DUMB7(square, ~blockers, S, result);
        DUMB7(square, ~blockers, W, result);

        return result;
}

#undef N
#undef E
#undef S
#undef W

size_t ROOK_FANCY_TABLE[64];
p_bitboard *ROOK_MAGIC_TABLE;

static inline void init_rook_magics(void)
{
        LOG("init_rook_magics");

        size_t size = 0;
        for (p_square s = 0; s < 64; s++)
        {
                const p_bitboard mask = ROOK_MOVE_TABLE[s];

                size_t max = 0;
                for (p_bitboard i = 0; i < 1ULL << POP(mask); i++)
                {
                        const p_bitboard blockers = distribute_to_mask(i, mask);
                        const size_t index = (blockers * ROOK_MAGIC_NUMBERS[s]) >> ROOK_MAGIC_SHIFTS[s];
                        if (index > max) {
                                max = index;
                        }
                }
                size += max + 1;
        }

        ROOK_MAGIC_TABLE = p_malloc(size * sizeof(p_bitboard));
        memset(ROOK_MAGIC_TABLE, 0, size * sizeof(p_bitboard));

        size_t length = 0;
        for (p_square s = 0; s < 64; s++)
        {
                ROOK_FANCY_TABLE[s] = length;

                const p_bitboard mask = ROOK_MOVE_TABLE[s];

                size_t max = 0;
                for (p_bitboard i = 0; i < 1ULL << POP(mask); i++)
                {
                        const p_bitboard blockers = distribute_to_mask(i, mask);
                        const size_t index = (blockers * ROOK_MAGIC_NUMBERS[s]) >> ROOK_MAGIC_SHIFTS[s];
                        if (index > max) {
                                max = index;
                        }

                        p_bitboard *entry = ROOK_MAGIC_TABLE + length + index;
                        if (*entry == 0ULL) {
                                *entry = get_rook_moves(s, blockers);
                        } else if (*entry != get_rook_moves(s, blockers)) {
                                LOG("init_rook_magics received invalid magic number / shift");
                                error(ERROR_GENERAL);
                        }
                }
                length += max + 1;
        }
}

void init_magics(void)
{
        LOG("init_magics");

        init_bishop_magics();
        init_rook_magics();
}

void clean_magics(void)
{
        free(BISHOP_MAGIC_TABLE);
        free(ROOK_MAGIC_TABLE);
}

