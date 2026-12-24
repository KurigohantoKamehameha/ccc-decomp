#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int Layout_IsMotionStop(void *);
extern "C" void Layout_Update(void *);

struct H {
    BattleHud *s;
    void *l;

    H(BattleHud *a) : s(a), l(((char *)&a->evenLayout)) {}
};

extern "C" void BattleHud_UpdateEven(BattleHud *hud)
{
    if (hud->evenVisible) {
        H saved(hud);
        int end = Layout_IsMotionStop(saved.l);
        hud = saved.s;
        Layout *m = (Layout *)saved.l;
        if (end)
            hud->evenVisible = 0;
        Layout_Update(m);
    }
}
