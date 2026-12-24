#include "game/my_room.h"
#include "game/my_room_funcs.h"

extern "C" MyRoom *g_MyRoom;

void MyRoom_Detach(void)
{
    if (g_MyRoom) {
        g_MyRoom->done = 1;
        g_MyRoom = 0;
    }
}
