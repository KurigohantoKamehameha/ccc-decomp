#include "game/info_matrix_state_funcs.h"
#include "game/mem_funcs.h"

void InfoMatrixState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
