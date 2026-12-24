#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

struct H {
    BattleHud *s;
    void *l;

    H(BattleHud *a) : s(a), l(((char *)&a->evenLayout)) {}
};

void BattleHud_UpdateEven(BattleHud *hud)
{
    if (hud->evenVisible) {
        H saved(hud);
        int end = Layout_IsMotionStop((Layout *)saved.l);
        hud = saved.s;
        Layout *m = (Layout *)saved.l;
        if (end)
            hud->evenVisible = 0;
        Layout_Update(m);
    }
}
