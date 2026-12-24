#ifndef GAME_MOVIE_RING_FUNCS_H
#define GAME_MOVIE_RING_FUNCS_H

typedef struct MovieRing MovieRing;

#ifdef __cplusplus
extern "C" {
#endif
int MovieRing_GetState(MovieRing *movieRing);
int MovieRing_IsFull(MovieRing *movieRing);
int MovieRing_IsReadEnd(MovieRing *movieRing);
int MovieRing_Release(void *arg0);
int MovieRing_SetEndFlags(MovieRing *movieRing);
int MovieRing_SetFile(MovieRing *movieRing, int p1);
int MovieRing_SetReadEnd(MovieRing *movieRing);
int MovieRing_SetState(MovieRing *movieRing, int p1);
int MovieRing_Setup(MovieRing *movieRing, int p1, int p2);
int MovieRing_UpdateState(MovieRing *movieRing);
#ifdef __cplusplus
}
#endif

#endif
