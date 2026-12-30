// Usage:
// Paste a `#include ../include/includes.c`
// at the top of *every* file
// should work fine

#ifndef USED_LIBC_LIBRARIES
    #define USED_LIBC_LIBRARIES
    #define VERSION 0.03 // creative, aint it? :D

    #define _POSIX_C_SOURCE 2
    #include <stdio.h>
    #include <unistd.h>

    #include <stdlib.h>
    #include <string.h>

    #include <stdint.h>

    #include <time.h>

    // props to https://stackoverflow.com/a/3219471    
    #define ANSI_COLOR_RED     "\x1b[31m"
    #define ANSI_COLOR_GREEN   "\x1b[32m"
    #define ANSI_COLOR_YELLOW  "\x1b[33m"
    #define ANSI_COLOR_BLUE    "\x1b[34m"
    #define ANSI_COLOR_MAGENTA "\x1b[35m"
    #define ANSI_COLOR_CYAN    "\x1b[36m"
    #define ANSI_COLOR_RESET   "\x1b[0m"


    // WARNING: HashTokenID generates big numbers, so model computes small numbers instead
    // TO EVENTUALLY CONVERT BACK TO WORDS; MULTIPLY RESULT BY 4095 FIRST
    #define TOKEN_COMPUTED_SCALE 4095.0f
#endif
