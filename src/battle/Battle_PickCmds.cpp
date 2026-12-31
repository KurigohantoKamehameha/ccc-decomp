#include "game/ref.h"
#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/rng.h"
#include "game/battle_funcs.h"
#include "game/master_funcs.h"

#ifdef CCC_PORT
extern "C" void BattleUnit_PickPattern(BattlePattern *, BattleUnit *, BattleSide *, int *, int *, int *, int *);

// On the PSP a returned struct is an output pointer. Other machines pass the two in different ways.
inline BattlePattern BattleUnit_PickPattern(
    BattleUnit *unit, BattleSide *side, int *cmd, int *slot, int *rate, int *index)
{
    BattlePattern pattern;
    BattleUnit_PickPattern(&pattern, unit, side, cmd, slot, rate, index);
    return pattern;
}
#endif

extern "C" {
#ifndef CCC_PORT
BattlePattern BattleUnit_PickPattern(BattleUnit *, BattleSide *, int *, int *, int *, int *);
#endif

inline BattleUnit *At(REF(BattleUnit) * u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_PickCmds(Battle *battle, int side)
{
    int cmd = 0, supportSlot = -1, rate = 0, patternIndex = -1;
    REF(BattleUnit) * units;
    battle->side[side].pattern = BattleUnit_PickPattern(
        At(units = battle->units, side), &battle->side[side], &cmd, &supportSlot, &rate, &patternIndex);
    battle->side[side].cmdCount = 6;
    BattleUnit *unit = At(units, side);
    if (unit)
        unit->patternIndex = patternIndex;
    if (!Battle_IsAutoBattle())
        Battle_RollHiddenCmds(battle, side);
    BattleUnit *partner = side == 0 ? units[2] : units[3];
    if (cmd && partner) {
        int slot = -1;
        bool happens;
        if (rate <= 0)
            happens = false;
        else if (rate >= 100)
            happens = true;
        else {
            Rng rng;
            happens = rate >= rng.Next() % 100 + 1;
        }
        if (happens) {
            if (cmd == 5) {
                int skills[4] = {-1, -1, -1, -1};
                for (int i = 0; i < 4; i++)
                    skills[i] = -1;
                int count = 0;
                for (int k = 0; k < 4; k++) {
                    int equipSkill = Master_GetEquipSkillAt(partner->actor, k, 2);
                    if (equipSkill != -1)
                        skills[count++] = equipSkill;
                }
                if (count > 0) {
                    Rng roll;
                    slot = skills[roll.Next() % count];
                }
            } else
                slot = Master_GetEquipSkillAt(partner->actor, cmd - 1, 2);
        }
        if (slot != -1) {
            battle->side[side].support.kind = 1;
            battle->side[side].support.skill = slot;
            battle->side[side].supportAction = supportSlot;
        }
    }
    Battle_ResolveRandomCmds(battle, side);
}
}
