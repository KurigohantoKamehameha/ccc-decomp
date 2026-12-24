#include "game/battle_funcs.h"

extern "C" int EffectSystem_OpenBattle(int);

void Battle_OpenEffects(int a)
{
    EffectSystem_OpenBattle(a);
}
