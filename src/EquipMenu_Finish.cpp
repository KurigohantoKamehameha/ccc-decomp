#include "game/equip_menu.h"

extern "C" void EquipMenu_Finish(EquipMenu *menu)
{
    menu->finished = 1;
}
