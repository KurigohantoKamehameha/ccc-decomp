#include "game/task.h"
#include "game/funcs.h"

struct C : Task {
    int mob;
};

extern "C" C *g_DayResult;
extern "C" void SgPack_Release(void);
extern "C" void ResTable_Remove(int);
extern "C" void Mob_Delete(int);

extern "C" void DayResult_Unload(void)
{
    if (g_DayResult) {
        SgPack_Release();
        LayoutRes_Unload(0x36);
        TexBank_Free(0x11B);
        ResTable_Remove(0x17);
        Mob_Delete(g_DayResult->mob);
        delete g_DayResult;
        g_DayResult = 0;
    }
}
