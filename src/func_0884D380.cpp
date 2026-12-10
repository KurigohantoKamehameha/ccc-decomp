#include "game/battle.h"

extern "C" void *D_08A27468;
extern "C" int D_08A285DC;
extern "C" void func_0882FBE0(void *, int, void *);
extern "C" void func_08841760(BattleUnit *unit, int mode);

extern "C" void func_0884D380(Battle *battle)
{
    func_0882FBE0(D_08A27468, 5, 0);
    D_08A285DC = 0;
    int index = 0;
    float speed = 4.0f;
    BattleUnit **units = battle->units;
    const int duration = 10;
    unsigned int cursor = (unsigned int)battle;
    do {
        BattleUnit *unit = index < 0 || index >= 4 ? 0 : *units;
        int *words = (int *)cursor;
        words[0x338 / sizeof(int)] = 0;
        if (!words[0x338 / sizeof(int)]) {
            func_08841760(unit, 2);
            *(float *)((char *)unit + 0x130) = speed;
            *(int *)((char *)unit + 0x134) = duration;
        }
        ++index;
        ++units;
        cursor += 4;
    } while (index < 2);
}
