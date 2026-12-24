#include "game/battle.h"

extern "C" int Effect_Delete(int);
extern "C" int EffectSystem_CloseBattle();
extern "C" int Battle_CloseEffects(Battle *battle)
{
    if (!(battle->f438 == 0)) {
        Effect_Delete(battle->f438);
        battle->f438 = 0;
    }
    int result = EffectSystem_CloseBattle();
    return result;
}
