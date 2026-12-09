#include "perft.h"
#include "log.h"
#include "movegen.h"

size_t perft_recursive(p_board board, size_t depth)
{
        if (depth == 0) {
                return 1;
        }

        p_move buffer[218];
        size_t move_count = generate_quiet_moves(board, buffer);
        move_count += generate_capture_moves(board, buffer);

        size_t sum = 0;
        for (size_t move = 0; move < move_count; move++)
        {
                const p_unmake data = make_move(board, buffer[move]);

                sum += perft_recursive(board, depth - 1);

                unmake_move(board, buffer[move], data);
        }

        return sum;
}

#define PERFT_MAX_DEPTH 256

void perft(p_board board, size_t depth) // TODO
{
        LOG("perft");

        if (depth - 1 > PERFT_MAX_DEPTH) {
                LOG("perft received OOB depth");
                return;
        }

        p_move buffer[218];
        size_t move_count = generate_quiet_moves(board, buffer);
        move_count += generate_capture_moves(board, buffer);

        size_t sum = 0;
        for (size_t move = 0; move < move_count; move++)
        {
                const p_unmake data = make_move(board, buffer[move]);

                printf("%s: %zu\n", move_string(buffer[move]), perft_recursive(board, depth - 1));

                unmake_move(board, buffer[move], data);
        }

        printf("\nNodes searched: %zu\n", sum);
}

