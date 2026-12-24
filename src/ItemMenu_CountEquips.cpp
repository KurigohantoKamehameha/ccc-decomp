#include "game/equip_funcs.h"
#include "game/item_menu_funcs.h"

int ItemMenu_CountEquips(ItemMenu *itemMenu)
{
    return Equip_CountOwned();
}
