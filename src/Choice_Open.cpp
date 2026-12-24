#include "game/funcs.h"
struct T;
extern "C" T *g_Choice;
extern "C" void Choice_Ctor(T *);
extern "C" void Choice_LoadAssets(T *);

extern "C" void Choice_Open(void)
{
    if (!g_Choice) {
        T *r = 0;
        T *p = (T *)Mem_New(0x290);
        if (p) {
            Choice_Ctor(p);
            r = p;
        }
        g_Choice = r;
        Choice_LoadAssets(r);
    }
}
