#ifndef GAME_MOVIE_SYNC_FUNCS_H
#define GAME_MOVIE_SYNC_FUNCS_H

typedef struct MovieSync MovieSync;
typedef struct Sync Sync;

#ifdef __cplusplus
extern "C" {
#endif
int MovieSync_Clear(MovieSync *movieSync);
void MovieSync_GetFlags(MovieSync *movieSync, int *arg1);
int MovieSync_Init(MovieSync *movieSync);
int MovieSync_RaiseAll(MovieSync *movieSync);
int MovieSync_Release(Sync *s);
void MovieSync_SetFlag(MovieSync *movieSync, int arg1);
void MovieSync_StartAudio(MovieSync *movieSync);
int MovieSync_StartVideo(MovieSync *movieSync);
void MovieSync_WaitAudioStart(MovieSync *movieSync);
int MovieSync_WaitVblank(void *arg0);
int MovieSync_WaitVideoStart(MovieSync *movieSync);
#ifdef __cplusplus
}
#endif

#endif
