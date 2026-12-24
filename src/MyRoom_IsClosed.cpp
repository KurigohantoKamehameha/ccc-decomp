#include "game/my_room_funcs.h"
#include "game/my_room_globals.h"

int MyRoom_IsClosed(void)
{
    return (*(unsigned int *)&g_MyRoom) < 1;
}
