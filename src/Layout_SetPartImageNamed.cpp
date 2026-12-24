#include "game/layout_funcs.h"

extern "C" int Layout_SetPartImageNamed(Layout *layout, const char *name, int image)
{
    return Layout_SetPartImage(layout, Layout_FindPart(layout, name), image);
}
