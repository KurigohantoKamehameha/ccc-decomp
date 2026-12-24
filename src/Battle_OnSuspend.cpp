#include "game/battle.h"
extern "C" void func_088427B4(BattleUnit *);
extern "C" void BattleMem_Unlock(void);
extern "C" void func_0896C314(bool);
extern "C" void Battle_OnSuspend(Battle *battle)
{
    if (battle->suspended == 0) {
        for (int i = 0; i < 4; i++) {
            BattleUnit *unit = Battle_UnitAt(battle->units, i);
            if (unit)
                func_088427B4(unit);
        }
        BattleMem_Unlock();
        func_0896C314(true);
        battle->suspended = 1;
    }
}
