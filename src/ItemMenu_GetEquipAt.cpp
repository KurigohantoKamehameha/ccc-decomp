#include "game/equip_funcs.h"
#include "game/item_menu_funcs.h"

int ItemMenu_GetEquipAt(int p0, int p1, int count)
{
    int result = (int)Equip_GetOwnedAt(p1, (int *)count);
    return result;
}
