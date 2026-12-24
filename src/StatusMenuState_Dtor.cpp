#include "game/mem_funcs.h"
#include "game/status_menu_state_funcs.h"

void StatusMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
