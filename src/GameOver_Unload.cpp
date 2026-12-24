#include "game/funcs.h"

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
extern "C" void ResTable_Remove(int);
extern "C" void Mob_Delete(int);
extern "C" void GameUi_SetNamePlateLayer(int);
extern "C" void GameUi_SetDialogTextLayer(int);
extern "C" void GameUi_SetDialogFrameLayer(int);

extern "C" void GameOver_Unload(void)
{
    if (g_GameOverScreen) {
        LayoutRes_Unload(0x3D);
        LayoutRes_Unload(0x3E);
        TexBank_Free(0x114);
        ResTable_Remove(0x1A);
        Mob_Delete(g_GameOverScreen->mob);
        Mob_Delete(g_GameOverScreen->loadMob);
        delete g_GameOverScreen;
        g_GameOverScreen = 0;
        GameUi_SetNamePlateLayer(-1);
        GameUi_SetDialogTextLayer(-1);
        GameUi_SetDialogFrameLayer(-1);
    }
}
