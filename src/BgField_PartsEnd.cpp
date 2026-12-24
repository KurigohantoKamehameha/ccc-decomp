#include "game/bg_field_funcs.h"

extern "C" {
int BgField_PartsEnd(BgField *bgField)
{
    int temp_v0;
    if (bgField) {
        temp_v0 = *((int *)(((signed char *)bgField) + 0x154));
    } else {
        temp_v0 = *((int *)(((signed char *)bgField) + 0x154));
    }
    if ((((int)(temp_v0 - (*((int *)(((signed char *)bgField) + 0x150))))) / 48) == 0) {
        return 0;
    }
    return temp_v0;
}
}
