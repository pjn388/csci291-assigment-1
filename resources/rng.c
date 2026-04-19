#include <limits.h>

#include "rng.h"

static unsigned int rng_state = 1u;

void rng_seed(unsigned int seed) {
    if (seed == 0u) {
        seed = 1u;
    }
    rng_state = seed;
}

unsigned int rng_next_u32(void) {
    rng_state = 1664525u * rng_state + 1013904223u;
    return rng_state;
}

double rng_uniform01(void) {
    return (double)rng_next_u32() / (double)UINT_MAX;
}
