#include "game/layout_funcs.h"

extern "C" void func_088B7470(Layout *l, const Vec2 *offset)
{
    int i;
    if (!l->parts)
        return;
    for (i = 0; i < l->partCount; i++)
        func_088B71E4(l, i, offset);
}
