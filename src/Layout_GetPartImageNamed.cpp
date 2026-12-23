#include "game/layout_funcs.h"

extern "C" int Layout_GetPartImageNamed(Layout *l, const char *name, int *image)
{
    return Layout_GetPartImage(l, Layout_FindPart(l, name), image);
}
