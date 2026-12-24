#include "game/equip_menu.h"

extern struct EquipMenu *g_EquipMenu;
void EquipMenu_SetParam(void *, EquipMenuParams *);

void EquipMenu_Start(void)
{
    if (g_EquipMenu) {
        EquipMenuParams p;
        struct EquipMenu *o = g_EquipMenu;
        p.scroll = o->params.scroll;
        p.row = o->params.row;
        p.startScroll = o->params.startScroll;
        p.startRow = o->params.startRow;
        p.slot = o->params.slot;
        p.f14 = o->params.f14;
        p.started = o->params.started;
        p.initialized = o->params.initialized;
        p.started = 1;
        p.scroll = 0;
        p.row = 0;
        EquipMenu_SetParam(((char *)&o->state), &p);
    }
}
