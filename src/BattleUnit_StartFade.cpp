extern "C" {
#include "game/types.h"
#include "game/battle_unit.h"
void BattleUnit_StartFade(BattleUnit *q, unsigned char on, int v)
{
    if (on) q->fadeFlags = q->fadeFlags |= 1; else q->fadeFlags = q->fadeFlags |= 2;
    q->fadeFrames = v;
    q->fadeFrame = 0;
    q->f11C = 0;
}

}
