extern long time_buffer[20];
extern long get_time(long *buffer, long size);

#include "crime_time.h"

long current_time() {
    return get_time(time_buffer, 20);
}