#include "game/layout_funcs.h"

extern "C" void Layout_ShowPartImageNamed(Layout *l, const char *name, unsigned char show)
{
    Layout_ShowPartImage(l, Layout_FindPart(l, name), show);
}
