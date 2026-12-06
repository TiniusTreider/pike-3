#ifndef ENGINE_STRUCT_H
#define ENGINE_STRUCT_H

#include "board.h"
#include "wrappers.h"

#define HASH_MIN 1
#define HASH_DEFAULT 16
#define HASH_MAX 4096

#define MOVE_OVERHEAD_DEFAULT 10
#define MOVE_OVERHEAD_MAX 5000

typedef struct {
        size_t Hash;
        size_t Move_Overhead;
} p_engine_options;

typedef struct {
} p_engine_info;

struct p_engine_struct {
        p_engine_options options;

        p_board board;
        p_mutex lock;
        p_semaphore task;
        p_engine_info info;

        bool should_quit;
        char *parsing_ptr;
};

#endif

