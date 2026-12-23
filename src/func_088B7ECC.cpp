#include "game/layout_funcs.h"

extern "C" int abs(int);

extern "C" void func_088B7ECC(Layout *l, int part, int step)
{
    LayoutPart *p = func_088B8A24(l, part);
    if (p) {
        unsigned int n = abs(step);
        n &= 0xFF;
        if (p->alphaStep < 0)
            n = -n;
        p->alphaStep = n;
    }
}
