#include "game/bg_field_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int BgField_GetCurrentModel(int arg0)
{
    int temp_v0;
    int var_v0;

    temp_v0 = BgField_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = BgField_GetModel((void *)temp_v0, arg0);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
