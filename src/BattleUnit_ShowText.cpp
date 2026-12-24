#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_unit_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int BattleUnit_ShowText(BattleUnit *unit, int arg1, int frames, int arg3)
{
    int temp_v0;

    if (BattleUnit_CheckCond(unit, arg3) != 0) {
        temp_v0 = (int)Battle_GetHud();
        if (temp_v0 != 0) {
            BattleHud_ShowText((BattleHud *)temp_v0, arg1, frames);
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
