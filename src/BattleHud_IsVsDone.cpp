#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int BattleHud_IsVsDone(BattleHud *hud)
{
    int var_v0;

    var_v0 = 1;
    if (hud->vsStep != -1) {
        var_v0 = Layout_IsMotionStop((Layout *)(void *)((char *)&hud->vsLayout)) != 0;
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
