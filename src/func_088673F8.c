#include "game/battle_unit.h"

extern int func_08866618(BattleUnit *, int);
extern void func_088666F0(BattleUnit *, int, BattleUnit **);

int func_088673F8(BattleUnit *state, unsigned char value, int group, int kind)
{
    int ready = func_08866618(state, kind);
    if (ready) {
        if (group == 0) {
            state->f11E4 = value;
        } else {
            BattleUnit *entries[4];
            int i = 0;
            do {
                entries[i] = 0;
                ++i;
            } while (i < 4);
            func_088666F0(state, group, entries);
            int j = 0;
            BattleUnit **cursor = entries;
            do {
                BattleUnit *entry = *cursor;
                if (entry) {
                    if (entry == state) {
                        state->f11E4 = value;
                    } else {
                        func_088673F8(entry, value, 0, 0);
                    }
                }
                ++j;
                ++cursor;
            } while (j < 4);
        }
    }
    return ready;
}
