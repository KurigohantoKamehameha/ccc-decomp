#include "game/battle_motion_funcs.h"

int BattleMotion_IsLoop(int id)
{
    int r;
    switch (id) {
    case 3:
    case 4:
    case 0x3E9:
    case 0x3EA:
    case 0x3F0:
    case 0x4BB:
    case 0x5E7:
    case 0x6A4:
        r = 1;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}
