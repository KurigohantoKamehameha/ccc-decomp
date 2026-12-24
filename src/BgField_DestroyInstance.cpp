#include "game/bg_field_funcs.h"
#include "game/bg_field_globals.h"

void BgField_DestroyInstance(void)
{
    if (!(g_BgField == 0)) {
        BgField_Dtor((void *)g_BgField, 0x3);
        g_BgField = 0;
    }
    g_BgField = 0;
    return;
}
