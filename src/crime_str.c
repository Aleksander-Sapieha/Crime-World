// File: Aleksander-Sapieha/Crime-World/src/crime_str.h
// COPYRIGHT: Public domain
// PURPOSE: Define functions created in crime_str.h
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Include required headers
#include "crime_str.h"

// This function copies a string
char *_strcpy(char *dest, const char *src) {
    char *saved = dest;
    while ((*dest++ = *src++) != '\0') {
        
    }
    return saved;
}

// Copy an int to a buffer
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