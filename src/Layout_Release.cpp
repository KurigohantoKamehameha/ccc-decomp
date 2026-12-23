#include "game/layout_funcs.h"

extern "C" void __vec_delete(void *, int, int, void *, int, int);
int Layout_Release(Layout *l)
{
    if (!l->shared)
        Layout_ReturnScript(l, l->resourceId);
    l->imageBank = -1;
    l->packId = -1;
    l->resourceId = -1;
    if (l->binds) {
        __vec_delete(l->binds, -1, sizeof(LayoutBind), 0, 1, 0);
        l->binds = 0;
    }
    if (l->parts) {
        __vec_delete(l->parts, -1, sizeof(LayoutPart), 0, 1, 0);
        l->parts = 0;
    }
    return Layout_DeleteMob(l);
}
