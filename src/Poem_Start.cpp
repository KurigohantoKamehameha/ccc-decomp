#include "game/mem_funcs.h"
#include "game/poem_funcs.h"

struct T;
extern "C" T *g_PoemCurrent;
extern "C" void Poem_Ctor(T *, int);

void Poem_Start(int a)
{
    if (!g_PoemCurrent && a >= 0 && a < 9) {
        T *r = 0;
        T *p = (T *)Mem_New(0x170);
        if (p) {
            Poem_Ctor(p, a);
            r = p;
        }
        g_PoemCurrent = r;
    }
}
