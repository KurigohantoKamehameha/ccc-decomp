#ifndef GAME_AT3_FUNCS_H
#define GAME_AT3_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int At3_GetState(int i, int arg1, int arg2, int arg3);
int At3_Init(void);
unsigned char At3_IsFinished(int i);
int At3_IsPlaying(int i);
int At3_IsValidChannel(int i);
void At3_SetVolume(int i, int v);
int At3_Shutdown(void);
void At3_UpdateDelay(int i);
#ifdef __cplusplus
}
#endif

#endif
