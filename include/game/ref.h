#ifndef GAME_REF_H
#define GAME_REF_H

// A pointer that lies in the game's memory: a field, a global or an element of a table. It has 4 bytes there on every system, because
// files, sizes and offsets count on it. In arguments and calculations pointers are the system's own.
#if defined(CCC_PORT) && defined(__cplusplus) && __SIZEOF_POINTER__ > 4
#include "../../port/compat/ref64.h"
#elif __SIZEOF_POINTER__ > 4
// For the few C files of the port that read the game's structures; psp/address.h makes a pointer of it.
#define REF(type) unsigned int
#define REF_GET(reference) Address_Get(reference)
#else
#define REF(type) type *
#define REF_GET(reference) (reference)
#define REF_OF(pointer) pointer
#define REF_FUNCTION(result, name, arguments) result(*name) arguments
#endif

#endif
