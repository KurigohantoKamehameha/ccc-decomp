#include "game/battle_unit.h"

struct I { char p[0x18]; int kind; };

int BattleUnit_IsGroup65Or74Or7E(struct BattleUnit *o)
{
    int r = 0;
    if (o->foe) {
        switch (o->foe->kind) {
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
