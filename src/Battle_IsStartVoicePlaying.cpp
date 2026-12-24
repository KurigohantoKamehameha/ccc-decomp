#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

int Battle_IsStartVoicePlaying(Battle *battle)
{
    if (!(battle->startVoice == -1)) {
        int result = Sound_IsStreamPlaying((Sound *)g_Sound, 1);
        if (result != 0) {
            return 1;
        }
        battle->startVoice = -1;
        return 0;
    }
    return 0;
}
