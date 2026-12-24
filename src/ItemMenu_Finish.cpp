#include "game/item_menu.h"

extern "C" void ItemMenu_Finish(ItemMenu *menu)
{
    menu->finished = 1;
}
