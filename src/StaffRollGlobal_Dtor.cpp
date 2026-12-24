#include "game/mem_funcs.h"
#include "game/staff_roll_global_funcs.h"

void StaffRollGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
