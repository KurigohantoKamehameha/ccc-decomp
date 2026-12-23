extern "C" {
#include "game/types.h"

typedef struct Q { char pad[0x110]; unsigned int f110; int f114; int f118; int f11C; } Q;
void BattleUnit_StartFade(Q *q, unsigned char on, int v)
{
    if (on) q->f110 = q->f110 |= 1; else q->f110 = q->f110 |= 2;
    q->f118 = v;
    q->f114 = 0;
    q->f11C = 0;
}

}
