#ifndef GAME_SOUND_SYSTEM_FUNCS_H
#define GAME_SOUND_SYSTEM_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int SoundSystem_Init(void);
int SoundSystem_LoadModules(void);
int SoundSystem_Shutdown(int arg0, int arg1, int arg2, int arg3);
int SoundSystem_UnloadModules(void);
#ifdef __cplusplus
}
#endif

#endif
