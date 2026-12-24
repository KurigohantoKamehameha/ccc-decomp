#include "game/area_funcs.h"

int Area_UsesSecondAnkle(int a)
{
    switch (a) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        return 1;
    }
    return 0;
}
