#include "game/screen_state.h"
#include "game/equip_menu.h"
#include "game/equip_menu_funcs.h"
#include "game/task_funcs.h"
extern "C" const ScreenStateFunc EquipMenu_Finish_method;

void EquipMenu_ReleasePack(EquipMenu *menu)
{
    Task_SetState(&menu->state, EquipMenu_Finish_method, 0);
}
