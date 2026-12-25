#include "move.h"
#include "def.h"

#include <stdio.h>

static constexpr char PROMOTION_CHARS[4] = { 'n', 'b', 'r', 'q' };

char *move_string(p_move move)
{
        static char string[6];

        sprintf(
                string,
                "%c%c%c%c",
                'a' + FILE_OF(MOVE_FROM(move)),
                '1' + RANK_OF(MOVE_FROM(move)),
                'a' + FILE_OF(MOVE_TO(move)),
                '1' + RANK_OF(MOVE_TO(move))
        );

        if (MOVE_FLAG(move) == MOVE_FLAG_PROMOTION) {
                string[4] = PROMOTION_CHARS[MOVE_PROMOTION(move) - KNIGHT];
                string[5] = '\0';
        }

        return string;
}

