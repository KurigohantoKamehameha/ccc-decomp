#include "game/script.h"
#include "game/script_funcs.h"

void Script_StopSub(Script *s, int index)
{
    s->subs[index].pc = 0;
}
