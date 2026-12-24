#include "game/battle.h"

extern "C" int Effect_Delete(int);
extern "C" int EffectSystem_CloseBattle();

extern "C" int Battle_CloseEffects(Battle *battle)
{
    if (!(battle->effect == 0)) {
        Effect_Delete(battle->effect);
        battle->effect = 0;
    }
    int result = EffectSystem_CloseBattle();
    return result;
}
