#include "engine.h"
#include "engine-struct.h"
#include "memory.h"
#include "log.h"

#include <stddef.h>
#include <stdlib.h>

p_engine init_engine(void)
{
        LOG("init_engine");

        p_engine engine = p_malloc(sizeof(struct p_engine_struct));

        engine->options.Hash = HASH_DEFAULT;
        engine->options.Move_Overhead = MOVE_OVERHEAD_DEFAULT;

        engine->board = init_board();
        init_mutex(&engine->lock);
        init_semaphore(&engine->task);
        // TODO: engine info

        return engine;
}

void clean_engine(p_engine engine)
{
        LOG("init_engine");

        clean_board(engine->board);

        free(engine);
}

