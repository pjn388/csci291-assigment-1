#ifndef STEELSIM_RNG_H
#define STEELSIM_RNG_H

void rng_seed(unsigned int seed);
unsigned int rng_next_u32(void);
double rng_uniform01(void);

#endif
