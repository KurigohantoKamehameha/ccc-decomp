#include "game/bg_field_funcs.h"

extern "C" {
int BgField_AnimPartsEnd(BgField *bgField)
{
    int new_var2[2];
    new_var2[1] = *((int *)(((signed char *)bgField) + 0x160));
    if ((((int)(new_var2[1] - (*((int *)(((signed char *)bgField) + 0x15C))))) / 608) == 0) {
        new_var2[0] = 0;
        return new_var2[0];
    }
    return new_var2[1];
}
}
