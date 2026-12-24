#include "game/screen_state.h"
#include "game/equip_menu.h"
#include "game/state_prop.h"
#include "game/task_funcs.h"
#include "game/equip_menu_funcs.h"
#include "game/pak_funcs.h"

extern "C" char s_pack_equip[1];
extern "C" const ScreenStateFunc Equip_LoadAssets_method;

void EquipMenu_LoadPack(EquipMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_equip, 0, -1, 0, 0);
        Task_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Task_SetState(&menu->state, Equip_LoadAssets_method, false);
        break;
    }
}
