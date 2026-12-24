#include "game/mem_funcs.h"
#include "game/option_menu_state_funcs.h"

void OptionMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
