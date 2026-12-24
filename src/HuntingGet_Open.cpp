#include "game/funcs.h"
struct T;
extern "C" struct T *g_HuntingGet;
extern "C" void HuntingGet_Ctor(struct T *, int);

extern "C" void HuntingGet_Open(int a)
{
    if (!g_HuntingGet) {
        struct T *p = (struct T *)Mem_New(0x5C);
        if (p) {
            HuntingGet_Ctor(p, a);
        }
    }
}
