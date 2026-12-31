#ifndef GAME_MOVIE_RING_FUNCS_H
#define GAME_MOVIE_RING_FUNCS_H

#include "game/addr.h"

typedef struct MovieRing MovieRing;

#ifdef __cplusplus
extern "C" {
#endif
int MovieRing_GetState(MovieRing *movieRing);
int MovieRing_IsFull(MovieRing *movieRing);
int MovieRing_IsReadEnd(MovieRing *movieRing);
int MovieRing_Release(void *movieRing);
int MovieRing_ReportBadRead(MovieRing *movieRing);
int MovieRing_SetFile(MovieRing *movieRing, int streamSize);
int MovieRing_SetReadEnd(MovieRing *movieRing);
int MovieRing_SetState(MovieRing *movieRing, int state);
int MovieRing_Setup(MovieRing *movieRing, Addr ring, Addr sync);
int MovieRing_UpdateState(MovieRing *movieRing);
#ifdef __cplusplus
}
#endif

#endif
