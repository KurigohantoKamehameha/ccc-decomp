#include "game/layout_funcs.h"

extern "C" int Layout_SetPartNamed(Layout *l, const char *name, int image)
{
    return Layout_SetPart(l, Layout_FindPart(l, name), image);
}
