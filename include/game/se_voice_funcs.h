#ifndef GAME_SE_VOICE_FUNCS_H
#define GAME_SE_VOICE_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
int SeVoice_BindBank(Addr bank, Addr header, Addr body);
void SeVoice_Clear(void);
int SeVoice_EndThread(void);
void SeVoice_FadeVolume(Addr id, int volume, int frames);
int SeVoice_Find(Addr key);
int SeVoice_FindFirstBit(unsigned int mask);
int SeVoice_Init(void);
int SeVoice_IsPlaying(int id);
int SeVoice_Play(int bank, int program, int tone, int fade, int volume, int pan, unsigned char single);
void SeVoice_ReleaseAll(void);
void SeVoice_ReleaseBankNotes(int bank);
void SeVoice_SetPan(Addr id, int pan, int arg2, int arg3);
void SeVoice_SetVolume(Addr id, unsigned int volume);
int SeVoice_Shutdown(void);
int SeVoice_ThreadMain(void);
void SeVoice_UnbindBank(int id);
void SeVoice_UpdateFinished(void);
#ifdef __cplusplus
}
#endif

#endif
