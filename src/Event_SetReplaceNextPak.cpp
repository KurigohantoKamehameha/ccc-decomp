#include "game/event.h"

extern "C" void Event_SetReplaceNextPak(Event *s)
{
    s->replaceNextPak = 1;
}
