#include "game/battle.h"
extern "C" void BattleUnit_StartAction(BattleUnit *, int);
extern "C" int g_BattleReturnFrames;

struct TimerView {
    char pad[0x338];
    int timer;
};

extern "C" int Battle_UpdateReturn(Battle *battle)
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
                BattleUnit_StartAction(Battle_UnitAt(units, i), 2);
        }
        cursor += 4;
        ++i;
    } while (i < 2);
    return ++g_BattleReturnFrames >= 10;
}
