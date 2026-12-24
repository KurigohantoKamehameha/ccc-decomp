#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
extern "C" {
inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline BattleUnit *V(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return *u;
}

void BattleUnit_GetTargets(BattleUnit *unit, int kind, BattleUnit **out)
{
    switch (kind) {
    case 0:
        *out = unit;
        break;
    case 1: {
        BattleUnit *u = unit->foe;
        if (u)
            *out = u;
        break;
    }
    case 2: {
        if (unit->master)
            *out = unit->master;
        else {
            BattleUnit *u = unit->servant;
            if (u)
                *out = u;
        }
        break;
    }
    case 3: {
        Battle *b = Battle_Get();
        if (b) {
            int i = 0;
            int n = 0;
            BattleUnit **p = out;
            out = b->units;
            for (; i < 4; i++, out++) {
                BattleUnit *u = V(out, i);
                if (u && i != unit->side) {
                    p[n] = u;
                    n++;
                }
            }
        }
        break;
    }
    case 4: {
        Battle *b = Battle_Get();
        if (b) {
            int i = 0;
            int n = 0;
            BattleUnit **p = out;
            out = b->units;
            for (; i < 4; i++, out++) {
                BattleUnit *u = V(out, i);
                if (u && u->role == 2) {
                    p[n] = u;
                    n++;
                }
            }
        }
        break;
    }
    case 5: {
        Battle *b = Battle_Get();
        if (b) {
            for (int i = 0; i < 4; i++) {
                BattleUnit *u = At(b->units, i);
                if (u && (u->role == 1 || u->role == 3)) {
                    *out = u;
                    out++;
                }
            }
        }
        break;
    }
    }
}
}
