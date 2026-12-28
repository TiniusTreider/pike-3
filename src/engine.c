#include "engine.h"
#include "engine-struct.h"
#include "memory.h"
#include "log.h"
#include "search.h"
#include "tables.h"

#include <stddef.h>
#include <stdlib.h>

p_engine init_engine(void)
{
        LOG("init_engine");

        p_engine engine = p_malloc(sizeof(struct p_engine_struct));

        engine->options.Hash = HASH_DEFAULT;
        engine->options.Move_Overhead = MOVE_OVERHEAD_DEFAULT;

        init_mutex(&engine->lock);
        engine->board = init_board();
        init_semaphore(&engine->task);
        engine->info.stop = false;
        engine->info.kill = false;
        init_thread(&engine->worker, search_pool, (void*)engine);

        init_magics();

        return engine;
}

void clean_engine(p_engine engine)
{
        LOG("init_engine");

        clean_magics();

        clean_thread(&engine->worker);
        clean_semaphore(&engine->task);
        clean_board(engine->board);
        clean_mutex(&engine->lock);

        free(engine);
}

