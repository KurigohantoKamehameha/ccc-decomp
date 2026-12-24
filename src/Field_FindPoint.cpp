#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FieldScene_FindPoint(int, int);

int Field_FindPoint(int arg0)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = -1;
    if (temp_v0 != 0) {
        var_v0 = FieldScene_FindPoint(temp_v0, arg0);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
