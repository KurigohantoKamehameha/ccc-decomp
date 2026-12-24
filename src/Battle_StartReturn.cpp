#include "game/battle.h"

extern "C" void *g_Camera;
extern "C" int g_BattleReturnFrames;
extern "C" void GameCamera_SetMode(void *, int, void *);
extern "C" void BattleUnit_StartAction(BattleUnit *unit, int mode);

extern "C" void Battle_StartReturn(Battle *battle)
{
    GameCamera_SetMode(g_Camera, 5, 0);
    g_BattleReturnFrames = 0;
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
            BattleUnit_StartAction(unit, 2);
            *(float *)((char *)unit + 0x130) = speed;
            *(int *)((char *)unit + 0x134) = duration;
        }
        ++index;
        ++units;
        cursor += 4;
    } while (index < 2);
}
