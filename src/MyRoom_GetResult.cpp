#include "game/my_room.h"

extern "C" int MyRoom_GetResult(MyRoom *s)
{
    return s->result;
}
