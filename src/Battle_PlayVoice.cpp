#include "game/battle.h"

extern "C" {
extern char *g_BattleVoiceBases[1];
extern void *g_Sound;
int Battle_GetStoryVoice(struct Battle *);
void Sound_PlayVoice(void *, char *, unsigned char, int, void *, int);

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
        Sound_PlayVoice(snd, s, 1, z, 0, 0x7F);
    }
}
}
