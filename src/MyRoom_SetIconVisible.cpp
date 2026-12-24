#include "game/my_room.h"

extern "C" void MyRoom_SetIconVisible(MyRoom *myRoom, unsigned char x)
{
    myRoom->iconVisible = x;
}
