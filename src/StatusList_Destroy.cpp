#include "game/funcs.h"
#include "game/protos.h"
extern "C" int g_StatusPool;
extern "C" char g_StatusList[];
extern "C" int FixedPool_Delete(int);

extern "C" void StatusList_Destroy(int arg0, int arg1, int arg2, int arg3)
{
    if (g_StatusPool == 0) {
        return;
    }
    DList_Init((&g_StatusList));
    FixedPool_Delete(g_StatusPool);
    g_StatusPool = 0;
    return;
}
