#include "game/battle_unit.h"

extern "C" {
int BattleUnit_IsHealthy(struct BattleUnit *);

int BattleUnit_PlayStateMotion(struct BattleUnit *unit, unsigned int k)
{
    int r;
    unit->actionFlags = 0;
    switch (k) {
    case 0:
        r = BattleUnit_IsHealthy(unit) ? 0x3E9 : 0x3EA;
        break;
    case 1:
        r = 0x3EB;
        break;
    case 2:
        r = 0x3EC;
        break;
    case 3:
        r = BattleUnit_IsHealthy(unit) ? 0x3F3 : 0x3F2;
        break;
    case 4:
        r = 0x3ED;
        break;
    case 6:
        r = 0x3EF;
        break;
    case 7:
        r = 0x3F1;
        break;
    case 8:
        r = 0x4BB;
        break;
    case 9:
        r = 0x4BD;
        break;
    case 10:
        r = 0x4BE;
        break;
    case 11:
        r = 0x4BF;
        break;
    case 12:
        r = 0x4B0;
        break;
    case 13:
        r = 0x4B1;
        break;
    case 14:
        r = 0x4B2;
        break;
    case 15:
        r = 0x4C4;
        break;
    case 16:
        r = 0x4C5;
        break;
    case 17:
        r = 0x4C6;
        break;
    case 18:
        r = 0x4CE;
        break;
    case 19:
        r = 0x4CF;
        break;
    case 20:
        r = 0x514;
        break;
    case 21:
        r = 0x51E;
        break;
    case 22:
        r = 0x528;
        break;
    case 23:
        r = 0x532;
        break;
    case 24:
        r = 0x578;
        break;
    case 25:
        r = 0x582;
        break;
    case 26:
        r = 0x58C;
        break;
    case 27:
        r = 0x596;
        break;
    case 28:
        r = 0x5A0;
        break;
    case 29:
        r = 0x5AA;
        break;
    case 30:
        r = 0x514;
        break;
    case 31:
        r = 0x640;
        break;
    case 32:
        r = 0x640;
        break;
    case 33:
        r = 0x5DC;
        break;
    case 34:
        r = 0x5E6;
        break;
    case 35:
        r = 0x5E8;
        break;
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        r = BattleUnit_IsHealthy(unit) ? 0x3E9 : 0x3EA;
        break;
    default:
        r = 0x3E8;
        break;
    }
    return r;
}
}
