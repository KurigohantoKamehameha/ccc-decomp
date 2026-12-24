#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_funcs.h"

int InfoMatrix_GetRulesById(int arg0)
{
    int r0 = InfoMatPop_IdToIndex(arg0);
    int r1 = InfoMatrix_GetRules(r0);
    return r1;
}
