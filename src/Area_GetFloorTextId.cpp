#include "game/area_funcs.h"

extern "C" {
int Area_GetFloorTextId(int k)
{
    switch (k) {
    case 90:
        return 0x66E;
    case 91:
        return 0x671;
    case 92:
    case 62:
        return 0x674;
    case 93:
        return 0x677;
    case 94:
        return 0x67A;
    case 95:
    case 63:
        return 0x67D;
    case 96:
        return 0x680;
    case 97:
        return 0x683;
    case 98:
    case 64:
        return 0x686;
    case 99:
        return 0x689;
    case 100:
        return 0x68C;
    case 101:
    case 65:
        return 0x68F;
    case 102:
        return 0x692;
    case 103:
        return 0x695;
    case 104:
    case 73:
    case 66:
        return 0x698;
    case 105:
        return 0x69B;
    case 117:
    case 106:
        return 0x69E;
    case 123:
    case 107:
    case 69:
    case 68:
    case 67:
        return 0x6A1;
    }
    return -1;
}
}
