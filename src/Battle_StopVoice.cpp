#include "game/battle.h"

extern "C" int g_Sound;
extern "C" int Sound_IsStreamPlaying(int, int);
extern "C" int Sound_StopVoice(int, int, int);

extern "C" void Battle_StopVoice(Battle *battle)
{
    int result = Sound_IsStreamPlaying(g_Sound, 1);
    if (result != 0) {
        Sound_StopVoice(g_Sound, 1, 0);
    }
    battle->startVoice = -1;
}
