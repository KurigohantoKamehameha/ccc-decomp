#include "game/battle_hud_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void BattleHud_DrawUnitPanels(BattleHud *battleHud)
{
    int var_s1;

    var_s1 = 0;
    do {
        BattleHud_DrawUnitPanel(battleHud, var_s1);
        var_s1 += 1;
    } while (var_s1 < 2);
}

#ifdef __cplusplus
}
#endif
