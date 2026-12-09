// File: Aleksander-Sapieha/Crime-World/src/crime_random.h
// COPYRIGHT: Public domain
// PURPOSE: Create functions related to randomness
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Make sure the header is included only once
#ifndef _CRIME_RANDOM_H
#define _CRIME_RANDOM_H 1

// This rolls a random number from min to max
int random_int(int min, int max, long seed);

#endif // _CRIME_RANDOM_H

#ifdef __cplusplus
}
#endif // __cplusplus
