#ifndef GAME_MOVIE_RING_GLOBALS_H
#define GAME_MOVIE_RING_GLOBALS_H

#include "game/ref.h"

typedef struct MovieRing MovieRing;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(MovieRing) g_MovieRing;
extern REF(void) g_MovieRingBuffer;
#ifdef __cplusplus
}
#endif

#endif
