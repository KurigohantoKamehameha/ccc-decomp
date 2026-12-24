#include "game/layout_funcs.h"
#include "game/layout_globals.h"

extern "C" {

void Layout_OverridePartColor(Layout *layout, int part, LayoutColor target)
{
    LayoutPart *p = Layout_GetPartInfo(layout, part);
    if (p) {
        unsigned int next = target.word;
        LayoutColor old = Layout_GetPartColor(layout, part);
        *(unsigned int *)&p->startColor = old.word;
        *(unsigned int *)&p->targetColor = next;
        Layout_SetPartFlags(layout, part, g_PartOverrideColor);
    }
}
}
