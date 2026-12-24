#include "game/my_room.h"
#include "game/my_room_funcs.h"

unsigned char MyRoom_IsChanged(MyRoom *myRoom)
{
    return myRoom->changed;
}
