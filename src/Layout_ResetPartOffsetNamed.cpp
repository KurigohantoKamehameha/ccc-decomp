#include "game/layout_funcs.h"

extern "C" void Layout_ResetPartOffsetNamed(Layout *l, const char *name)
{
    Layout_ResetPartOffset(l, Layout_FindPart(l, name));
}
