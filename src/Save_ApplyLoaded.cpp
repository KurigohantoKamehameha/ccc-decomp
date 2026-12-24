extern "C" {
#include "game/save.h"
#include "game/game_flags.h"
#include "game/binder_funcs.h"
#include "game/save_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

inline void SetA(void *s, int v)
{
    Sound_SetBgmLevel((Sound *)s, v);
}

inline void SetB(void *s, unsigned char v)
{
    Sound_SetVoiceLevel((Sound *)s, v);
}

void Save_ApplyLoaded(void)
{
    g_GameState.flags = 0;
    if (g_Save.startFlags & 4) {
        g_Save.startFlags &= ~4;
        Save_StartNewGamePlus();
        g_GameState.nextArea = 0x47;
    } else if (2 & g_Save.startFlags) {
        g_GameState.nextArea = g_Save.resumeArea;
        g_GameState.entryPoint = g_Save.resumeEntryPoint;
    } else
        g_GameState.nextArea = g_Save.checkpointArea;
    g_GameState.fC = -1;
    SetA(g_Sound, (unsigned char)g_Save.config.bgmVolume);
    SetB(g_Sound, g_Save.config.voiceVolume);
    if (g_Save.startFlags & 1)
        g_GameState.flags |= GAME_RESUME_POSITION;
    g_Save.startFlags &= ~3;
    Binder_UseSavedData(g_Save.config.useSavedData != 0);
}
}
