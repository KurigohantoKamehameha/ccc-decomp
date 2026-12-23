#include "game/layout_funcs.h"

int Layout_GetPartOffset3(Layout *l, int part, Vec3W *offset)
{
    LayoutPart *p = Layout_GetPartInfo(l, part);
    if (p) {
        *offset = *(Vec3W *)p;
        return 1;
    }
    return 0;
}
