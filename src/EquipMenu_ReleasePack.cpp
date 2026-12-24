#include "game/funcs.h"
#include "game/equip_menu.h"
extern "C" char EquipMenu_Finish_method[];

extern "C" int EquipMenu_ReleasePack(EquipMenu *menu)
{
    int result = Task_SetState(((int)&menu->state), (&EquipMenu_Finish_method), 0);
    return result;
}
