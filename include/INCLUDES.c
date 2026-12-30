// Usage:
// Paste a `#include ../include/includes.c`
// at the top of *every* file
// should work fine

#ifndef USED_LIBC_LIBRARIES
    #define USED_LIBC_LIBRARIES

    #define _POSIX_C_SOURCE 2
    #include <stdio.h>
    #include <unistd.h>

    #include <stdlib.h>
    #include <string.h>

    #include <stdint.h>

    #include <time.h>
#endif
