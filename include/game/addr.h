#ifndef GAME_ADDR_H
#define GAME_ADDR_H

// A number that can hold a pointer. The game used int for that, which is too small on 64-bit systems.
#ifdef CCC_PORT
#include "../../port/psp/address.h"
#if defined(__cplusplus) && HAS_ADDRESS_START
#include "../../port/compat/addr64.h"
#else
typedef __INTPTR_TYPE__ Addr;
typedef __UINTPTR_TYPE__ UAddr;
#endif
// For a number of the game that holds an address. On some systems it counts from elsewhere than 0.
#define AS_POINTER(number) Address_Open((Addr)(number))
#else
typedef int Addr;
typedef unsigned int UAddr;
#define AS_POINTER(number) (number)
#endif

#endif
