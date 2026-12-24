#include "game/script.h"

extern "C" int Script_Arg(Script *s, int i)
{
    if (i >= 0x7FFFFF00)
        i = s->owner->vars[i - 0x7FFFFF00];
    return i;
}
