#include "game/layout_funcs.h"

extern "C" int Layout_SetPartImageNamed(Layout *l, const char *name, int image)
{
    return Layout_SetPartImage(l, Layout_FindPart(l, name), image);
}
