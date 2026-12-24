#include "game/battle.h"

extern "C" int g_Sound;
extern "C" int Sound_IsStreamPlaying(int, int);

extern "C" int Battle_IsStartVoicePlaying(Battle *battle)
{
    if (!(battle->startVoice == -1)) {
        int result = Sound_IsStreamPlaying(g_Sound, 1);
        if (result != 0) {
            return 1;
        }
        battle->startVoice = -1;
        return 0;
    }
    return 0;
}
