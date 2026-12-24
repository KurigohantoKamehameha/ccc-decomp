#include "game/field_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FieldScene_RunScript(int, int);

int Field_RunScript(int arg0)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = FieldScene_RunScript(temp_v0, arg0);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
