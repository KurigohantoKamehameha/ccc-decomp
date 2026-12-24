#ifndef GAME_MOVIE_AUDIO_FUNCS_H
#define GAME_MOVIE_AUDIO_FUNCS_H

typedef struct MovieAudio MovieAudio;

#ifdef __cplusplus
extern "C" {
#endif
int MovieAudio_GetCount(MovieAudio *movieAudio);
int MovieAudio_GetFreeCount(MovieAudio *movieAudio);
int MovieAudio_GetTime(MovieAudio *movieAudio, int *p1Arg);
void MovieAudio_GetWriteBuffer(void *param_1, unsigned int *param_2);
int MovieAudio_Init(MovieAudio *movieAudio, int size, int count, int x);
int MovieAudio_IsEnd(MovieAudio *movieAudio);
int MovieAudio_Output(MovieAudio *movieAudio, void *src, void *arg2);
int MovieAudio_OutputCurrent(MovieAudio *movieAudio);
int MovieAudio_Push(unsigned int *arg0);
int MovieAudio_Release(MovieAudio *movieAudio);
int MovieAudio_Reset(MovieAudio *movieAudio);
unsigned int MovieAudio_SetTime(int param_1, int param_2);
int MovieAudio_ThreadMain(unsigned int argc, void *argpArg);
#ifdef __cplusplus
}
#endif

#endif
