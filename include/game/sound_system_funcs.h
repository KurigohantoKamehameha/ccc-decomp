#ifndef GAME_SOUND_SYSTEM_FUNCS_H
#define GAME_SOUND_SYSTEM_FUNCS_H

extern "C" {
int SoundSystem_Init(void);
int SoundSystem_LoadModules(void);
int SoundSystem_Shutdown(int arg0, int arg1, int arg2, int arg3);
int SoundSystem_UnloadModules(void);
}

#endif
