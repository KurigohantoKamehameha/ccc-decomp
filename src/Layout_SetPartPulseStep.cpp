#include "game/layout_funcs.h"

extern "C" int abs(int);

extern "C" void Layout_SetPartPulseStep(Layout *l, int part, int step)
{
    LayoutPart *p = Layout_GetPartInfo(l, part);
    if (p) {
        unsigned int n = abs(step);
        n &= 0xFF;
        if (p->alphaStep < 0)
            n = -n;
        p->alphaStep = n;
    }
}
