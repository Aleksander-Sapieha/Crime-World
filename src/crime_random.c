#include "crime_random.h"

int random_int(int min, int max, long seed) {
    // Simple linear congruential generator (LCG) for pseudo-random numbers
    seed = (seed * 1103515245 + 12345) & 0x7fffffff;
    int range = max - min + 1;
    return (seed % range) + min;
}