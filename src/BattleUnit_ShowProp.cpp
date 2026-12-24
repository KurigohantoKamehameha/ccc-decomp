#include "game/battle_unit.h"

extern "C" {
extern int BattleUnit_CheckCond(BattleUnit *, int);
extern void BattleUnit_GetTargets(BattleUnit *, int, BattleUnit **);

int BattleUnit_ShowProp(BattleUnit *state, unsigned char value, int group, int kind)
{
    int ready = BattleUnit_CheckCond(state, kind);
    if (ready) {
        if (group == 0) {
            state->propVisible = value;
        } else {
            BattleUnit *entries[4];
            int i = 0;
            do {
                entries[i] = 0;
                ++i;
            } while (i < 4);
            BattleUnit_GetTargets(state, group, entries);
            int j = 0;
            BattleUnit **cursor = entries;
            do {
                BattleUnit *entry = *cursor;
                if (entry) {
                    if (entry == state) {
                        state->propVisible = value;
                    } else {
                        BattleUnit_ShowProp(entry, value, 0, 0);
                    }
                }
                ++j;
                ++cursor;
            } while (j < 4);
        }
        return 1;
    }
    return 0;
}
}
