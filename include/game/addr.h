#ifndef GAME_ADDR_H
#define GAME_ADDR_H

// A number that can hold a pointer. The game used int for that, which is too small on 64-bit systems.
#if defined(CCC_PORT) && defined(__cplusplus) && CCC_ADDRESS_START
#include "../../port/compat/addr64.h"
#elif defined(CCC_PORT)
typedef __INTPTR_TYPE__ Addr;
typedef __UINTPTR_TYPE__ UAddr;
#else
typedef int Addr;
typedef unsigned int UAddr;
#endif

// For a number of the game that holds an address. On some systems it counts from elsewhere than 0.
#ifdef CCC_PORT
#include "../../port/psp/address.h"
#define AS_POINTER(number) Address_Open((Addr)(number))
#else
#define AS_POINTER(number) (number)
#endif

#endif
