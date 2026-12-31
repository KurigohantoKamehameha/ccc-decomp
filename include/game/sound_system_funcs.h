#ifndef GAME_SOUND_SYSTEM_FUNCS_H
#define GAME_SOUND_SYSTEM_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
int SoundSystem_Init(void);
int SoundSystem_LoadModules(void);
int SoundSystem_Shutdown(Addr arg0);
int SoundSystem_UnloadModules(void);
#ifdef __cplusplus
}
#endif

#endif
