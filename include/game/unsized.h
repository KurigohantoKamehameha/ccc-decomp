#ifndef GAME_UNSIZED_H
#define GAME_UNSIZED_H

// For arrays that are only known by where they start. The original build wants a size and does not use it.
// Other compilers believe it and end a loop over the array after one round.
#ifdef CCC_PORT
#define UNSIZED
#else
#define UNSIZED 1
#endif

#endif
