#ifndef GAME_MOVIE_FLAGS_FUNCS_H
#define GAME_MOVIE_FLAGS_FUNCS_H

typedef struct MovieFlags MovieFlags;

#ifdef __cplusplus
extern "C" {
#endif
int MovieFlags_Clear(MovieFlags *movieFlags);
int MovieFlags_Get(MovieFlags *movieFlags, int *out);
int MovieFlags_Lock(MovieFlags *movieFlags);
int MovieFlags_Release(MovieFlags *movieFlags);
int MovieFlags_Set(void *movieFlags, int flags);
int MovieFlags_Unlock(MovieFlags *movieFlags);
#ifdef __cplusplus
}
#endif

#endif
