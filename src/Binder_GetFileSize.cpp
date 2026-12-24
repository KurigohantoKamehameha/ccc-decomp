#include "game/binder.h"

extern "C" Binder *Binder_Get(void);
extern "C" int func_08972DA0(int, int, int);

extern "C" int Binder_GetFileSize(int a, int b)
{
    Binder *g = Binder_Get();
    int r = 0;
    if (func_08972DA0(g->binder, a, b))
        r = 1;
    return r;
}
