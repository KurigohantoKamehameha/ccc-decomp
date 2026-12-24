#include "game/my_room.h"

extern "C" MyRoom *g_MyRoom;

extern "C" int MyRoom_IsReady(void)
{
    if (g_MyRoom == 0) {
        return 0;
    }
    return g_MyRoom->ready;
}
