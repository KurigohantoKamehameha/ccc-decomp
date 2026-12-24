#include "game/battle_effect_loader_funcs.h"

struct S1 {
    char pad0[0x390];
    int fields[1];
};

int BattleEffectLoader_GetField(void *p0Arg, int p1, int arg2)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p1 < 0) {
        return 0;
    }
    if ((p1 < 3) == 0) {
        return 0;
    }
    return p0->fields[p1];
}
