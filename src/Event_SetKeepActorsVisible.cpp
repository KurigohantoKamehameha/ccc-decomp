#include "game/event.h"

extern "C" void Event_SetKeepActorsVisible(Event *s, unsigned char x)
{
    s->keepActorsVisible = x;
}
