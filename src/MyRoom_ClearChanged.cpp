#include "game/my_room.h"
#include "game/my_room_funcs.h"

void MyRoom_ClearChanged(MyRoom *myRoom)
{
    myRoom->changed = 0;
}
