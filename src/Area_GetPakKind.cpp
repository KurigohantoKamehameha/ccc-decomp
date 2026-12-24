#include "game/area_funcs.h"

int Area_GetPakKind(int a)
{
    switch (a) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 20:
    case 21:
    case 22:
    case 23:
    case 50:
        return 1;
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 37:
        return 2;
    }
    return -1;
}
