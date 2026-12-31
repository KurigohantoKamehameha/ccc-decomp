#ifndef GAME_NEW_SIZE_H
#define GAME_NEW_SIZE_H

// What `operator new` takes. Compilers insist on their own name for it, even where it has the same size.
#ifdef CCC_PORT
typedef __SIZE_TYPE__ NewSize;
#else
typedef unsigned int NewSize;
#endif

#endif
