#include "game/battle.h"
extern "C" void func_08841760(BattleUnit *, int);
extern "C" int D_08A285DC;
struct TimerView { char pad[0x338]; int timer; };
extern "C" int func_0884D4AC(Battle *battle)
{
    int i = 0;
    BattleUnit **units = battle->units;
    unsigned int cursor = (unsigned int)battle;
    do {
        int timer = ((TimerView *)cursor)->timer;
        if (timer > 0) {
            timer--;
            ((TimerView *)cursor)->timer = timer;
            if (timer == 0)
                func_08841760(Battle_UnitAt(units, i), 2);
        }
        cursor += 4;
        ++i;
    } while (i < 2);
    return ++D_08A285DC >= 10;
}
