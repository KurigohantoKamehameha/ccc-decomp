#include "game/area_funcs.h"

int Area_UsesDungeonPaks(int a)
{
    switch (a) {
    case 136:
    case 150:
    case 151:
    case 152:
    case 153:
    case 154:
    case 155:
    case 156:
    case 157:
    case 158:
    case 159:
    case 160:
    case 161:
    case 162:
        return 1;
    }
    return 0;
}
