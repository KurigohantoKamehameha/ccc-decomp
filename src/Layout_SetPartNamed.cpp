#include "game/layout_funcs.h"

extern "C" int Layout_SetPartNamed(Layout *layout, const char *name, int image)
{
    return Layout_SetPart(layout, Layout_FindPart(layout, name), image);
}
