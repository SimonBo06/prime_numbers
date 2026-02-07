#ifndef IO_H
#define IO_H

#include <stdio.h>
#include <stdlib.h>

#include "bits.h"
#include "config.h"
#include "convert.h"
#include "types.h"

void print_fmt(uint64_t n) {
    if (n < 1000) {
        printf("%ld", n);
        return;
    }
    print_fmt(n / 1000);
    printf("'%03ld", n % 1000);
}

void print_range(bitset_t primes[], uint64_t range_start, uint64_t range_end) {
    FILE *fptr = fopen(PATH, "a");
    if (fptr == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    char *my_buffer = malloc(BUFFER_SIZE * sizeof(char));
    size_t offset = 0;

    if (range_start <= 2) {
        my_buffer[offset] = '2';
        ++offset;
        my_buffer[offset] = '\n';
        ++offset;
    }

    uint64_t i = range_start;
    if (i % 2 == 0)
        ++i;

    for (; i <= range_end; i += 2) {
        if (i >= 2 && !bits_test(primes, (i - range_start) / 2)) {
            int digit_count;
            if (offset + 21 > BUFFER_SIZE) {
                fwrite(my_buffer, 1, offset, fptr);
                offset = 0;
                digit_count = number_to_string(my_buffer + offset, i);
            } else {
                digit_count = number_to_string(my_buffer + offset, i);
            }
            offset += (size_t)digit_count + 1;
        }
    }

    if (offset > 0)
        fwrite(my_buffer, 1, offset, fptr);
    free(my_buffer);
    fclose(fptr);
}

void prep_file() {
    if (remove(PATH) == 0)
        printf("File deleted successfully.\n");
    else
        printf("Error: Unable to delete the file.\n");
}

void print_base(uint64_t primes[], uint64_t base_nums) {
    FILE *fptr = fopen(PATH, "a");
    if (fptr == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    char *my_buffer = malloc(BUFFER_SIZE * sizeof(char));
    size_t offset = 0;

    for (uint64_t i = 0; i < base_nums; ++i) {
        const int digit_count = number_to_string(my_buffer + offset, primes[i]);
        const size_t bytes = (size_t)digit_count + 1; // include newline

        if (offset + bytes > BUFFER_SIZE) {
            fwrite(my_buffer, 1, offset, fptr);
            offset = 0;
            number_to_string(my_buffer + offset, primes[i]);
        }

        offset += bytes;
    }

    if (offset > 0)
        fwrite(my_buffer, 1, offset, fptr);
    free(my_buffer);
    fclose(fptr);
}

#endif