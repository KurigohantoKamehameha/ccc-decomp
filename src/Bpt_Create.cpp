#include "game/funcs.h"
struct T;
extern "C" T *g_Bpt;
extern "C" void Bpt_Ctor(T *);
extern "C" void Bpt_Init(T *);

extern "C" void Bpt_Create(void)
{
    if (!g_Bpt) {
        T *r = 0;
        T *p = (T *)Mem_New(0x60);
        if (p) {
            Bpt_Ctor(p);
            r = p;
        }
        g_Bpt = r;
        Bpt_Init(r);
    }
}
