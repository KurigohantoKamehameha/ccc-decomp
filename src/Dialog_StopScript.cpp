#include "game/popup_dialog_funcs.h"
#include "game/dialog_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FieldDialog_Get();

int Dialog_StopScript(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = FieldDialog_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = PopupDialog_IsOpen((PopupDialog *)(temp_v0 + 0x50));
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
