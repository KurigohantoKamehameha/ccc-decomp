extern "C" {
#include "game/battle.h"
#include "game/layout_funcs.h"
#include "game/battle_hud.h"
extern void *g_Sound;
extern int Sound_PlaySeIndex(void *, int, unsigned char, int, int, int);
extern int ServantSkill_Count(int, int);

void BattleHud_EndLevelUp(BattleHud *h)
{
    int changed;
    int v;
    Layout *l;
    h->f85C = 3;
    {
        int on = 1;
        Sound_PlaySeIndex(g_Sound, 0x20, on, 0, 0x7F, 0x40);
    }
    changed = 0;
    v = ServantSkill_Count(0, 0);
    l = &h->l180;
    if (v != h->f870) {
        Battle *b;
        h->f870 = v;
        changed = 1;
        b = Battle_Get();
        if (b) {
            b->flags |= 0x200000;
            h->fAE0 = 0;
            h->f7EC |= 4;
        }
    }
    if (h->f874 <= 0) Layout_PlayMotion(l, 0xB, 1, 0);
    else if (changed) Layout_PlayMotion(l, 0xC, 1, 0);
    else Layout_PlayMotion(l, 0xD, 1, 0);
    h->f874++;
}

}
