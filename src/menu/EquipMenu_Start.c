#include "game/equip_menu.h"
#include "game/equip_menu_globals.h"

void EquipMenu_SetParam(void *, EquipMenuParams *);

void EquipMenu_Start(void)
{
    if (g_EquipMenu) {
        EquipMenuParams p;
        struct EquipMenu *equipMenu = g_EquipMenu;
        p.scroll = equipMenu->params.scroll;
        p.row = equipMenu->params.row;
        p.startScroll = equipMenu->params.startScroll;
        p.startRow = equipMenu->params.startRow;
        p.slot = equipMenu->params.slot;
        p.f14 = equipMenu->params.f14;
        p.started = equipMenu->params.started;
        p.initialized = equipMenu->params.initialized;
        p.started = 1;
        p.scroll = 0;
        p.row = 0;
        EquipMenu_SetParam(((char *)&equipMenu->state), &p);
    }
}
