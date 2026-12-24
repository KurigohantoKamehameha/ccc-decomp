#include "game/my_room.h"

extern "C" void MyRoom_SetIconVisible(MyRoom *s, unsigned char x)
{
    s->iconVisible = x;
}
