#include "game/my_room.h"

extern "C" void MyRoom_ClearChanged(MyRoom *s)
{
    s->changed = 0;
}
