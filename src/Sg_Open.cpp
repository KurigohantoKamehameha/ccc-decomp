#include "game/mem_funcs.h"
#include "game/sg_funcs.h"
#include "game/sg_globals.h"

struct T;

bool Sg_Open(int a, int b)
{
    if (!g_Sg) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x3700);
        if (p) {
            Sg_Ctor((Sg *)p, a, b);
            r = p;
        }
        g_Sg = (Sg *)r;
    }
    return g_Sg != 0;
}
