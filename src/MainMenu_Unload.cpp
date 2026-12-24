#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
int CharaAssets_Delete();
int MainMenu_Release(int *);
int MainMenuPacks_Delete();
int SgPack_Delete();
extern int g_MainMenu;

void MainMenu_Unload(void) {
    SgPack_Delete();
    CharaAssets_Delete();
    MainMenuPacks_Delete();
    MainMenu_Release(&g_MainMenu);
    ResTable_Remove(0x40B);
    ResTable_Remove(0x40A);
    ResTable_Remove(0x41D);
    ResTable_Remove(0x41C);
    LayoutRes_Unload(0x40B);
    LayoutRes_Unload(0x40A);
    LayoutRes_Unload(0x41D);
    LayoutRes_Unload(0x41C);
    TexBank_Free(0x137);
    TexBank_Free(0x134);
    TexBank_Free(0x12C);
}

#ifdef __cplusplus
}
#endif
