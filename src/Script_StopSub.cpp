#include "game/script.h"

extern "C" void Script_StopSub(Script *s, int index)
{
    s->subs[index].pc = 0;
}
