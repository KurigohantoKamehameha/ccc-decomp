#include "game/my_room.h"
#include "game/my_room_funcs.h"
#include "game/my_room_globals.h"

void MyRoom_Detach(void)
{
    if (g_MyRoom) {
        g_MyRoom->done = 1;
        g_MyRoom = 0;
    }
}
