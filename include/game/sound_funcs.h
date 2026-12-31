#ifndef GAME_SOUND_FUNCS_H
#define GAME_SOUND_FUNCS_H

#include "game/addr.h"

typedef struct Atrac Atrac;
typedef struct Sound Sound;
typedef struct LoadedBankList LoadedBankList;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void Sound_ApplyStreamVolume(Sound *sound, int channel, int volume);
void Sound_CloseStreams(Sound *sound);
Sound *Sound_Ctor(Sound *sound);
void Sound_Dtor(Sound *sound, int flag);
void Sound_DtorTrap(void);
void Sound_FadeOutStreams(Sound *sound, int frames);
void Sound_FadeSeVolume(Sound *sound, void *handle, int volume, int frames);
int Sound_FreeBank(Sound *sound, int id);
int Sound_GetAt3State(int channel);
int Sound_GetStopTimeAt3(int channel);
void Sound_Init(Sound *sound);
int Sound_IsChannelStarted(void *o, int channel);
int Sound_IsStreamPlaying(Sound *sound, int channel);
int Sound_IsVoicePlaying(Sound *sound, int voiceId);
int Sound_LoadBank(Sound *sound, int id);
void *Sound_LoadFile(void *x, char *path);
int Sound_LoadPbd(Sound *sound, const char *basePath);
int Sound_PlayAt3(Atrac *atrac);
int Sound_PlaySe(Sound *sound, int bank, int program, int tone, unsigned char single, int fade, int volume, int pan);
void Sound_PlaySeAt(int p0, Addr p1, float arg2, float arg3, float arg4, float arg5);
int Sound_PlaySeAtPos(Addr sound, int id, void *pos, float near, float far, float volNear, float volFar);
int Sound_PlaySeIndex(Sound *sound, int id, unsigned char single, int fade, int volume, int pan);
int Sound_PlayVoice(Sound *sound, Addr id, int channel, unsigned char resume, int fade, int volume);
void Sound_QueueSe(Sound *sound, int seId, int delay, unsigned char single, int fade, int volume, int pan);
int Sound_ReleaseAllBanks(Sound *sound);
void Sound_ReleaseSe(Addr unused, int id, int fade);
void Sound_SetBgmLevel(Sound *sound, unsigned char level);
void Sound_SetSePan(Sound *sound, Addr handle, int pan);
void Sound_SetSeVolume(Sound *sound, void *handle, int volume);
void Sound_SetStreamVolume(Addr sound, int channel, int fadeFrames, int volume);
void Sound_SetVoiceLevel(Sound *sound, unsigned char level);
void Sound_Shutdown(Sound *sound);
void Sound_SilenceStreams(Sound *sound);
int Sound_StartThread(void);
void Sound_StopAt3(int channel);
void Sound_StopBank(Sound *sound, int bank);
void Sound_StopNote(int id, int fadeFrames);
void Sound_StopEffects(Sound *sound);
void Sound_StopVoice(Sound *sound, int channel, int fadeFrames);
void Sound_StopVoiceById(Addr sound, int id, int fadeFrames);
int Sound_UnloadBank(LoadedBankList *banks, int id);
void Sound_Update(Sound *sound);
void Sound_UpdateQueuedSe(Sound *sound);
void Sound_UpdateSePos(Sound *sound, Addr handle, const Vec3 *pos, float near, float far, float volNear, float volFar);
#ifdef __cplusplus
}
#endif

#endif
