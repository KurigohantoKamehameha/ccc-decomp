#ifndef GAME_ADDR_H
#define GAME_ADDR_H

// A number that can hold a pointer. The game used int for that, which is too small on 64-bit systems.
#ifdef CCC_PORT
typedef __INTPTR_TYPE__ Addr;
typedef __UINTPTR_TYPE__ UAddr;
#else
typedef int Addr;
typedef unsigned int UAddr;
#endif

#endif
