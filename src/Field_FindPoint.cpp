#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Field_FindPoint(int arg0)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = -1;
    if (temp_v0 != 0) {
        var_v0 = FieldScene_FindPoint((FieldScene *)temp_v0, (char *)arg0);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
