#include "game/chara_funcs.h"
#include "game/recovery_funcs.h"

int Recovery_HealMpPercent(Actor *actor, Actor *actor2, int b, unsigned char arg3)
{
    int r = (int)((float)(Chara_GetMaxMp(actor2) * b) / 100.0f);
    if (r > 0)
        Chara_AddMp(actor2, r);
    return r;
}
