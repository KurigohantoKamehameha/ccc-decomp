extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/item_funcs.h"
#include "game/master_funcs.h"

int BattleHud_CountSupport(int k)
{
    int r = 0;
    switch (k) {
    case 2:
        r = Item_CountOwnedInCategory(0);
        break;
    case 1: {
        Battle *b = Battle_Get();
        if (b && Battle_UnitAt(b->units, 2))
            r = Master_CountEquipSkills(Battle_UnitAt(b->units, 2)->actor, 0);
        break;
    }
    case 0:
        r = Battle_CountUnitSkills(0);
        break;
    }
    return r;
}
}
