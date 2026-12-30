#include "game/item_menu_icon_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"

int ItemMenuIcon_Ctor(int icon)
{
    Surface_Ctor((Surface *)icon);
    Surface_Ctor((Surface *)(int)((char *)icon + 80));
    return icon;
}

void ItemMenuIcon_Dtor(int icon, int mode)
{
    if (!(icon == 0)) {
        Surface_Dtor((Surface *)((char *)icon + 80), 0x2);
        Surface_Dtor((Surface *)icon, 0x2);
        if (!((mode & 0x1) == 0)) {
            Mem_Free((void *)(icon));
        }
    }
}
