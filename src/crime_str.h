// File: Aleksander-Sapieha/Crime-World/src/crime_str.h
// COPYRIGHT: Public domain
// PURPOSE: Create functions related to strings
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

// Make sure the header is included only once
#ifndef _CRIME_STR_H
#define _CRIME_STR_H 1

// Copy a string
char *_strcpy(char *dest, const char *src);

// Move int to a buffer
void itob (int num, char *buffer);

#endif // _CRIME_STR_H