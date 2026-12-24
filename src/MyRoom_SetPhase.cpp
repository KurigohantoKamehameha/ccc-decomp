#include "game/my_room.h"

extern "C" void MyRoom_SetPhase(MyRoom *s, int x)
{
    s->phase = x;
}
