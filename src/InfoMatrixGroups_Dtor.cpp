#include "game/info_matrix_groups_funcs.h"
#include "game/info_matrix_rules_funcs.h"
#include "game/mem_funcs.h"

void InfoMatrixGroups_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    InfoMatrixRules_Dtor((void *)(p0 + 548), 2);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
}
