#include "game/script.h"
#include "game/script_funcs.h"

int Script_Arg(Script *s, int i)
{
    if (i >= 0x7FFFFF00)
        i = s->owner->vars[i - 0x7FFFFF00];
    return i;
}
