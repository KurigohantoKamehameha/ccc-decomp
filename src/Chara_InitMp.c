#include "game/save.h"
void Chara_RecalcMaxMp(void *, int);
void Chara_FillMp(void *, int, int);
void Chara_InitMp(void *actor)
{
    Chara_RecalcMaxMp(actor, 0);
    if (g_GameState.flags & 0x40)
        Chara_FillMp(actor, 1, 0);
    else
        Chara_FillMp(actor, 0, 0);
}
