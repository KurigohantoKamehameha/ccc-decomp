#include "game/funcs.h"
#include "game/protos.h"
extern "C" int g_StatusPool;
extern "C" char g_StatusList[];
extern "C" int FixedPool_New(int, int);

extern "C" void StatusList_Create(int arg0, int arg1, int arg2, int arg3)
{
    if (g_StatusPool != 0) {
        return;
    }
    int r0 = FixedPool_New(0x20, 0xB);
    g_StatusPool = r0;
    DList_Init((&g_StatusList));
    return;
}
