extern "C" {
#include "game/types.h"
#include "game/battle_unit.h"
void BattleUnit_StartFade(BattleUnit *q, unsigned char on, int v)
{
    if (on) q->f110 = q->f110 |= 1; else q->f110 = q->f110 |= 2;
    q->f118 = v;
    q->f114 = 0;
    q->f11C = 0;
}

}
