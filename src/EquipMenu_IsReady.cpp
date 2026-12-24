#include "game/screen_state.h"
#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"
#include "game/equip_menu_globals.h"

extern "C" const ScreenStateFunc EquipMenu_UpdateMain_method;

unsigned char EquipMenu_IsReady(void)
{
    EquipMenu *t = g_EquipMenu;
    if (!t)
        return 0;
    EquipMenuParams *q = &t->params;
    int r = 0;
    if (EquipMenu_IsState((ScreenState *)((int *)&t->state), EquipMenu_UpdateMain_method) != 0 && q->started == 0)
        r = 1;
    return r;
}
