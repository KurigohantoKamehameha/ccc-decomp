#include "game/funcs.h"
#include "game/battle.h"
#include "game/actor.h"

extern "C" {
extern int BattleEffect_GetFieldSlot(void);
extern float Chara_GetHpPercent(Actor *);

int BattleUnit_CanUseSkill(BattleUnit *state, int skill, int slot)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    int allowed = 0;
    int phase = BattleEffect_GetFieldSlot();
    switch (SkillData_Get26(skill)) {
    case -1:
    case 0:
    case 1:
    case 2:
    case 11:
    case 12:
        allowed = 1;
        break;
    case 3:
        if (phase == 1)
            allowed = 1;
        break;
    case 4:
        if (state->chargeLevel >= 2)
            allowed = 1;
        break;
    case 5:
        if (state->chargeLevel >= 1)
            allowed = 1;
        break;
    case 6:
        if (state->chargeLevel >= 3)
            allowed = 1;
        break;
    case 7:
        if (state->chargeLevel >= 5)
            allowed = 1;
        break;
    case 8:
        if (Chara_GetHpPercent(state->actor) <= 30.0f)
            allowed = 1;
        break;
    case 9:
        if (slot >= 0) {
            BattleSide *sides = battle->side;
            unsigned char *flags = (unsigned char *)sides[state->side].skillUsed;
            if (flags[slot])
                allowed = 1;
            else {
                int *actions = battle->actions;
                if (actions[slot] == 2)
                    allowed = 1;
            }
        }
        break;
    case 10:
        if (state->side == 0) {
            if (phase == 1)
                allowed = 1;
        } else if (state->side == 1 && phase == 2) {
            allowed = 1;
        }
        break;
    }
    return allowed;
}
}
