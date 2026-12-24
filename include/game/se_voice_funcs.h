#ifndef GAME_SE_VOICE_FUNCS_H
#define GAME_SE_VOICE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int SeVoice_BindBank(int a, int b, int c);
void SeVoice_Clear(void);
int SeVoice_EndThread(void);
void SeVoice_FadeVolume(int p0, int p1, int p2);
int SeVoice_Find(int key);
int SeVoice_FindFirstBit(unsigned int m);
int SeVoice_Init(void);
int SeVoice_IsPlaying(int id);
int SeVoice_Play(int bank, int prog, int tone, int fade, int vol, int pan, unsigned char single);
void SeVoice_ReleaseAll(void);
void SeVoice_ReleaseBankNotes(int arg0);
void SeVoice_SetPan(int arg0, int arg1, int arg2, int arg3);
void SeVoice_SetVolume(int param_1, unsigned int param_2);
int SeVoice_Shutdown(void);
int SeVoice_ThreadMain(void);
void SeVoice_UnbindBank(int a);
void SeVoice_UpdateFinished(void);
#ifdef __cplusplus
}
#endif

#endif
