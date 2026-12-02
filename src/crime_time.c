// File: Aleksander-Sapieha/Crime-World/src/crime_str.h
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in crime_time.h
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Defined in assembly
extern long time_buffer[20];

// Get the current time. Defined in assembly
extern long get_time(long *buffer, long size);

// Include required headers
#include "crime_time.h"

// Get the current time
long current_time() {
    return get_time(time_buffer, 20);
}