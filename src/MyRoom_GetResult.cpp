#include "game/my_room.h"

extern "C" int MyRoom_GetResult(MyRoom *myRoom)
{
    return myRoom->result;
}
