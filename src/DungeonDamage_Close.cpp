#include "game/task.h"
#include "game/funcs.h"

struct C : Task {
    int pad48[2];

    struct E {
        int mob;
        int r[11];
    } e[5];
};

extern "C" char g_CommonModelB[1], g_CommonModelA[1];
extern "C" C *g_DungeonDamage;
extern "C" void Mob_Delete(int);

extern "C" void DungeonDamage_Close(void)
{
    if (g_DungeonDamage) {
        LayoutRes_Unload(0x3F);
        for (int i = 0; i < 5; i++)
            Mob_Delete(g_DungeonDamage->e[i].mob);
        TexBank_Free(0x3F);
        delete g_DungeonDamage;
        g_DungeonDamage = 0;
    }
}
