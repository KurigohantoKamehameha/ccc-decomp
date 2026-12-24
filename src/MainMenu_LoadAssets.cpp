extern "C" {
extern char s_interface_mainmenu_0000_dat[1], s_interface_mainmenu_0001_dat[1], s_interface_mainmenu_i_cur_dat[1],
    s_interface_mainmenu_i_back_dat[1], s_interface_mainmenu_0000_mob[1], s_interface_mainmenu_0001_mob[1],
    s_interface_mainmenu_i_cur_mob[1], s_interface_mainmenu_i_back_mob[1], s_interface_mainmenu_0000_txb[1],
    s_interface_mainmenu_0001_txb[1], s_interface_mainmenu_0002_txb[1], g_MainMenu[1];
extern void *g_MainMenuMotionCount, *g_MainMenuSubMotionCount;
void MainMenu_Unload(void);
void *LayoutRes_Load(char *, int, void *);
void *ResTable_Add(char *, int);
int TexBank_Load(char *, int, int);
void MainMenu_SetupLayouts(void *);
int MainMenuPacks_Create(void);
int CharaAssets_Create(void);
int SgPack_Create(void);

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
        MainMenu_SetupLayouts(g_MainMenu);
        if (MainMenuPacks_Create() && CharaAssets_Create() && SgPack_Create())
            return 1;
    }
    return 0;
}
}
