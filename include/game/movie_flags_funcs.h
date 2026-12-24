#ifndef GAME_MOVIE_FLAGS_FUNCS_H
#define GAME_MOVIE_FLAGS_FUNCS_H

struct MovieFlags;

extern "C" {
int MovieFlags_Clear(MovieFlags *movieFlags);
int MovieFlags_Get(MovieFlags *movieFlags, int *out);
int MovieFlags_Lock(MovieFlags *movieFlags);
int MovieFlags_Release(MovieFlags *movieFlags);
int MovieFlags_Set(void *arg0, int arg1);
int MovieFlags_Unlock(MovieFlags *movieFlags);
}

#endif
