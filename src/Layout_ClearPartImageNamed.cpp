#include "game/layout_funcs.h"

extern "C" int Layout_ClearPartImageNamed(Layout *l, const char *name)
{
    return Layout_ClearPartImage(l, Layout_FindPart(l, name));
}
