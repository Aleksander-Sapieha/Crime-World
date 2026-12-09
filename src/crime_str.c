// File: Aleksander-Sapieha/Crime-World/src/crime_str.c
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in crime_str.h
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Include required headers
#include "crime_str.h"

// Copy a string
char *_strcpy(char *dest, const char *src) {
    char *saved = dest;
    while ((*dest++ = *src++) != '\0') {
        
    }
    return saved;
}

// Move int to a buffer
void itob (int num, char *buffer) {
    int i = 0;
    int isNegative = num < 0;

    unsigned int n = isNegative ? -(unsigned int)num : (unsigned int)num;

    do {
        buffer[i++] = (n % 10) + '0';
        n /= 10;
    } while (n > 0);

    if (isNegative) {
        buffer[i++] = '-';
    }

    buffer[i] = '\0';

    for (int j = 0; j < i / 2; j++) {
        char temp = buffer[j];
        buffer[j] = buffer[i - j - 1];
        buffer[i - j - 1] = temp;
    }
}
#ifdef __cplusplus
}
#endif // __cplusplus
