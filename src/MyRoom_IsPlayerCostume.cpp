#include "game/save.h"
#include "game/my_room_funcs.h"

int MyRoom_IsPlayerCostume(MyRoom *myRoom, int x)
{
    unsigned int v = -1;
    switch (g_Save.playerOutfit) {
    case 0:
        v = 8;
        break;
    case 1:
        v = 9;
        break;
    case 2:
        v = 0xA;
        break;
    case 3:
        v = 0xB;
        break;
    }
    if (x != v)
        return 0;
    return 1;
}
