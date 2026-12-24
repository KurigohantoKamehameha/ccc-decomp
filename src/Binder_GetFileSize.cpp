#include "game/binder.h"
#include "game/binder_funcs.h"

extern "C" int func_08972DA0(int, int, int);

int Binder_GetFileSize(int a, int b)
{
    Binder *g = Binder_Get();
    int r = 0;
    if (func_08972DA0(g->binder, a, b))
        r = 1;
    return r;
}
