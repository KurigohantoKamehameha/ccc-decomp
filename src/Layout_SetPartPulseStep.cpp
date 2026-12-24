#include "game/layout_funcs.h"
#include "game/libc_funcs.h"

extern "C" void Layout_SetPartPulseStep(Layout *layout, int part, int step)
{
    LayoutPart *p = Layout_GetPartInfo(layout, part);
    if (p) {
        unsigned int n = abs(step);
        n &= 0xFF;
        if (p->alphaStep < 0)
            n = -n;
        p->alphaStep = n;
    }
}
