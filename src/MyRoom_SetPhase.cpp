#include "game/my_room.h"

extern "C" void MyRoom_SetPhase(MyRoom *myRoom, int x)
{
    myRoom->phase = x;
}
