#ifndef GAME_MOVIE_AUDIO_FUNCS_H
#define GAME_MOVIE_AUDIO_FUNCS_H

#include "game/addr.h"

typedef struct MovieAudio MovieAudio;

#ifdef __cplusplus
extern "C" {
#endif
int MovieAudio_GetCount(MovieAudio *movieAudio);
int MovieAudio_GetFreeCount(MovieAudio *movieAudio);
int MovieAudio_GetTime(MovieAudio *movieAudio, int *outTime);
void MovieAudio_GetWriteBuffer(void *movieAudio, unsigned int *outBuffer);
int MovieAudio_Init(MovieAudio *movieAudio, int size, int count, Addr sync);
int MovieAudio_IsEnd(MovieAudio *movieAudio);
int MovieAudio_Output(MovieAudio *movieAudio, void *src, void *arg2);
int MovieAudio_OutputCurrent(MovieAudio *movieAudio);
int MovieAudio_Push(unsigned int *movieAudio);
int MovieAudio_Release(MovieAudio *movieAudio);
int MovieAudio_Reset(MovieAudio *movieAudio);
unsigned int MovieAudio_SetTime(Addr movieAudio, int time);
int MovieAudio_ThreadMain(unsigned int argc, void *argp);
#ifdef __cplusplus
}
#endif

#endif
