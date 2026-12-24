#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/my_room_funcs.h"

int MyRoom_IsPlayerItem(MyRoom *myRoom, int x)
{
    Actor *a = Actor_FindById(g_Save.playerId);
    if (!a)
        return 0;
    unsigned int v = -1;
    if (g_Save.playerId == 0) {
        switch (Actor_GetMaleCostumePart1(a)) {
        case 0:
            v = 0x1A;
            break;
        case 1:
            v = 0x1B;
            break;
        case 2:
            v = 0x1C;
            break;
        case 3:
            v = 0x1D;
            break;
        case 4:
            v = 0x1E;
            break;
        }
    } else if (g_Save.playerId == 1) {
        switch (Actor_GetFemaleCostumePart1(a)) {
        case 0:
            v = 0x20;
            break;
        case 1:
            v = 0x21;
            break;
        case 2:
            v = 0x22;
            break;
        case 3:
            v = 0x23;
            break;
        case 4:
            v = 0x24;
            break;
        }
    }
    if (x != v)
        return 0;
    return 1;
}
