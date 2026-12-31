#ifndef GAME_MOVIE_VIDEO_FUNCS_H
#define GAME_MOVIE_VIDEO_FUNCS_H

#include "game/ref.h"

typedef struct MovieTime MovieTime;
typedef struct MovieVideo MovieVideo;
typedef struct MovieAu MovieAu;
typedef struct MovieStreamPair MovieStreamPair;

#ifdef __cplusplus
extern "C" {
#endif
void MovieVideo_ClearPause(MovieVideo *movieVideo);
int MovieVideo_ClearFrameSize(MovieVideo *movieVideo);
int MovieVideo_GetCount(MovieVideo *movieVideo);
int MovieVideo_GetFreeCount(MovieVideo *movieVideo);
int MovieVideo_GetMode(MovieVideo *movieVideo);
int MovieVideo_GetTime(MovieVideo *movieVideo, int *outTime);
int MovieVideo_GetFrameSize(MovieVideo *movieVideo, int *outWidth, int *outHeight);
void MovieVideo_GetWriteBuffer(void *movieVideo, unsigned int *outBuffer);
int MovieVideo_IsEnd(MovieVideo *movieVideo);
int MovieVideo_IsPaused(MovieVideo *movieVideo);
int MovieVideo_Push(void *movieVideo);
int MovieVideo_Release(MovieVideo *movieVideo);
int MovieVideo_Reset(MovieVideo *movieVideo);
int MovieVideo_SetMode(MovieVideo *movieVideo, int mode);
int MovieStreamPair_Init(MovieStreamPair *streams, void *videoStream, MovieAu *videoAu, void *audioStream, MovieAu *audioAu);
int MovieVideo_SetTime(MovieVideo *movieVideo, int time);
int MovieVideo_SetFrameSize(MovieVideo *movieVideo, int width, int height);
int MovieVideo_ShowFrame(MovieVideo *movieVideo);
int MovieVideo_ThreadMain(unsigned int argc, REF(MovieTime) *argv);
#ifdef __cplusplus
}
#endif

#endif
