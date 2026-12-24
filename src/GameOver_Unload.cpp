#include "game/game_over_funcs.h"
#include "game/game_ui_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"

struct B {
    char pad[0x44];
    virtual ~B();
};

struct C : B {
    int mob;
    int loadMob;

    struct E {
        int pad[2];
        int f50;
        int r[9];
    } e[5];
};

extern "C" char g_CommonModelB[1], g_CommonModelA[1];
extern "C" C *g_GameOverScreen;

void GameOver_Unload(void)
{
    if (g_GameOverScreen) {
        LayoutRes_Unload(0x3D);
        LayoutRes_Unload(0x3E);
        TexBank_Free(0x114);
        ResTable_Remove(0x1A);
        Mob_Delete((Mob *)g_GameOverScreen->mob);
        Mob_Delete((Mob *)g_GameOverScreen->loadMob);
        delete g_GameOverScreen;
        g_GameOverScreen = 0;
        GameUi_SetNamePlateLayer(-1);
        GameUi_SetDialogTextLayer(-1);
        GameUi_SetDialogFrameLayer(-1);
    }
}
