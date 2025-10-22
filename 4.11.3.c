#if !defined(HDR)
#define HDR

/* contents go here
/* CANNNOT be sizeof; casts; or enum constants

#endif


/* This test the SYSTEM name to decide which header to use

#if SYSTEM == SYSV
    #define HDR "sys.h"
#elif SYSTEM == BSD 
    #define HDR "bsd.h"
#elif SYSTEM == MSDOS
   #define HDR "msdos.h
#endif
#include HDR


/* the #ifdef and #ifndef are specialized forms for testing whether a name is defined. 
The first example of #if above vould have been written like this:*/

#ifndef HDR
#define HDR

    /* contents of hrd.h go here
#endif
