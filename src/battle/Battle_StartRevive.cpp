#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/vec_copy.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/hit_effect_params.h"
#include "game/chara_funcs.h"
#include "game/battle_hud_funcs.h"

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_StartRevive(Battle *battle)
{
    BattleUnit **units = battle->units;
    if (battle->revived[0] && battle->revived[1]) {
        for (int i = 0; i < 2; i++) {
            BattleUnit *unit = At(units, i);
            int dmg = (int)((float)(Chara_GetMaxHp(unit->actor) * battle->reviveHpPercent[i]) / 100.0f);
            BattleHud_ShowRecovery(g_Battle->hud, unit->side, dmg, -1, 12, 0, 0, 0);
            Chara_SetHp(unit->actor, dmg);
            HitEffectParams hit;
            hit.sound = 100;
            hit.bone = 0;
            hit.effect = 0x103401E;
            BattleUnit_StartHitEffect(unit, hit);
            if (i == 0)
                BattleUnit_PlayVoice(unit, 0x15, 0);
        }
    } else {
        for (int i = 0; i < 2; i++)
            if (battle->revived[i])
                BattleUnit_StartAction(At(units, i), 6);
    }
}
