#include "game/funcs.h"
extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
M2C_UNK FieldScene_SetEnabled(s32, s32, s32);

void Field_SetEnabled(s32 arg0, s32 arg1)
{
    short new_var;
    s32 temp_v0;
    new_var = arg0 & 0xFF;
    temp_v0 = Field_Get();
    if (temp_v0 != 0) {
        FieldScene_SetEnabled(temp_v0, new_var, arg1);
    }
}
}
