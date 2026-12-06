#ifndef ENGINE_STRUCT_H
#define ENGINE_STRUCT_H

#include "board.h"
#include "wrappers.h"

#define HASH_MIN 1
#define HASH_DEFAULT 16
#define HASH_MAX 4096

#define MOVE_OVERHEAD_DEFAULT 10
#define MOVE_OVERHEAD_MAX 5000

#include <stdatomic.h>

typedef struct {
        size_t Hash;
        size_t Move_Overhead;
} p_engine_options;

typedef struct {
        atomic_bool stop;
        atomic_bool kill;
} p_engine_info;

struct p_engine_struct {
        p_engine_options options;

        p_mutex lock;
        p_board board;
        p_semaphore task;
        p_engine_info info;
        p_thread worker;

        char *parsing_ptr;
};

#endif

