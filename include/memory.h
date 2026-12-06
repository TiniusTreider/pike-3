#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>

void *p_malloc(size_t size);
void *p_realloc(void *data, size_t size);

#endif

