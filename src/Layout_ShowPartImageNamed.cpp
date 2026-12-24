#include "game/layout_funcs.h"

void Layout_ShowPartImageNamed(Layout *layout, const char *name, unsigned char show)
{
    Layout_ShowPartImage(layout, Layout_FindPart(layout, name), show);
}
