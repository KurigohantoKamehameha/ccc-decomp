#include "game/mem_funcs.h"
#include "game/sg_funcs.h"

struct T;
extern "C" struct T *g_Sg;
extern "C" void Sg_Ctor(struct T *, int, int);

bool Sg_Open(int a, int b)
{
    if (!g_Sg) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x3700);
        if (p) {
            Sg_Ctor(p, a, b);
            r = p;
        }
        g_Sg = r;
    }
    return g_Sg != 0;
}
