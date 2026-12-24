struct AssetSelection;
struct Q {
    int a;
    int b;
};

extern "C" int SgEntry_GetCharaCode(int);
extern "C" char g_MainMenuSgTxbPath[1];
extern "C" char s_interface_mainmenu_main_sg_s_02d_txb[1];
extern "C" void memset(void *, int, int);
extern "C" int sprintf(char *, const char *, ...);

extern "C" char *MainMenu_MakeSgTxbPath(AssetSelection *assetSelection)
{
    Q *q = (Q *)assetSelection;
    int v = SgEntry_GetCharaCode(q->a);
    if (v) {
        int b = q->b;
        if (b >= 0 && b < 4) {
            memset(g_MainMenuSgTxbPath, 0, 0x80);
            sprintf(g_MainMenuSgTxbPath, s_interface_mainmenu_main_sg_s_02d_txb, v, b);
            return g_MainMenuSgTxbPath;
        }
    }
    return 0;
}
