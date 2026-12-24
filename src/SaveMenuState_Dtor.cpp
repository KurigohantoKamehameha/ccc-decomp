#include "game/mem_funcs.h"
#include "game/save_menu_state_funcs.h"

void SaveMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
