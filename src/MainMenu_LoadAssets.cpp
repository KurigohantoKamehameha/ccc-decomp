#include "game/chara_assets_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/main_menu_globals.h"

extern "C" {
extern char s_interface_mainmenu_0000_dat[1], s_interface_mainmenu_0001_dat[1], s_interface_mainmenu_i_cur_dat[1],
    s_interface_mainmenu_i_back_dat[1], s_interface_mainmenu_0000_mob[1], s_interface_mainmenu_0001_mob[1],
    s_interface_mainmenu_i_cur_mob[1], s_interface_mainmenu_i_back_mob[1], s_interface_mainmenu_0000_txb[1],
    s_interface_mainmenu_0001_txb[1], s_interface_mainmenu_0002_txb[1];
extern void *g_MainMenuMotionCount, *g_MainMenuSubMotionCount;

int MainMenu_LoadAssets(void)
{
    MainMenu_Unload();
    if (LayoutRes_Load(s_interface_mainmenu_0000_dat, 0x41C, (void *)1) &&
        LayoutRes_Load(s_interface_mainmenu_0001_dat, 0x41D, (void *)1) &&
        LayoutRes_Load(s_interface_mainmenu_i_cur_dat, 0x40A, g_MainMenuMotionCount) &&
        LayoutRes_Load(s_interface_mainmenu_i_back_dat, 0x40B, g_MainMenuSubMotionCount) &&
        ResTable_Add(s_interface_mainmenu_0000_mob, 0x41C) && ResTable_Add(s_interface_mainmenu_0001_mob, 0x41D) &&
        ResTable_Add(s_interface_mainmenu_i_cur_mob, 0x40A) && ResTable_Add(s_interface_mainmenu_i_back_mob, 0x40B) &&
        TexBank_Load(s_interface_mainmenu_0000_txb, 0x12C, 0) &&
        TexBank_Load(s_interface_mainmenu_0001_txb, 0x134, 0) &&
        TexBank_Load(s_interface_mainmenu_0002_txb, 0x137, 0)) {
        MainMenu_SetupLayouts((MainMenu *)((char *)&g_MainMenu));
        if (MainMenuPacks_Create() && CharaAssets_Create() && SgPack_Create())
            return 1;
    }
    return 0;
}
}
