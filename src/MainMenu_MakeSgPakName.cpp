#include "game/libc_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/sg_entry_funcs.h"

struct Q {
    int a;
    int b;
};

extern "C" char g_MainMenuSgPakName[1];
extern "C" char s_pack_mainmenu_sg_s_02d[1];

char *MainMenu_MakeSgPakName(AssetSelection *assetSelection)
{
    Q *q = (Q *)assetSelection;
    int v = (int)SgEntry_GetCharaCode(q->a);
    if (v) {
        int b = q->b;
        if (b >= 0 && b < 4) {
            memset(g_MainMenuSgPakName, 0, 0x80);
            sprintf(g_MainMenuSgPakName, s_pack_mainmenu_sg_s_02d, v, b);
            return g_MainMenuSgPakName;
        }
    }
    return 0;
}
