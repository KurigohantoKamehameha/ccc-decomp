#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/rng.h"
#include "game/battle_funcs.h"
#include "game/master_funcs.h"
extern "C" {
BattlePattern BattleUnit_PickPattern(BattleUnit *, BattleSide *, int *, int *, int *, int *);

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline int Pick(BattleUnit *unit)
{
    int a[4] = {-1, -1, -1, -1};
    for (int i = 0; i < 4; i++)
        a[i] = -1;
    int n = 0;
    for (int k = 0; k < 4; k++) {
        int m = Master_GetEquipSkillAt(unit->actor, k, 2);
        if (m != -1)
            a[n++] = m;
    }
    int r = -1;
    if (n > 0) {
        Rng g;
        r = a[g.Next() % n];
    }
    return r;
}

void Battle_PickCmds(Battle *battle, int idx)
{
    int cmd = 0, v1 = -1, rate = 0, v3 = -1;
    BattleUnit **us;
    battle->side[idx].pattern =
        BattleUnit_PickPattern(At(us = battle->units, idx), &battle->side[idx], &cmd, &v1, &rate, &v3);
    battle->side[idx].cmdCount = 6;
    BattleUnit *unit = At(us, idx);
    if (unit)
        unit->patternIndex = v3;
    if (!Battle_IsAutoBattle())
        Battle_RollHiddenCmds(battle, idx);
    BattleUnit *partner = idx == 0 ? us[2] : us[3];
    if (cmd && partner) {
        int slot = -1;
        bool hit;
        if (rate <= 0)
            hit = false;
        else if (rate >= 100)
            hit = true;
        else {
            Rng r;
            hit = rate >= r.Next() % 100 + 1;
        }
        if (hit) {
            if (cmd == 5) {
                int a[4] = {-1, -1, -1, -1};
                for (int i = 0; i < 4; i++)
                    a[i] = -1;
                int n = 0;
                for (int k = 0; k < 4; k++) {
                    int m = Master_GetEquipSkillAt(partner->actor, k, 2);
                    if (m != -1)
                        a[n++] = m;
                }
                if (n > 0) {
                    Rng g;
                    slot = a[g.Next() % n];
                }
            } else
                slot = Master_GetEquipSkillAt(partner->actor, cmd - 1, 2);
        }
        if (slot != -1) {
            battle->side[idx].support.kind = 1;
            battle->side[idx].support.skill = slot;
            battle->side[idx].supportAction = v1;
        }
    }
    Battle_ResolveRandomCmds(battle, idx);
}
}
