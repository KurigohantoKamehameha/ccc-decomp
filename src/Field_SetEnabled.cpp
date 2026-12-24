#include "game/field_funcs.h"
extern "C" {
int FieldScene_SetEnabled(int, int, int);

void Field_SetEnabled(int arg0, int arg1)
{
    short new_var;
    int temp_v0;
    new_var = arg0 & 0xFF;
    temp_v0 = Field_Get();
    if (temp_v0 != 0) {
        FieldScene_SetEnabled(temp_v0, new_var, arg1);
    }
}
}
