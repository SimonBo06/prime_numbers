#ifndef IO_H
#define IO_H

#include <stdio.h>
#include <stdlib.h>

#include "bits.h"

void print_fmt(uint64_t n);

void print_range(bitset_t primes[], uint64_t range_start, uint64_t range_end, FILE *fptr);

void print_base(uint64_t primes[], uint64_t base_nums, FILE *fptr);

#endif