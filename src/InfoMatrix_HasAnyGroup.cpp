#include "game/info_matrix_ex_funcs.h"
#include "game/info_matrix_funcs.h"

extern "C" {
unsigned int InfoMatrix_HasAnyGroup(unsigned int groups, unsigned int index)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    do {
        iVar1 = InfoMatrixEx_HasAvailableGroup((MenuGroups *)((unsigned int *)groups), iVar2, index);
        iVar2 = iVar2 + 1;
        if (iVar1 != 0) {
            return 1;
        }
    } while (iVar2 < 0x1b);
    return 0;
}
}
