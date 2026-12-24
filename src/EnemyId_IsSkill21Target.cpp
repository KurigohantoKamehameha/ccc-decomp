#include "game/enemy_id_funcs.h"

int EnemyId_IsSkill21Target(int a)
{
    int r = 0;
    switch (a) {
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x18:
    case 0x1A:
    case 0x1E:
    case 0x1F:
    case 0x21:
    case 0x29:
    case 0x2B:
    case 0x2E:
        r = 1;
        break;
    }
    return r;
}
