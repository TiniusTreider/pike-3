#include "search.h"
#include "log.h"
#include "engine.h"
#include "engine-struct.h"
#include "perft.h"

void search(p_engine engine) // TODO
{
        LOG("search (stub)");

        (void)engine;
}

void *search_pool(void *arg)
{
        LOG("search_pool");

        p_engine engine = (p_engine)arg;

        for (;;) {
                wait_semaphore(&engine->task);

                if (engine->info.kill) {
                        break;
                }

                if (engine->info.perft == 0) {
                        search(engine);
                } else {
                        (void)perft(engine);
                }
        }

        return NULL;
}
