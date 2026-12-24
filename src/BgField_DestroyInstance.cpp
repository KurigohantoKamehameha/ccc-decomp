#include "game/bg_field_funcs.h"

extern "C" int g_BgField;

void BgField_DestroyInstance(void)
{
    if (!(g_BgField == 0)) {
        BgField_Dtor((void *)g_BgField, 0x3);
        g_BgField = 0;
    }
    g_BgField = 0;
    return;
}
