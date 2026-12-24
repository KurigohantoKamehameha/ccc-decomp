#include "game/layout_funcs.h"

extern "C" void Layout_ShowPartNamed(Layout *layout, const char *name, unsigned char show)
{
    Layout_ShowPart(layout, Layout_FindPart(layout, name), show);
}
