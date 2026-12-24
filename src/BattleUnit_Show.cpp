#include "game/battle_unit.h"

extern "C" {
extern int BattleUnit_CheckCond(BattleUnit *, int);
extern void BattleUnit_GetTargets(BattleUnit *, int, BattleUnit **);

int BattleUnit_Show(BattleUnit *state, unsigned char value, int group, int kind)
{
    int ready = BattleUnit_CheckCond(state, kind);
    if (ready) {
        if (group == 0) {
            state->visible = value;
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
                        state->visible = value;
                    } else {
                        BattleUnit_Show(entry, value, 0, 0);
                    }
                }
                ++j;
                ++cursor;
            } while (j < 4);
        }
    }
    return ready;
}
}
