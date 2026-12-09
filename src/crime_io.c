// File: Aleksander-Sapieha/Crime-World/src/crime_io.c
// COPYRIGHT: Public domain
// PURPOSE: Define the bool related constants
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Include the header file
#include "crime_io.h"

// Defined in Assembly. 
// this function prints a single character
extern void write_char(char c);

// This function prints a string
void print(const char *str) {
    while(*str) {
        write_char(*str++);
    }

}

// This function prints a string
void write(const char *str){
    print(str);
}


#ifdef __cplusplus
}
#endif // __cplusplus
