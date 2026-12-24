#include "game/funcs.h"
#include "game/equip_menu.h"
extern "C" struct EquipMenu *g_EquipMenu;
extern "C" void EquipMenu_Ctor(struct EquipMenu *, int, int);

extern "C" bool EquipMenu_Open(int a, int b)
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
