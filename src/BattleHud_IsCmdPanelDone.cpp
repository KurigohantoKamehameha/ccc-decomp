#include "game/layout.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct S1 S1;

struct S1 {
    char pad0[0x740];
    int cmdPanelKind;
};

inline int inline_fn(S1 *arg0)
{
    return arg0->cmdPanelKind;
}

extern int BattleHud_IsCmdPanelDone(BattleHudView *p0)
{
    int new_var;
    volatile char pad;
    new_var = 0x3;
    if (inline_fn((S1 *)p0) != new_var) {
        return 0;
    }
    int result = Layout_IsMotionStop((Layout *)p0);
    if (result == 0) {
        return 0;
    }
    return 0x1;
}
}
