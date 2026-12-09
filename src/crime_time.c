// File: Aleksander-Sapieha/Crime-World/src/crime_time.c
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in crime_time.h
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Defined in assembly
extern long time_buffer[20];

// Get the current time. Defined in assembly
extern long get_time(long *buffer, long size);

// Include required headers
#include "crime_time.h"

// Get the current time
long current_time(void) {
    return get_time(time_buffer, 20);
}
#ifdef __cplusplus
}
#endif // __cplusplus
