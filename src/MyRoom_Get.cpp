#include "game/my_room_funcs.h"

extern "C" int g_MyRoom;

int MyRoom_Get(void)
{
    return g_MyRoom;
}
