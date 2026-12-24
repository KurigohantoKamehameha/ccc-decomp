#include "game/chara_assets_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/main_menu_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void MainMenu_Unload(void)
{
    SgPack_Delete();
    CharaAssets_Delete();
    MainMenuPacks_Delete();
    MainMenu_Release((int *)&g_MainMenu);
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
