#include "game/equip_funcs.h"
#include "game/item_menu_funcs.h"

int ItemMenu_CountEquips(ItemMenu *itemMenu, int b, int c, int d)
{
    return Equip_CountOwned();
}
