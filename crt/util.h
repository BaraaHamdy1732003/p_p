#ifndef _UTIL_H
#define _UTIL_H

#include <stddef.h>
#include <stdint.h>
#include <limits.h>
#include <stdlib.h>
#include <stdio.h>

[[noreturn]] void die(const char *message);

int ckd_mul(size_t *result, size_t a, size_t b);

void *safe_alloc(size_t count, size_t element_size, bool zeroing);
void *safe_realloc(void *memory, size_t count, size_t element_size);

// Macro definitions for easier memory allocation
#define new(T) ((T *)safe_alloc(1, sizeof(T), true))
#define newarr(T, count) ((T *)safe_alloc((count), sizeof(T), false))
#define resize(memory, T, count) ((T *)safe_realloc((memory), (count), sizeof(T)))

#endif // _UTIL_H
