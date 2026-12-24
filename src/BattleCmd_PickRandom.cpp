#include "game/rng.h"
#include "game/battle_cmd_funcs.h"

int BattleCmd_PickRandom(int any, int skip)
{
    Rng r;
    int ret;
    if (any == 0) {
        ret = r.Next() % 3 + 1;
    } else {
        int c[3];
        int i, n, v;
        for (i = 0; i < 3; i++)
            c[i] = 0;
        n = 0;
        for (i = 0; i < 3; i++)
            if (i + 1 != skip)
                c[n++] = i + 1;
        ret = c[r.Next() % n];
    }
    return ret;
}
