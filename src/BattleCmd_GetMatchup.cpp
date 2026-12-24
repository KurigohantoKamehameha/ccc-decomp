#include "game/battle_cmd_funcs.h"

extern "C" {
int BattleCmd_GetMatchup(int a, int b)
{
    int r = 0;
    if (a == 1) {
        if (b == 0)
            r = 3;
        else if (b == 1)
            r = 2;
        else if (b == 2)
            r = 1;
    } else if (a == 2) {
        if (b == 0)
            r = 1;
        else if (b == 1)
            r = 3;
        else if (b == 2)
            r = 2;
    } else if (a == 3) {
        if (b == 0)
            r = 2;
        else if (b == 1)
            r = 1;
        else if (b == 2)
            r = 3;
    }
    return r;
}
}
