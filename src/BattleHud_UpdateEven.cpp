#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int Layout_IsMotionStop(void *);
extern "C" void Layout_Update(void *);
struct H { BattleHud *s; void *l; H(BattleHud *a) : s(a), l(((char *)&a->l1E0)) {} };
extern "C" void BattleHud_UpdateEven(BattleHud *s)
{
    if (s->f748) {
        H saved(s);
        int end = Layout_IsMotionStop(saved.l);
        s = saved.s;
        Layout *m = (Layout *)saved.l;
        if (end)
            s->f748 = 0;
        Layout_Update(m);
    }
}
