#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"

void Battle_CloseEffects(Battle *battle)
{
    if (!(battle->effect == 0)) {
        Effect_Delete((Effect *)battle->effect);
        battle->effect = 0;
    }
    EffectSystem_CloseBattle();
}
