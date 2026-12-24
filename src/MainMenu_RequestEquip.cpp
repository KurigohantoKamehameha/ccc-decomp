#include "game/main_menu.h"
#include "game/equip_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/sg_pack_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void MainMenu_RequestEquip(MainMenu *menu)
{
    if (menu->equipRequested == 0) {
        MainMenuPacks_Request();
        SgPack_Request();
        Equip_RequestPack();
        menu->equipRequested = 1U;
    }
}

#ifdef __cplusplus
}
#endif
