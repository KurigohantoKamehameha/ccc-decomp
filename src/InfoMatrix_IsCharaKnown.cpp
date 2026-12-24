#include "game/funcs.h"
struct InfoMatrix;

extern "C" {
unsigned int InfoMatPop_GetFlagTables(unsigned int param_1, unsigned int *param_2, unsigned int *param_3);

unsigned int InfoMatrix_IsCharaKnown(InfoMatrix *infoMatrix, unsigned int param_2)
{
    int iVar1;
    int iVar2;
    int local_40[12];

    local_40[0] = -1;
    local_40[1] = 0xffffffff;
    local_40[2] = 0xffffffff;
    local_40[3] = 0xffffffff;
    local_40[4] = 0xffffffff;
    local_40[5] = 0xffffffff;
    local_40[6] = 0xffffffff;
    local_40[7] = 0xffffffff;
    local_40[8] = 0xffffffff;
    local_40[9] = 0xffffffff;
    local_40[10] = 0xffffffff;
    local_40[0xb] = 0xffffffff;
    iVar1 = InfoMatPop_GetFlagTables(param_2, (unsigned int *)local_40, (unsigned int *)(local_40 + 6));
    if (iVar1 != 0) {
        iVar2 = local_40[0] + -1;
        iVar1 = Flag_Get(local_40[0]);
        if (iVar1 != 0) {
            return 1;
        }
        iVar1 = Flag_Get(iVar2);
        if (iVar1 != 0) {
            return 1;
        }
    }
    return 0;
}
}
