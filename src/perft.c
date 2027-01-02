#include "perft.h"
#include "log.h"
#include "movegen.h"
#include "engine-struct.h"
#include "wrappers.h"
#include "config.h"

#include <stdio.h>
#include <string.h>

#define CHECK_FREQUENCY 4096

static size_t nodes;
static bool stop_flag;

size_t perft_recursive(p_engine engine, size_t depth)
{
        nodes++;

#if !BULK_COUNT

        if (depth == 0) {
                return 1;
        }

#endif

        if (nodes % CHECK_FREQUENCY == 0 && engine->info.stop) {
                stop_flag = true;
                return 0;
        }

        p_move move_buffer[218];
        const size_t move_count = generate_moves(engine->board, ALL, move_buffer);

#if BULK_COUNT

        if (depth == 0) {
                return move_count;
        }

#endif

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

size_t perft(p_engine engine) // TODO
{
        LOG("perft");

        if (engine->info.perft - 1 > PERFT_MAX_DEPTH) {
                LOG("perft received OOB depth");
                return 0;
        }

        nodes = 0;
        stop_flag = false;

        const uint64_t before = get_time();

        p_move move_buffer[218];
        const size_t move_count = generate_moves(engine->board, ALL, move_buffer);

        size_t sum = 0;
        for (size_t move = 0; move < move_count; move++)
        {
                const p_unmake data = make_move(engine->board, move_buffer[move]);

                size_t count;

                if (engine->info.perft == 1) {
                        count = 1;
                } else {

#if BULK_COUNT

                count = perft_recursive(engine, engine->info.perft - 2);

#else

                count = perft_recursive(engine, engine->info.perft - 1);

#endif

                }

                printf("%s: %zu\n", move_string(move_buffer[move]), count);
                fflush(stdout);
                sum += count;

                unmake_move(engine->board, move_buffer[move], data);
        }

        const uint64_t after = get_time();

        size_t time = after - before;
        if (time == 0) {
                time = 1;
        }
        const size_t nps = sum * MS_IN_S / time;
        printf("\nNodes searched: %zu\n\ninfo nodes %zu depth %zu time %zu nps %zu\n", sum, sum, engine->info.perft, time, nps);
        fflush(stdout);

        return sum;
}

