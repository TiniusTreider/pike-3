#include "perft.h"
#include "log.h"
#include "movegen.h"
#include "engine-struct.h"

#include <stdio.h>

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

        p_move buffer[218];
        size_t move_count = generate_quiet_moves(engine->board, buffer);
        move_count += generate_capture_moves(engine->board, buffer);

        size_t sum = 0;
        for (size_t move = 0; move < move_count; move++)
        {
                const p_unmake data = make_move(engine->board, buffer[move]);

                sum += perft_recursive(engine, depth - 1);

                unmake_move(engine->board, buffer[move], data);

                if (stop_flag) {
                        return 0;
                }
        }

        return sum;
}

#define PERFT_MAX_DEPTH 256

void perft(p_engine engine, size_t depth) // TODO
{
        LOG("perft");

        if (depth - 1 > PERFT_MAX_DEPTH) {
                LOG("perft received OOB depth");
                return;
        }

        nodes = 0;
        stop_flag = false;

        p_move buffer[218];
        size_t move_count = generate_quiet_moves(engine->board, buffer);
        move_count += generate_capture_moves(engine->board, buffer);

        size_t sum = 0;
        for (size_t move = 0; move < move_count; move++)
        {
                const p_unmake data = make_move(engine->board, buffer[move]);

                printf("%s: %zu\n", move_string(buffer[move]), perft_recursive(engine, depth - 1));
                fflush(stdout);

                unmake_move(engine->board, buffer[move], data);
        }

        printf("\nNodes searched: %zu\n", sum);
        fflush(stdout);
}

