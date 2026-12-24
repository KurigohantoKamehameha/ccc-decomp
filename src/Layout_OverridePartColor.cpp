#include "game/layout_funcs.h"

extern "C" {
extern unsigned int g_PartOverrideColor;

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
