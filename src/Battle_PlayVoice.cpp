#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern char *g_BattleVoiceBases[1];

void Battle_PlayVoice(Battle *battle, int arg1, int arg2)
{
    int v;
    battle->startVoice = -1;
    v = Battle_GetStoryVoice(battle);
    if (v != -1) {
        char *s;
        void *snd;
        int z;
        battle->startVoice = v;
        s = g_BattleVoiceBases[v];
        snd = g_Sound;
        z = 0;
        Sound_PlayVoice((SoundView *)snd, (int)s, 1, z, 0, 0x7F);
    }
}
}
