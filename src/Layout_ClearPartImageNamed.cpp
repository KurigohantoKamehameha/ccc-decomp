#include "game/layout_funcs.h"

int Layout_ClearPartImageNamed(Layout *layout, const char *name)
{
    return Layout_ClearPartImage(layout, Layout_FindPart(layout, name));
}
