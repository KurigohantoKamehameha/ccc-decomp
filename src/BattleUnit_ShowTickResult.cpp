extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_unit_funcs.h"
}

static inline void A1(struct BattleHud *const &c, const int &t, int f)
{
    int a = -1;
    if (f > 0)
        a = f;
    BattleHud_ShowRecovery(c, t, a, -1, 12, 0, 0, 0);
}

static inline void F(struct BattleHud *const &c, const int &t, int s)
{
    int b;
    if (s > 0)
        b = s;
    else
        b = -1;
    BattleHud_ShowRecovery(c, t, -1, b, 12, 0, 0, 0);
}

void BattleUnit_ShowTickResult(BattleUnit *update)
{
    if (!update->hasTickResult)
        return;
    Battle *battle = 0;
    battle = Battle_Get();
    if (!battle)
        return;
    if (update->tickDamage > 0) {
        BattleHud_ShowDamage(battle->hud, update->side, update->tickDamage, 12, 0, 0, 0);
        BattleUnit_StartAction(update->foe, 4);
    }
    int changed = 0;
    if (update->tickMpLoss > 0) {
        A1(battle->hud, update->side, update->tickMpLoss);
        changed = 1;
    } else if (update->tickRecovery >= 1) {
        F(battle->hud, update->side, update->tickRecovery);
        changed = 1;
    }
    if (changed) {
        BattleUnit_CreateEffect((EventState *)update, 0x119000A, 0, 105, 0, 0);
    }
}
