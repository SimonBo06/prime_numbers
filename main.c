#define _POSIX_C_SOURCE 200809L // For time measurement

#include <math.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "./include/bits.h"
#include "./include/config.h"
#include "./include/io.h"
#include "./include/types.h"

#define CACHE_CHUNK (32 * 8 * 1024)

uint64_t calc_range(uint64_t **primes, uint64_t limit) {
    uint64_t max_index = (limit - 1) / 2;

    bitset_t *bitset = bits_create(max_index + 1);

    for (uint64_t i = 1; i * i <= max_index; ++i)
        if (!bits_test(bitset, i))
            for (uint64_t j = 2 * i * (i + 1); j <= max_index; j += 2 * i + 1)
                bits_set(bitset, j);

    uint64_t counter = 1;
    for (uint64_t i = 1; i <= max_index; ++i)
        if (!bits_test(bitset, i))
            ++counter;

    *primes = malloc(counter * sizeof(uint64_t));

    if (*primes == NULL) {
        printf("Memory Alocation for base primes failed.\n");
        exit(1);
    }

    (*primes)[0] = 2;
    uint64_t index = 1;
    for (uint64_t i = 1; i <= max_index; ++i) {
        if (!bits_test(bitset, i)) {
            (*primes)[index] = 2 * i + 1;
            ++index;
        }
    }

    free(bitset);

    return counter;
}

void *worker(void *arg) {
    s_thread_input *thread_inputs = (s_thread_input *)arg;

    const uint64_t *primes = thread_inputs->input;
    const uint64_t base_primes = thread_inputs->base_primes;

    bitset_t *result = thread_inputs->result;

    const uint64_t start = thread_inputs->range_start;
    const uint64_t end = thread_inputs->range_end;

    for (uint64_t chunk_start = start; chunk_start <= end; chunk_start += CACHE_CHUNK) {

        uint64_t chunk_end = chunk_start + CACHE_CHUNK - 1;
        if (chunk_end > end)
            chunk_end = end;

        const uint64_t chunk_end_index = (chunk_end - start) / 2;

        for (uint64_t index = 1; index < base_primes; ++index) {
            const uint64_t p = primes[index];
            uint64_t min_multiple = p * p;
            if (min_multiple > chunk_end)
                break;

            if (min_multiple < chunk_start)
                min_multiple = ((chunk_start + p - 1) / p) * p;

            if ((min_multiple & 1) == 0)
                min_multiple += p;

            for (uint64_t j = min_multiple; j <= chunk_end; j += 2 * p)
                bits_set(result, (j - start) / 2);
        }
    }

    printf("Thread %d is finished.\n", thread_inputs->index);

    return NULL;
}

void calc_primes(uint64_t **primes, uint64_t base_nums, uint64_t limit, int cores) {
    const uint64_t base_primes = calc_range(primes, base_nums);

    uint64_t thread_start = base_nums + 1;

    const uint64_t total_numbers = limit - thread_start + 1;
    const uint64_t default_chunk_size = total_numbers / cores;

    uint64_t heavier_threads = total_numbers % cores;

    pthread_t threads[cores];
    s_thread_input thread_inputs[cores];

    for (int i = 0; i < cores; ++i) {
        uint64_t chunk_size = default_chunk_size;

        if (heavier_threads > 0) {
            ++chunk_size;
            --heavier_threads;
        }

        thread_inputs[i].range_start = thread_start;

        thread_start += chunk_size;

        thread_inputs[i].range_end = thread_start - 1;

        thread_inputs[i].result = bits_create((chunk_size + 1) / 2);

        thread_inputs[i].input = *primes;
        thread_inputs[i].base_primes = base_primes;
        thread_inputs[i].index = i;
    }

    for (int i = 0; i < cores; ++i)
        pthread_create(&threads[i], NULL, worker, &thread_inputs[i]);

    FILE *fptr = fopen(PATH, "w");

    if (fptr == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    print_base(*primes, base_primes, fptr);

    for (int i = 0; i < cores; ++i) {
        pthread_join(threads[i], NULL);
        print_range(thread_inputs[i].result, thread_inputs[i].range_start, thread_inputs[i].range_end, fptr);

        free(thread_inputs[i].result);
    }
}

int main(int argc, char *argv[]) {

    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    if (argc < 3) {
        fprintf(stderr, "Error: Missing arguments.\n");
        fprintf(stderr, "Usage: %s <limit> <cores>\n", argv[0]);
        return 1;
    }

    const uint64_t limit = atoll(argv[1]);
    const int cores = atoi(argv[2]);

    if (limit <= 1) {
        fprintf(stderr, "Error: limit must be larger than 1. Value given: %ld\n", limit);
        return 1;
    }

    if (cores <= 0) {
        fprintf(stderr, "Error: cores must be larger than 0. Value given: %d\n", cores);
        return 1;
    }

    const uint64_t base_nums = ceil(sqrt(limit));

    uint64_t *primes;

    calc_primes(&primes, base_nums, limit, cores);

    clock_gettime(CLOCK_MONOTONIC, &end);

    long seconds = end.tv_sec - start.tv_sec;
    long nanoseconds = end.tv_nsec - start.tv_nsec;

    if (nanoseconds < 0) {
        seconds -= 1;
        nanoseconds += 1000000000;
    }

    const long milliseconds = nanoseconds / 1000000;
    const int hours = seconds / 3600;
    const int minutes = (seconds % 3600) / 60;
    const int secs = (seconds % 60);

    printf("Wall Time: %02d:%02d:%02d:%03ld | Range: ", hours, minutes, secs, milliseconds);
    printf("0 - ");
    print_fmt(limit);
    printf("\n");

    free(primes);

    return 0;
}