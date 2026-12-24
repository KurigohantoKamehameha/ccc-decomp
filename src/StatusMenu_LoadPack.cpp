#include "game/screen_state.h"
#include "game/status_menu.h"
#include "game/state_prop.h"
#include "game/status_menu_funcs.h"
#include "game/pak_funcs.h"

extern "C" char s_pack_statusmenu[1];
extern "C" const ScreenStateFunc StatusMenu_LoadAssets_method;

void StatusMenu_LoadPack(StatusMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_statusmenu, 0, -1, 0, 0);
        StatusMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            StatusMenu_SetState(&menu->state, StatusMenu_LoadAssets_method, false);
        break;
    }
}
