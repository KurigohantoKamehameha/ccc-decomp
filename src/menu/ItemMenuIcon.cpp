#include "game/addr.h"
#include "game/item_menu_icon_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"

Addr ItemMenuIcon_Ctor(Addr icon)
{
    Surface_Ctor((Surface *)icon);
    Surface_Ctor((Surface *)(Addr)((char *)icon + 80));
    return icon;
}

void ItemMenuIcon_Dtor(Addr icon, int mode)
{
    if (icon) {
        Surface_Dtor((Surface *)((char *)icon + 80), 2);
        Surface_Dtor((Surface *)icon, 2);
        if (mode & 1)
            Mem_Free((void *)icon);
    }
}
