#include "game/layout_funcs.h"

extern unsigned int D_08A29354;
void func_088B7C64(Layout *l, int part, LayoutColor target)
{
    LayoutPart *p = func_088B8A24(l, part);
    if (p) {
        unsigned int next = target.word;
        LayoutColor old = Layout_GetPartColor(l, part);
        *(unsigned int *)&p->startColor = old.word;
        *(unsigned int *)&p->targetColor = next;
        func_088B74E4(l, part, D_08A29354);
    }
}
