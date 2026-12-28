#ifndef GAME_AT3_FUNCS_H
#define GAME_AT3_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int At3_GetState(int channel);
int At3_Init(void);
unsigned char At3_IsBlockDone(int channel);
int At3_IsPlaying(int channel);
int At3_IsValidChannel(int channel);
void At3_SetVolume(int channel, int volume);
int At3_Shutdown(void);
void At3_UpdateDelay(int channel);
#ifdef __cplusplus
}
#endif

#endif
