#include "game/field_model_funcs.h"
#include "game/model_funcs.h"

extern "C" {
int FieldModel_AcquireInstance(int *param_1)
{
    int iVar1;
    int iVar2;
    int iVar3;

    iVar1 = 0;
    if (iVar1 < param_1[0x125]) {
        iVar2 = *param_1;
        iVar3 = 0;
        do {
            iVar1 = iVar1 + 1;
            if (*(char *)(iVar2 + 0x230) == '\0') {
                *(unsigned char *)(iVar2 + 0x230) = 1;
                Model_ResetPlayback((void *)(*param_1 + iVar3));
                return *param_1 + iVar3;
            }
            iVar3 = iVar3 + 0x240;
            iVar2 = iVar2 + 0x240;
        } while (iVar1 < param_1[0x125]);
    }
    return 0;
}
}
