#ifndef BITS_H
#define BITS_H

#include <math.h>
#include <stdbool.h>
#include <stdint.h>

#include "types.h"

// MACROS
/*********************************************************************** */

// 1. Define the recursive-style logic using unwrapped ternary operators
// This handles up to 32-bit integers. Extend if you need 64-bit.
#define LOG2_8BIT(n) ((n) >= 128 ? 7 : (n) >= 64 ? 6 \
                                   : (n) >= 32   ? 5 \
                                   : (n) >= 16   ? 4 \
                                   : (n) >= 8    ? 3 \
                                   : (n) >= 4    ? 2 \
                                   : (n) >= 2    ? 1 \
                                                 : 0)

#define LOG2_16BIT(n) ((n) >= (1 << 8) ? 8 + LOG2_8BIT((n) >> 8) : LOG2_8BIT(n))
#define LOG2_32BIT(n) ((n) >= (1 << 16) ? 16 + LOG2_16BIT((n) >> 16) : LOG2_16BIT(n))

// Master macro - compile-time log2 (floor)
#define LOG2_CONST(n) LOG2_32BIT(n)

/*********************************************************************** */

#define modulo (sizeof(bitset_t) * 8 - 1)
#define divisor LOG2_CONST(sizeof(bitset_t) * 8)

static inline void bits_set(bitset_t arr[], uint64_t pos)
{
    const uint64_t elem = pos >> divisor;
    const int inner_pos = pos & modulo;

    arr[elem] |= (bitset_t)1 << inner_pos;
}

static inline void bits_clear(bitset_t arr[], uint64_t pos)
{
    const uint64_t elem = pos >> divisor;
    const int inner_pos = pos & modulo;

    arr[elem] &= ~((bitset_t)1 << inner_pos);
}

static inline bool bits_test(const bitset_t arr[], uint64_t pos)
{
    const uint64_t elem = pos >> divisor;
    const int inner_pos = pos & modulo;

    return arr[elem] & ((bitset_t)1 << inner_pos);
}

static inline bitset_t *bits_create(uint64_t bits)
{
    bits += modulo;
    uint64_t elems = bits / (1 << divisor);
    bitset_t *arr = (bitset_t *)calloc(elems, sizeof(bitset_t));

    return arr;
}

#endif