#include "game/my_room.h"
#include "game/my_room_funcs.h"

extern "C" MyRoom *g_MyRoom;

int MyRoom_IsReady(void)
{
    if (g_MyRoom == 0) {
        return 0;
    }
    return g_MyRoom->ready;
}
