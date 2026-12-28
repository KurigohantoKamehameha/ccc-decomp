#ifndef GAME_MOVIE_SYNC_FUNCS_H
#define GAME_MOVIE_SYNC_FUNCS_H

typedef struct MovieSync MovieSync;
typedef struct Sync Sync;

#ifdef __cplusplus
extern "C" {
#endif
int MovieSync_Clear(MovieSync *movieSync);
void MovieSync_GetFlags(MovieSync *movieSync, int *outFlags);
int MovieSync_Init(MovieSync *movieSync);
int MovieSync_RaiseAll(MovieSync *movieSync);
int MovieSync_Release(Sync *sync);
void MovieSync_SetFlag(MovieSync *movieSync, int flag);
void MovieSync_StartAudio(MovieSync *movieSync);
int MovieSync_StartVideo(MovieSync *movieSync);
void MovieSync_WaitAudioStart(MovieSync *movieSync);
int MovieSync_WaitVblank(void *movieSync);
int MovieSync_WaitVideoStart(MovieSync *movieSync);
#ifdef __cplusplus
}
#endif

#endif
