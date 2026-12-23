#include "game/layout_funcs.h"

int func_088B7374(Layout *l, int part, Vec3W *offset)
{
    LayoutPart *p = Layout_GetPartInfo(l, part);
    if (p) {
        *offset = *(Vec3W *)p;
        return 1;
    }
    return 0;
}
