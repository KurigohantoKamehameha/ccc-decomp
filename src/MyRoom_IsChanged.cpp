#include "game/my_room.h"

extern "C" unsigned char MyRoom_IsChanged(MyRoom *myRoom)
{
    return myRoom->changed;
}
