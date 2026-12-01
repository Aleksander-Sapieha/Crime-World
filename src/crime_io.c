// File: Aleksander-Sapieha/Crime-World/src/crime_io.c
// COPYRIGHT: Public domain
// PURPOSE: Define the bool related constants
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Include the header file
#include "crime_io.h"

// Defined in Assembly
extern void write_char(char c);

// This..
void print(const char *str) {
    while(*str) {
        write_char(*str++);
    }

}

// ...and this both do the same thing
void write(const char *str){
    print(str);
}

