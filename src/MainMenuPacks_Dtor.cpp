#include "game/main_menu_packs_funcs.h"
#include "game/mem_funcs.h"

void MainMenuPacks_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
