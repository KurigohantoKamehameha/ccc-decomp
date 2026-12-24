#ifndef GAME_SOUND_FUNCS_H
#define GAME_SOUND_FUNCS_H

typedef struct Atrac Atrac;
typedef struct Sound Sound;
typedef struct SoundView SoundView;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Sound_ApplyStreamVolume(Sound *s, int ch, int vol);
void Sound_CloseStreams(Sound *sound);
Sound *Sound_Ctor(Sound *sound);
void Sound_Dtor(Sound *s, int flag);
void Sound_DtorTrap(void);
void Sound_FadeOutStreams(Sound *s, int frames);
void Sound_FadeSeVolume(Sound *s, void *ch, int vol, int arg);
int Sound_FreeBank(Sound *s, int i);
int Sound_GetAt3State(int a);
int Sound_GetStopTimeAt3(int i);
void Sound_Init(SoundView *s);
int Sound_IsChannelStarted(void *o, int i);
int Sound_IsStreamPlaying(Sound *sound, int x);
int Sound_IsVoicePlaying(Sound *o, int i);
int Sound_LoadBank(Sound *s, int id);
void *Sound_LoadFile(void *x, char *src);
int Sound_LoadPbd(Sound *sound, const char *n);
int Sound_PlayAt3(Atrac *a);
int Sound_PlaySe(Sound *s, int id, int a, int b, unsigned char flag, int c, int vol, int pan);
void Sound_PlaySeAt(int p0, int p1, float arg2, float arg3, float arg4, float arg5);
int Sound_PlaySeAtPos(int snd, int id, void *c, float a, float b, float d, float e);
int Sound_PlaySeIndex(Sound *s, int id, unsigned char c, int d, int e, int f);
int Sound_PlayVoice(SoundView *s, int id, int ch, unsigned char resume, int fade, int vol);
void Sound_QueueSe(Sound *s, int a, int b, unsigned char c, int d, int e, int f);
int Sound_ReleaseAllBanks(Sound *o);
void Sound_ReleaseSe(int unused, int id, int fade);
void Sound_SetBgmLevel(Sound *s, unsigned char vol);
void Sound_SetSePan(Sound *sound, int ch, int vol);
void Sound_SetSeVolume(Sound *s, void *ch, int vol);
void Sound_SetStreamVolume(int arg0, int arg1, int arg2, int arg3);
void Sound_SetVoiceLevel(Sound *s, unsigned char vol);
void Sound_Shutdown(Sound *sound, int b, int c, int d);
void Sound_SilenceStreams(Sound *sound);
int Sound_StartThread(void);
void Sound_StopAt3(int i);
void Sound_StopBank(Sound *o, int i);
void Sound_StopNote(int id, int n);
void Sound_StopStream(Sound *s);
void Sound_StopVoice(Sound *sound, int i, int n);
void Sound_StopVoiceById(int arg0, int arg1, int arg2);
int Sound_UnloadBank(Sound *sound, int id);
void Sound_Update(Sound *s);
void Sound_UpdateQueuedSe(Sound *o);
void Sound_UpdateSePos(Sound *mgr, int h, const Vec3 *pos, float near, float far, float volNear, float volFar);
#ifdef __cplusplus
}
#endif

#endif
