#include "game/event.h"

extern "C" int Event_IsNotLoading(Event *p0)
{
    return ((p0->state ^ 0x2) != 0);
}
