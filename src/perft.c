#include "perft.h"
#include "log.h"
#include "movegen.h"
#include "engine-struct.h"

#include <stdio.h>
#include <string.h>

#define CHECK_FREQUENCY 4096

static size_t nodes;
static bool stop_flag;

size_t perft_recursive(p_engine engine, size_t depth)
{
        nodes++;

        if (depth == 0) {
                return 1;
        }

        if (nodes % CHECK_FREQUENCY == 0 && engine->info.stop) {
                stop_flag = true;
                return 0;
        }

        p_move move_buffer[218];
        const size_t move_count = generate_moves(engine->board, ALL, move_buffer);

        size_t sum = 0;
        for (size_t move = 0; move < move_count; move++)
        {
                const p_unmake data = make_move(engine->board, move_buffer[move]);

                sum += perft_recursive(engine, depth - 1);

                unmake_move(engine->board, move_buffer[move], data);

                if (stop_flag) {
                        return 0;
                }
        }

        return sum;
}

#define PERFT_MAX_DEPTH 256

void perft(p_engine engine) // TODO
{
        LOG("perft");

        if (engine->info.perft - 1 > PERFT_MAX_DEPTH) {
                LOG("perft received OOB depth");
                return;
        }

        nodes = 0;
        stop_flag = false;

        p_move move_buffer[218];
        const size_t move_count = generate_moves(engine->board, ALL, move_buffer);

        size_t sum = 0;
        for (size_t move = 0; move < move_count; move++)
        {
                const p_unmake data = make_move(engine->board, move_buffer[move]);

                printf("%s: %zu\n", move_string(move_buffer[move]), perft_recursive(engine, engine->info.perft - 1));
                fflush(stdout);

                unmake_move(engine->board, move_buffer[move], data);
        }

        printf("\nNodes searched: %zu\n", sum);
        fflush(stdout);
}

