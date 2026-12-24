#include "game/save.h"
#include "game/game_flags.h"
struct Actor;

extern "C" {
void Chara_RecalcMaxMp(void *, int);
void Chara_FillMp(void *, int, int);

void Chara_InitMp(Actor *actor)
{
    Chara_RecalcMaxMp(actor, 0);
    if (g_GameState.flags & GAME_DUNGEON)
        Chara_FillMp(actor, 1, 0);
    else
        Chara_FillMp(actor, 0, 0);
}
}
