#include "game/layout_funcs.h"

extern "C" {
int Layout_GetPartOffset3(Layout *layout, int part, Vec3W *offset)
{
    LayoutPart *p = Layout_GetPartInfo(layout, part);
    if (p) {
        *offset = *(Vec3W *)p;
        return 1;
    }
    return 0;
}
}
