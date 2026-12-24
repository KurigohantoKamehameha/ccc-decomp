#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"

extern "C" {
int BattleUnit_IsGroup65Or74Or7E(BattleUnit *battleUnit)
{
    int r = 0;
    if (battleUnit->foe) {
        switch (battleUnit->foe->kind) {
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
        case 0x70:
        case 0x71:
        case 0x72:
        case 0x73:
        case 0x74:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x7E:
            r = 1;
            break;
        default:
            r = 0;
            break;
        }
    }
    return r;
}
}
