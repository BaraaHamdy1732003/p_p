#include "util.h"
#include <stdlib.h>
#include <stdio.h>

// Your die function and safe_alloc/safe_realloc functions remain the same
void die(const char *message)
{
    if (message != nullptr)
        fprintf(stderr, "%s\n", message);

    exit(EXIT_FAILURE);
}

void *safe_alloc(size_t count, size_t element_size, bool zeroing)
{
    size_t memory_size;
    if (ckd_mul(&memory_size, count, element_size))
        die("memory allocation error: size overflow");

    void *memory = zeroing
                   ? calloc(count, element_size)
                   : malloc(memory_size);

    if (memory == nullptr)
        die("memory allocation error: out of memory");

    return memory;
}

void *safe_realloc(void *memory, size_t count, size_t element_size)
{
    size_t memory_size;
    if (ckd_mul(&memory_size, count, element_size))
        die("memory allocation error: size overflow");

    memory = realloc(memory, memory_size);
    if (memory == nullptr)
        die("memory allocation error: out of memory");

    return memory;
}
