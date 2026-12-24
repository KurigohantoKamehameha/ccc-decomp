#include "game/battle_cmd_funcs.h"

extern "C" {
unsigned int BattleCmd_GetHitKind(int param_1)
{
    unsigned int uVar1;

    uVar1 = 0;
    if (param_1 < 2) {
        if (param_1 > 0) {
            return 1;
        }
    } else {
        if (param_1 < 3) {
            return 2;
        }
        if (param_1 < 4) {
            uVar1 = 3;
        }
    }
    return uVar1;
}
}
