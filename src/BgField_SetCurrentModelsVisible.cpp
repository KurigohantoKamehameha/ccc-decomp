#include "game/funcs.h"
extern "C" {

typedef int s32;
void BgField_SetModelsVisible(void *, int);

void BgField_SetCurrentModelsVisible(s32 arg0)
{
    int new_var;
    s32 temp_v0;
    new_var = arg0 & 0xFF;
    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        BgField_SetModelsVisible((void *)temp_v0, new_var);
    }
}
}
