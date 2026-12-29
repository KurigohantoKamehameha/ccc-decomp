#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/vec_copy.h"
#include "game/battle_hud_funcs.h"
#include "game/sound_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"
#include "game/sound_globals.h"

struct Hit {
    int frame, source, sound, bone, effect, addsEffect, action;
    Pos3W v;
    unsigned char applies, mode;

    Hit()
    {
        action = -1;
        addsEffect = -1;
        effect = -1;
        bone = -1;
        frame = -1;
        source = 0;
        v = Pos3W(0.0f, 0.0f, 0.0f);
        applies = 1;
        mode = 0;
        sound = 100;
    }
};

extern "C" {
struct Hud;

int BattleUnit_IsActionDone(BattleUnit *);
void BattleUnit_StartAction(BattleUnit *, int);
void BattleUnit_StartHitEffect(BattleUnit *, Hit);

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

int Battle_UpdateRevive(Battle *battle)
{
    int res = 0;
    int n = 0;
    if (battle->revived[0] && battle->revived[1]) {
        if (!Sound_IsStreamPlaying((Sound *)g_Sound, 1))
            n = 4;
    } else {
        for (int i = 0; i < 4; i++) {
            bool has = At(battle->units, i) != 0;
            if (has) {
                BattleUnit *unit = At(battle->units, i);
                if (unit->state == 6 && battle->revived[i]) {
                    if (BattleUnit_IsActionDone(unit)) {
                        BattleUnit_StartAction(unit, 7);
                        int dmg = (int)((float)(Chara_GetMaxHp(unit->actor) * battle->reviveHpPercent[i]) / 100.0f);
                        BattleHud_ShowRecovery((BattleHud *)((Hud *)g_Battle->hud), unit->side, dmg, -1, 12, 0, 0, 0);
                        Chara_SetHp(unit->actor, dmg);
                        Hit hit;
                        int act = 0;
                        if (unit->kind == 0x16)
                            act = 4;
                        hit.bone = act;
                        hit.effect = 0x103401E;
                        BattleUnit_StartHitEffect(unit, hit);
                    }
                } else if (unit->state != 7)
                    n++;
            } else
                n++;
        }
    }
    if (n >= 4) {
        battle->stateFlags &= ~0x20;
        battle->revived[1] = 0;
        battle->revived[0] = 0;
        if (Battle_HasSupportAction(battle)) {
            battle->stateFlags |= 8;
            Battle_StartSupportAction(battle);
        } else if (battle->extraAttacker != -1)
            Battle_StartExtraAttack(battle);
        else if (Battle_HasFoeSkill10(battle)) {
            battle->stateFlags |= 0x40;
            Battle_StartFoeSkill10(battle);
        } else if (Battle_IsHouguFieldOver(battle)) {
            battle->stateFlags |= 0x10;
            Battle_StartHouguFieldEnd(battle);
        } else if (battle->stateFlags & 0x100) {
            battle->stateFlags &= ~0x100;
            battle->stateFlags |= 1;
        } else
            res = Battle_NextAction(battle);
    }
    return res;
}
}
