#include "game/mem_funcs.h"
#include "game/reizyu_funcs.h"
#include "game/reizyu_globals.h"

struct T;

bool Reizyu_Open(int a)
{
    if (!g_Reizyu) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0xB0);
        if (p) {
            Reizyu_LoadAssets((Reizyu *)p, a);
            r = p;
        }
        g_Reizyu = (Reizyu *)r;
    }
    return g_Reizyu != 0;
}
