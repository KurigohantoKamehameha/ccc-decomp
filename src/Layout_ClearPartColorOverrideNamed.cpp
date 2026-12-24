#include "game/layout_funcs.h"

void Layout_ClearPartColorOverrideNamed(Layout *layout, const char *name)
{
    Layout_ClearPartColorOverride(layout, Layout_FindPart(layout, name));
}
