#include "game/layout.h"

extern "C" {

typedef struct S1 S1;

struct S1 {
    char pad0[0x740];
    int cmdPanelKind;
};

extern int Layout_IsMotionStop(void *, int, int);

inline int inline_fn(S1 *arg0)
{
    return arg0->cmdPanelKind;
}

extern int BattleHud_IsCmdPanelDone(S1 *p0)
{
    int new_var;
    volatile char pad;
    new_var = 0x3;
    if (inline_fn(p0) != new_var) {
        return 0;
    }
    int result = Layout_IsMotionStop(p0, inline_fn(p0), new_var);
    if (result == 0) {
        return 0;
    }
    return 0x1;
}
}
