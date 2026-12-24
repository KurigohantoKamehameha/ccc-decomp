#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FieldScene_GetPoint(int, int, int);

int Field_GetPoint(int arg0, int arg1)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = FieldScene_GetPoint(temp_v0, arg0, arg1);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
