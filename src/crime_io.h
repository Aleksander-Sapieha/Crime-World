// File: Aleksander-Sapieha/Crime-World/src/crime_io.h
// COPYRIGHT: Public domain
// PURPOSE: Create functions defined in crime_io.c
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Make sure the header is included one once
#ifndef _CRIME_IO_H
#define _CRIME_IO_H 1

// Defined in Assembly. 
// this function prints a single character
extern void write_char(const char);

// This function prints a string
void print(const char *str);

// This function prints a string
void write(const char *str);

#endif // _CRIME_IO_H

#ifdef __cplusplus
}
#endif // __cplusplus
