#include "game/save.h"
#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"
#include "game/level_funcs.h"
#include "game/save_funcs.h"

struct Ls {
    BattleUnit *u[4];
};

inline int Min(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

int Save_StepLevelUp(int *exp, int *level)
{
    if (*level >= 99)
        return 0;
    int step = 10;
    if (g_Save.nextExp < 10 || *exp < 10) {
        int m = Min(g_Save.nextExp, *exp);
        step += m;
        step -= 10;
    }
    g_Save.nextExp -= step;
    *exp -= step;
    int up = g_Save.nextExp <= 0;
    if (up) {
        ++*level;
        g_Save.paramPoints += 3;
        g_Save.newParamPoints += 3;
        g_Save.nextExp = Level_GetNextExp(*level);
        Battle *b = Battle_Get();
        if (b) {
            Ls &l = (*(Ls *)b->units);
            BattleUnit *u = l.u[2];
            if (u) {
                Chara_SetLevel(u->actor, *level);
                Save_RecalcParams(*level);
            }
        }
        Save_FillMasterMp();
        Save_FillServantHpMp();
    }
    return up;
}
