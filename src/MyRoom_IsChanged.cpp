#include "game/my_room.h"

extern "C" unsigned char MyRoom_IsChanged(MyRoom *s)
{
    return s->changed;
}
