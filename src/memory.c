#include "memory.h"
#include "error.h"
#include "log.h"

#include <stdlib.h>

void *p_malloc(size_t size)
{
        LOG("p_malloc");

        if (size == 0) {
                LOG("p_malloc received size 0");
                ERROR(ERROR_ZERO_IN);
        }

        void *ptr = malloc(size);

        if (ptr == NULL) {
                LOG("p_malloc received NULL");
                ERROR(ERROR_NULL_OUT);
        }

        return ptr;
}

void *p_realloc(void *data, size_t size)
{
        LOG("p_realloc");

        if (data == NULL) {
                LOG("p_realloc received NULL data; fallling back to p_malloc");
                return p_malloc(size);
        }

        if (size == 0) {
                free(data);
                LOG("p_realloc received 0 size; falling back to free");
                return NULL;
        }

        void *ptr = realloc(data, size);

        if (ptr == NULL) {
                LOG("p_realloc received NULL");
                ERROR(ERROR_NULL_OUT);
        }

        return ptr;
}

