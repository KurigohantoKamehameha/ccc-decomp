#include "game/info_mat_pop_funcs.h"

extern "C" {
int InfoMatPop_IdToIndex(int a)
{
    switch (a) {
    case 0x24:
        return 0;
    case 0x22:
        return 1;
    case 0x29:
        return 2;
    case 0x25:
        return 3;
    case 0x23:
        return 4;
    case 0x27:
        return 5;
    case 0xE:
        return 6;
    case 0x14:
        return 7;
    }
    return -1;
}
}
