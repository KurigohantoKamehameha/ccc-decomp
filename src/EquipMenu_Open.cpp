#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"
#include "game/mem_funcs.h"
extern "C" struct EquipMenu *g_EquipMenu;

bool EquipMenu_Open(int a, int b)
{
    if (!g_EquipMenu) {
        struct EquipMenu *r = 0;
        struct EquipMenu *p = (struct EquipMenu *)Mem_New(2832);
        if (p) {
            EquipMenu_Ctor(p, a, b);
            r = p;
        }
        g_EquipMenu = r;
    }
    return g_EquipMenu != 0;
}
