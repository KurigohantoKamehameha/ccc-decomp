#include "game/mem_funcs.h"
#include "game/option_menu_global_funcs.h"

void OptionMenuGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
