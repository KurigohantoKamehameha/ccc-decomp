#include "game/area_shape_funcs.h"
#include "game/area_shape_globals.h"

#define NULL 0

#ifdef __cplusplus
extern "C" {
#endif

void *AreaShape_FindById(int arg0)
{
    void *temp_v0;
    void *var_a1;

    var_a1 = (*(void **)((char *)(&g_AreaShapeList) + 4));
    if (var_a1 != &g_AreaShapeList) {
    loop_1:
        temp_v0 = (*(void **)((char *)var_a1 + 0));
        if ((short)((*(int *)((char *)((*(void **)((char *)temp_v0 + 4))) + 0x28)) & 0xFFFF) != arg0) {
            var_a1 = (*(void **)((char *)var_a1 + 4));
            if (var_a1 == &g_AreaShapeList) {
                return NULL;
            }
            goto loop_1;
        }
        return temp_v0;
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif
