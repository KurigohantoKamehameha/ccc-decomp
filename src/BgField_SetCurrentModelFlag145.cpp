#include "game/funcs.h"
extern "C" {

typedef int s32;
void BgField_SetModelFlag145(void *, int, int);

void BgField_SetCurrentModelFlag145(s32 arg0, s32 arg1)
{
    int new_var;
    s32 temp_v0;
    new_var = arg1 & 0xFF;
    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        BgField_SetModelFlag145((void *)temp_v0, arg0, new_var);
    }
}
}
