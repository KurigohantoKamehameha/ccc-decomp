#include "game/layout_funcs.h"

extern "C" void Layout_ShowPartNamed(Layout *l, const char *name, unsigned char show)
{
    Layout_ShowPart(l, Layout_FindPart(l, name), show);
}
