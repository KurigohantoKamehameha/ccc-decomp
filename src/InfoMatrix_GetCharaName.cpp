#include "game/info_matrix.h"
#include "game/chunk_funcs.h"
#include "game/flag_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_funcs.h"

extern "C" {
unsigned int InfoMatrix_GetCharaName(InfoMatrix *matrix, int param_2)
{
    int iVar1;
    int iVar2;
    unsigned int uVar3;
    int local_50[12];
    local_50[0] = -1;
    local_50[1] = 0xffffffff;
    local_50[2] = 0xffffffff;
    local_50[3] = 0xffffffff;
    local_50[4] = 0xffffffff;
    local_50[5] = 0xffffffff;
    local_50[6] = 0xffffffff;
    local_50[7] = 0xffffffff;
    local_50[8] = 0xffffffff;
    local_50[9] = 0xffffffff;
    local_50[10] = 0xffffffff;
    local_50[0xb] = 0xffffffff;
    uVar3 = 0;
    iVar1 = InfoMatPop_GetFlagTables(param_2, (unsigned int *)local_50, (unsigned int *)(local_50 + 6));
    if (iVar1 != 0) {
        iVar2 = local_50[0] + (-1);
        iVar1 = Flag_Get(local_50[0]);
        if (!(iVar1 == 0)) {
            uVar3 = (unsigned int)Chunk_Find((int *)&matrix->text, (param_2 * 2) + 1);
        } else {
            iVar1 = Flag_Get(iVar2);
            if (iVar1 != 0) {
                uVar3 = (unsigned int)Chunk_Find((int *)&matrix->text, param_2 * 2);
            }
        }
    }
    return uVar3;
}
}
