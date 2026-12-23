#include "game/layout_funcs.h"

extern "C" void Layout_ClearPartColorOverrideNamed(Layout *l, const char *name)
{
    Layout_ClearPartColorOverride(l, Layout_FindPart(l, name));
}
