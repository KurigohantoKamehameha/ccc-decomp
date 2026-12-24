#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_funcs.h"
#include "game/flag_funcs.h"
extern "C" {
struct Fl {
    int w[3];
};

inline bool Bt(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool Any(BattleUnit *u)
{
    int n = 0;
    const int (*f)[3] = (const int (*)[3])((Fl *)u->effects);
    for (int i = 0; i < 7; i++)
        if (Bt(f, i, 0x15))
            n++;
    return n > 0;
}

inline int Judge(int *c)
{
    int r;
    if (c[0] == 1) {
        switch (c[1]) {
        case 1:
            return 2;
        case 3:
            return 1;
        case 0:
        case 2:
            return 0;
        }
        return 0;
    } else if (c[0] == 2) {
        switch (c[1]) {
        case 0:
        case 3:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        }
        return 0;
    } else if (c[0] == 3) {
        switch (c[1]) {
        case 3:
            return 2;
        case 0:
        case 1:
            return 0;
        case 2:
            return 1;
        }
        return 0;
    } else {
        r = -1;
        if (c[0] == 0) {
            r = c[1] == 0 ? -1 : 1;
        }
    }
    return r;
}

int Battle_JudgeCmds(Battle *battle, int *c)
{
    BattleUnit **us = battle->units;
    if (Any(us[0]))
        return 0;
    if (Any(us[1]))
        return 1;
    if (BattleCmd_IsSkill(c[0]) && BattleCmd_IsSkill(c[1]))
        return -1;
    if (BattleCmd_IsSkill(c[0])) {
        if (c[1] == 0)
            return -1;
        return 1;
    }
    if (BattleCmd_IsSkill(c[1])) {
        if (c[0] == 0)
            return -1;
        return 0;
    }
    return Judge(c);
}
}
