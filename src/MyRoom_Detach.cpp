#include "game/my_room.h"

extern "C" MyRoom *g_MyRoom;

extern "C" void MyRoom_Detach(void)
{
    if (g_MyRoom) {
        g_MyRoom->done = 1;
        g_MyRoom = 0;
    }
}
