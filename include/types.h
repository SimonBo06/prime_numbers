#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>

typedef uint64_t bitset_t;

typedef struct
{
    int index;
    const uint64_t *input;
    uint64_t base_primes;

    uint64_t range_start;
    uint64_t range_end;

    bitset_t *result;

} s_thread_input;

#endif