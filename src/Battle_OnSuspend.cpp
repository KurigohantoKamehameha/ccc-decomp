#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_mem_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/game_funcs.h"

void Battle_OnSuspend(Battle *battle)
{
    if (battle->suspended == 0) {
        for (int i = 0; i < 4; i++) {
            BattleUnit *unit = Battle_UnitAt(battle->units, i);
            if (unit)
                BattleUnit_SuspendStub(unit);
        }
        BattleMem_Unlock();
        Game_SetSuspended(true);
        battle->suspended = 1;
    }
}
