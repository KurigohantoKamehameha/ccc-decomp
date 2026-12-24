extern "C" {
#include "game/battle.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_mem_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/game_funcs.h"
}

void Battle_UpdateResume(Battle *battle)
{
    switch (battle->resumeRequested) {
    case 1:
        if (BattleMem_Lock())
            battle->resumeRequested++;
        break;
    case 2:
        BattleEffect_ReopenPacks();
        battle->resumeRequested++;
        break;
    case 3:
        if (!battle->resuming) {
            for (int i = 0; i < 4; i++) {
                BattleUnit *u = Battle_UnitAt(battle->units, i);
                if (u)
                    BattleUnit_RelocateModels(u);
            }
            EffectSystem_PrepareModels();
            Game_SetSuspended(0);
            battle->resuming = 1;
        }
        break;
    }
}
