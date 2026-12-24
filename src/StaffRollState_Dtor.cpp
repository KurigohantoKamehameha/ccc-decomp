#include "game/mem_funcs.h"
#include "game/staff_roll_state_funcs.h"

void StaffRollState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
