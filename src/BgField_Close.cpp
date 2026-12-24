#include "game/bg_field_funcs.h"
#include "game/field_ui_funcs.h"

void BgField_Close(void)
{
    int r0 = BgField_Get();
    if (!(r0 == 0)) {
        BgField_Unload((void *)r0);
    }
    FieldUi_Disable(0x1);
}
