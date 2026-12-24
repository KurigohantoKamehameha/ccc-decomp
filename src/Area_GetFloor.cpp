#include "game/area_funcs.h"

extern "C" {
int Area_GetFloor(int k)
{
    switch (k) {
    case 90:
        return 1;
    case 91:
        return 2;
    case 92:
        return 3;
    case 62:
        return 3;
    case 93:
        return 4;
    case 114:
        return 4;
    case 94:
        return 5;
    case 95:
        return 6;
    case 63:
        return 6;
    case 96:
        return 7;
    case 97:
        return 8;
    case 98:
        return 9;
    case 64:
        return 9;
    case 99:
        return 10;
    case 100:
        return 11;
    case 101:
        return 12;
    case 65:
        return 12;
    case 102:
        return 13;
    case 103:
        return 14;
    case 104:
        return 15;
    case 66:
        return 15;
    case 105:
        return 16;
    case 106:
        return 17;
    case 117:
        return 17;
    case 107:
        return 18;
    case 123:
        return 18;
    case 67:
        return 18;
    case 0x44:
    case 0x6F:
    case 0x79:
        return 19;
    case 0xB4:
        return 20;
    }
    return 1;
}
}
