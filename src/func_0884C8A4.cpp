#include "game/battle.h"
extern "C" void func_088427B4(BattleUnit *);
extern "C" void func_0883FC38(void);
extern "C" void func_0896C314(bool);
extern "C" void func_0884C8A4(Battle *battle)
{
    if (battle->f42C == 0) {
        for (int i = 0; i < 4; i++) {
            BattleUnit *unit = Battle_UnitAt(battle->units, i);
            if (unit)
                func_088427B4(unit);
        }
        func_0883FC38();
        func_0896C314(true);
        battle->f42C = 1;
    }
}
