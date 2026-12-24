#include "game/save.h"
#include "game/my_room_funcs.h"

int MyRoom_IsServantCostume(MyRoom *myRoom, int x)
{
    unsigned int v = -1;
    switch (g_Save.servantCostume) {
    case 0:
        v = 0xE;
        break;
    case 1:
        v = 0xF;
        break;
    case 2:
        v = 0x10;
        break;
    case 3:
        v = 0x11;
        break;
    case 4:
        v = 0x12;
        break;
    }
    if (x != v)
        return 0;
    return 1;
}
