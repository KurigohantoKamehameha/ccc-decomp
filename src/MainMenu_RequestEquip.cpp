#include "game/funcs.h"
#include "game/main_menu.h"

#ifdef __cplusplus
extern "C" {
#endif
int MainMenuPacks_Request(void);
int SgPack_Request(void);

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
