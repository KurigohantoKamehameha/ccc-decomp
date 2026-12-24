#include "game/my_room_funcs.h"

extern "C" unsigned int g_MyRoom;

int MyRoom_IsClosed(void)
{
    return g_MyRoom < 1;
}
