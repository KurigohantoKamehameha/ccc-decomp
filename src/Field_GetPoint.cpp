#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Field_GetPoint(int arg0, int arg1)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = (int)FieldScene_GetPoint(temp_v0, arg0, (unsigned int *)arg1);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
