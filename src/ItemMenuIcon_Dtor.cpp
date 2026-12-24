#include "game/item_menu_icon_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"

void ItemMenuIcon_Dtor(int p0, int p1)
{
    if (!(p0 == 0)) {
        Surface_Dtor((Surface *)((char *)p0 + 80), 0x2);
        Surface_Dtor((Surface *)p0, 0x2);
        if (!((p1 & 0x1) == 0)) {
            Mem_Free((void *)(p0));
        }
    }
    return;
}
