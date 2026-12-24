#include "game/battle.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Battle_UpdateCmdInput(Battle *battle)
{
    int var_s1;

    battle->phase = 4;
    var_s1 = 0;
    if (BattleHud_IsCmdPanelReady(battle->hud) != 0) {
        var_s1 = Battle_UpdateCmdSelect(battle);
        if ((var_s1 != 0) && (BattleEffect_IsCommonLoaded() == 0)) {
            var_s1 = 0;
        }
    }
    return var_s1;
}

#ifdef __cplusplus
}
#endif
