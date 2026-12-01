// File: Aleksander-Sapieha/Crime-World/src/crime_io.h
// COPYRIGHT: Public domain
// PURPOSE: Create functions defined in crime_io.c
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Make sure the header is included one once
#ifndef _CRIME_IO_H
#define _CRIME_IO_H 1

extern void write_char(const char); // This was defined in write.lnasm64 and write.wnasm64

// Both do the same thing
void print(const char *str);
void write(const char *str);

#endif // _CRIME_IO_H
