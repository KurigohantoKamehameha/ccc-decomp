#include "game/layout_funcs.h"

extern "C" int LayoutScript_FindPart(Script *script, const char *name)
{
    return Mob_FindPart(script, name);
}
