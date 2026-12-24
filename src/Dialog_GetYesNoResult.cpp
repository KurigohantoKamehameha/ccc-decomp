#include "game/dialog_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FieldDialog_Get();
int FieldDialog_IsYes(int);

int Dialog_GetYesNoResult(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = FieldDialog_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = FieldDialog_IsYes(temp_v0);
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
