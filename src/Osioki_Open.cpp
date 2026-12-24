#include "game/mem_funcs.h"
#include "game/osioki_funcs.h"

struct T;
extern "C" T *g_Osioki;
extern "C" int g_OsiokiChoice;

bool Osioki_Open(int a)
{
    if (!g_Osioki && Osioki_IsValidStage(a)) {
        T *r = 0;
        T *p = (T *)Mem_New(0x940);
        if (p) {
            Osioki_Ctor(p, a);
            r = p;
        }
        g_Osioki = r;
        g_OsiokiChoice = -1;
    }
    return g_Osioki != 0;
}
