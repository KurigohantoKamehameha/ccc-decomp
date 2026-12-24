#include "game/funcs.h"
struct T;
extern "C" T *g_Battle;
extern "C" void Battle_Ctor(T *, int);
extern "C" void func_0883FAEC(void);
extern "C" bool Battle_New(int a)
{
    if (!g_Battle) {
        func_0883FAEC();
        T *r = 0;
        T *p = (T *)Mem_New(0x45C);
        if (p) {
            Battle_Ctor(p, a);
            r = p;
        }
        g_Battle = r;
    }
    return g_Battle != 0;
}
