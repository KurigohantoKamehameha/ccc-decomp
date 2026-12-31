#ifndef GAME_MOVIE_FUNCS_H
#define GAME_MOVIE_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"

typedef struct MovieRing MovieRing;
typedef struct MovieTime MovieTime;
typedef struct MovieVideo MovieVideo;

#ifdef __cplusplus
extern "C" {
#endif
int Movie_CheckBuffered(int *time, Addr ring, Addr sync);
int Movie_CheckEndFlag(Addr sync);
int Movie_CheckReadDone(void *sync);
int Movie_ConvertFrame(MovieVideo *movieVideo, void *src);
int Movie_DecodeAudio(UAddr mpeg, Addr stream, Addr time, int isFirst);
int Movie_DecodeVideo(void *mpeg, void *stream, MovieTime *movieTime);
int Movie_FillRing(int argc, REF(MovieRing) *argp);
int Movie_DecodeLoop(void *mpeg, void *mpegRing, void *streams, void *movieRing, void *movieTime, void *sync, unsigned char skip);
int Movie_Init(const char *name);
int Movie_InitFrameBuffer(MovieVideo *movieVideo, void *mpeg, int count, int format, Addr sync);
int Movie_LoadModules(void);
int Movie_Play(Addr name);
int Movie_QueryStream(void *mpeg, Addr p1, int *size, int *offset);
int Movie_RaiseAllFlags(void *sync);
int Movie_ReadPad(void);
int Movie_ReadSectors(void *buf, int sectors, void *arg2);
int Movie_RingFree(MovieRing *movieRing);
int Movie_Shutdown(void);
void Movie_StartDemo(void *owner);
int Movie_StopVideo(UAddr mpeg, unsigned int *time);
int Movie_UnloadModules(void);
#ifdef __cplusplus
}
#endif

#endif
