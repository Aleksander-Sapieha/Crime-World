// File: Aleksander-Sapieha/Crime-World/src/crime_random.c
// COPYRIGHT: Public domain
// PURPOSE: Define functions related to randomness
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>


#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Header file
#include "crime_random.h"

// This rolls a random number from min to max
int random_int(int min, int max, long seed) {
    // Simple linear congruential generator (LCG) for pseudo-random numbers
    seed = (seed * 1103515245 + 12345) & 0x7fffffff;
    int range = max - min + 1;
    return (seed % range) + min;\

}
#ifdef __cplusplus
}
#endif // __cplusplus
