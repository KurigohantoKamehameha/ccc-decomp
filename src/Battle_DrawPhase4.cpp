#include "game/battle_funcs.h"

extern "C" int Battle_HasFoeCharaFlag(int, int);

int Battle_DrawPhase4(int a, int b)
{
    return Battle_HasFoeCharaFlag(a, b);
}
