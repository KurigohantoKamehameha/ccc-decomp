#include "game/layout_funcs.h"

extern "C" void Layout_SetPartFlagsNamed(Layout *l, const char *name, unsigned int flags)
{
    Layout_SetPartFlags(l, Layout_FindPart(l, name), flags);
}
