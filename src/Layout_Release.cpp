#include "game/layout_funcs.h"

extern "C" void __vec_delete(void *, int, int, void *, int, int);

int Layout_Release(Layout *layout)
{
    if (!layout->shared)
        Layout_ReturnScript(layout, layout->resourceId);
    layout->imageBank = -1;
    layout->packId = -1;
    layout->resourceId = -1;
    if (layout->binds) {
        __vec_delete(layout->binds, -1, sizeof(LayoutBind), 0, 1, 0);
        layout->binds = 0;
    }
    if (layout->parts) {
        __vec_delete(layout->parts, -1, sizeof(LayoutPart), 0, 1, 0);
        layout->parts = 0;
    }
    return Layout_DeleteMob(layout);
}
