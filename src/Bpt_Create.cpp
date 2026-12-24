#include "game/bpt_funcs.h"
#include "game/mem_funcs.h"
#include "game/bpt_globals.h"

struct T;

void Bpt_Create(void)
{
    if (!g_Bpt) {
        T *r = 0;
        T *p = (T *)Mem_New(0x60);
        if (p) {
            Bpt_Ctor((Bpt *)p);
            r = p;
        }
        g_Bpt = (Bpt *)r;
        Bpt_Init((Bpt *)r);
    }
}
