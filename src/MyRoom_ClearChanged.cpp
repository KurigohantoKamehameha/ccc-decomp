#include "game/my_room.h"

extern "C" void MyRoom_ClearChanged(MyRoom *myRoom)
{
    myRoom->changed = 0;
}
