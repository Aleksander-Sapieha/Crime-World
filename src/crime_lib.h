// File: Aleksander-Sapieha/Crime-World/src/crime_lib.h
// COPYRIGHT: Public domain
// PURPOSE: Define miscellaneous functions and constants
// CONTACT: Aleksander Sapieha <sourceguy68@gmail.com>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

// Make sure the header is included only once
#ifndef CRIME_LIB_H
#define CRIME_LIB_H 1

// Define size_t as a type
#if defined(__x86_64__) || defined(_M_X64)
    #ifdef _WIN32
        typedef unsigned long long size_t;
    #else
        typedef unsigned long size_t;
    #endif // _WIN32
#else
    typedef unsigned int size_t;
#endif // defined(__x86_64__) || defined(_M_X64)

#endif // CRIME_LIB_H

#ifdef __cplusplus
}
#endif // __cplusplus
