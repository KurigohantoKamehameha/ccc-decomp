#include "game/area_shape_funcs.h"
#include "game/area_shape_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void AreaShape_DeleteAll(void)
{
    void *temp_s1;
    void *var_a0;

    var_a0 = (*(void **)((char *)(&g_AreaShapeList) + 4));
    if (var_a0 != &g_AreaShapeList) {
        do {
            temp_s1 = (*(void **)((char *)var_a0 + 4));
            AreaShape_Delete((AreaShape *)(*(int *)((char *)var_a0 + 0)));
            var_a0 = temp_s1;
        } while (var_a0 != &g_AreaShapeList);
    }
}

#ifdef __cplusplus
}
#endif
