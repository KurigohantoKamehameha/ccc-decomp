#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
int InfoMatPop_GetFlagTables(...);

unsigned int InfoMatPop_GetLastFlag(unsigned int param_1, unsigned int *param_2)
{
    int iVar1;
    unsigned int auStack_40[6];
    unsigned int auStack_28[5];
    unsigned int local_14;
    unsigned int *new_var;
    iVar1 = InfoMatPop_IdToIndex(param_1);
    new_var = &local_14;
    if ((iVar1 < 0) || ((iVar1 = InfoMatPop_GetFlagTables(iVar1, auStack_40, auStack_28), iVar1 == 0))) {
        return 0;
    }
    *param_2 = *(&local_14);
    return 1;
}
}
