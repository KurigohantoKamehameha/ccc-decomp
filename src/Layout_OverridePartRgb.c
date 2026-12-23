#include "game/layout_funcs.h"

extern unsigned int D_08A29354;
void Layout_OverridePartRgb(Layout *l, int part, LayoutColor target)
{
    LayoutPart *p = Layout_GetPartInfo(l, part);
    if (p) {
        unsigned int next = target.word;
        LayoutColor old = Layout_GetPartColor(l, part);
        *(unsigned int *)&p->startColor = old.word;
        *(unsigned int *)&p->targetColor = next;
        Layout_SetPartFlags(l, part, D_08A29354);
    }
}
