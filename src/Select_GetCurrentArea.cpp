#include "game/save.h"
#include "game/select_funcs.h"

extern "C" {
int Select_GetCurrentArea(Select *select)
{
    switch (g_GameState.area) {
    case 0x19:
        return 0;
    case 0x1A:
        return 1;
    case 0x18:
        return 2;
    case 0x20:
    case 0x21:
        return 3;
    case 0x1E:
    case 0x23:
        return 4;
    }
    return -1;
}
}
