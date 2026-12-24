#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"

extern "C" EquipMenu *g_EquipMenu;
extern "C" int EquipMenu_IsState(int *, const char *);
extern "C" char EquipMenu_UpdateMain_method[1];

unsigned char EquipMenu_IsReady(void)
{
    EquipMenu *t = g_EquipMenu;
    if (!t)
        return 0;
    EquipMenuParams *q = &t->params;
    int r = 0;
    if (EquipMenu_IsState(((int *)&t->state), EquipMenu_UpdateMain_method) != 0 && q->started == 0)
        r = 1;
    return r;
}
