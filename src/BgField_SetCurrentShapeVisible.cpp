#include "game/funcs.h"
extern "C" {

typedef int s32;
void BgField_SetShapeVisible(void *, int, int, int);

void BgField_SetCurrentShapeVisible(s32 arg0, s32 arg1, s32 arg2)
{
    int new_var;
    s32 temp_v0;
    new_var = arg2 & 0xFF;
    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        BgField_SetShapeVisible((void *)temp_v0, arg0, arg1, new_var);
    }
}
}
