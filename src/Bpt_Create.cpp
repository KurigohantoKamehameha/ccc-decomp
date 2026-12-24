#include "game/bpt_funcs.h"
#include "game/mem_funcs.h"

struct T;
extern "C" T *g_Bpt;

void Bpt_Create(void)
{
    if (!g_Bpt) {
        T *r = 0;
        T *p = (T *)Mem_New(0x60);
        if (p) {
            Bpt_Ctor((Bpt *)p);
            r = p;
        }
        g_Bpt = r;
        Bpt_Init((Bpt *)r);
    }
}
