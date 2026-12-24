#include "game/info_matrix_rules_funcs.h"
#include "game/mem_funcs.h"

void InfoMatrixRules_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
