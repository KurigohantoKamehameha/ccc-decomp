#ifndef GAME_MOVIE_FUNCS_H
#define GAME_MOVIE_FUNCS_H

typedef struct MovieRing MovieRing;
typedef struct MovieTime MovieTime;
typedef struct MovieVideo MovieVideo;

#ifdef __cplusplus
extern "C" {
#endif
int Movie_CheckBuffered(int *a, int b, int c);
int Movie_CheckEndFlag(int p0);
int Movie_CheckReadDone(void *a);
int Movie_ConvertFrame(MovieVideo *self, void *src);
int Movie_DecodeAudio(unsigned int param_1, int param_2, int param_3, int param_4);
int Movie_DecodeVideo(void *mpeg, void *st, MovieTime *movieTime);
int Movie_FillRing(int argc, MovieRing **argp);
int Movie_FlushVideo(void *mpeg, void *ring, void *au, void *file, void *video, void *flag, unsigned char skip);
int Movie_Init(const char *name);
int Movie_InitFrameBuffer(MovieVideo *movieVideo, void *mpeg, int count, int format, int e);
int Movie_LoadModules(void);
int Movie_Play(int p0);
int Movie_QueryStream(void *mpeg, int p1, int *size, int *offset);
int Movie_RaiseAllFlags(void *arg0);
int Movie_ReadPad(void);
int Movie_ReadSectors(void *buf, int sectors, void *arg2);
void Movie_RingFree(MovieRing *movieRing);
int Movie_Shutdown(void);
void Movie_StartDemo(void *o);
int Movie_StopVideo(unsigned int param_1, unsigned int *param_2);
int Movie_UnloadModules(void);
#ifdef __cplusplus
}
#endif

#endif
