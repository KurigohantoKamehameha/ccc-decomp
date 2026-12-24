#ifndef GAME_MOVIE_VIDEO_FUNCS_H
#define GAME_MOVIE_VIDEO_FUNCS_H

typedef struct MovieTime MovieTime;
typedef struct MovieVideo MovieVideo;

#ifdef __cplusplus
extern "C" {
#endif
void MovieVideo_ClearPause(MovieVideo *movieVideo);
int MovieVideo_ClearWindow(MovieVideo *movieVideo);
int MovieVideo_GetCount(MovieVideo *movieVideo);
int MovieVideo_GetFreeCount(MovieVideo *movieVideo);
int MovieVideo_GetMode(MovieVideo *movieVideo);
int MovieVideo_GetTime(MovieVideo *movieVideo, int *p1Arg);
int MovieVideo_GetWindow(MovieVideo *movieVideo, int *p1, int *p2);
void MovieVideo_GetWriteBuffer(void *param_1, unsigned int *param_2);
int MovieVideo_IsEnd(MovieVideo *movieVideo);
int MovieVideo_IsPaused(MovieVideo *movieVideo);
int MovieVideo_Push(void *arg0);
int MovieVideo_Release(MovieVideo *movieVideo);
int MovieVideo_Reset(MovieVideo *movieVideo);
int MovieVideo_SetMode(MovieVideo *movieVideo, int p1);
int MovieVideo_SetSize(MovieVideo *movieVideo, int p1, int p2, int p3, int p4);
int MovieVideo_SetTime(MovieVideo *movieVideo, int p1);
int MovieVideo_SetWindow(MovieVideo *movieVideo, int p1, int p2);
int MovieVideo_ShowFrame(MovieVideo *movieVideo);
int MovieVideo_ThreadMain(unsigned int argc, MovieTime **argv);
#ifdef __cplusplus
}
#endif

#endif
