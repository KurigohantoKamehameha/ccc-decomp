#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/sound_funcs.h"

extern "C" int g_Sound;

void Battle_StopVoice(Battle *battle)
{
    int result = Sound_IsStreamPlaying((Sound *)g_Sound, 1);
    if (result != 0) {
        Sound_StopVoice((Sound *)g_Sound, 1, 0);
    }
    battle->startVoice = -1;
}
