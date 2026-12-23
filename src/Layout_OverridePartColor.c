#include "game/layout_funcs.h"

extern unsigned int D_08A29358;
void Layout_OverridePartColor(Layout *l, int part, LayoutColor target)
{
    LayoutPart *p = Layout_GetPartInfo(l, part);
    if (p) {
        unsigned int next = target.word;
        LayoutColor old = Layout_GetPartColor(l, part);
        *(unsigned int *)&p->startColor = old.word;
        *(unsigned int *)&p->targetColor = next;
        Layout_SetPartFlags(l, part, D_08A29358);
    }
}
