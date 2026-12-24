#include "game/task.h"
#include "game/funcs.h"

struct C : Task {
    int statusMob;
    int logMob;

    struct E {
        int pad[2];
        int pad8;
        int r[9];
    } e[5];
};

extern "C" char g_CommonModelB[1], g_CommonModelA[1];
extern "C" C *g_DungeonHud;
extern "C" void ResTable_Remove(int);
extern "C" void Mob_Delete(int);

extern "C" void DungeonHud_Close(void)
{
    if (g_DungeonHud) {
        LayoutRes_Unload(0x29);
        LayoutRes_Unload(0x2A);
        TexBank_Free(0x19);
        TexBank_Free(0x1C);
        TexBank_Free(0x116);
        ResTable_Remove(0x14);
        Mob_Delete(g_DungeonHud->statusMob);
        Mob_Delete(g_DungeonHud->logMob);
        delete g_DungeonHud;
        g_DungeonHud = 0;
    }
}
