#include "game/funcs.h"
struct T;
extern "C" T *g_InfoMatPop;
extern "C" void InfoMatPop_Ctor(T *, int, int, int);
extern "C" void InfoMatPop_OpenEx(int a, int b)
{
    if (!g_InfoMatPop && b > 0) {
        T *r = 0;
        T *p = (T *)Mem_New(0x230);
        if (p) {
            InfoMatPop_Ctor(p, a, b, 1);
            r = p;
        }
        g_InfoMatPop = r;
    }
}
