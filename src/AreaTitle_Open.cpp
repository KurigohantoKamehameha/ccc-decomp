#include "game/funcs.h"
struct T;
extern "C" T *g_AreaTitle;
extern "C" void AreaTitle_Ctor(T *, int);

extern "C" bool AreaTitle_Open(int a)
{
    if (!g_AreaTitle && a >= 0 && a < 0x19) {
        T *r = 0;
        T *p = (T *)Mem_New(0x100);
        if (p) {
            AreaTitle_Ctor(p, a);
            r = p;
        }
        g_AreaTitle = r;
    }
    return g_AreaTitle != 0;
}
