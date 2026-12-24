#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/battle_globals.h"
#include "game/camera_globals.h"

void Battle_StartReturn(Battle *battle)
{
    GameCamera_SetMode((GameCamera *)g_Camera, 5, 0);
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
