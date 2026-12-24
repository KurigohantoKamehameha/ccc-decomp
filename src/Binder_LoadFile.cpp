#include "game/binder.h"
#include "game/binder_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int func_0897AF9C(void *, int, int, long long, long long, int, long long);

int Binder_LoadFile(void *x, int a, long long b, long long c, int d, long long e)
{
    int r;
    Binder *t;
    t = Binder_Get();
    r = 1;
    if (t->bindState && !func_0897AF9C(x, t->binder, a, b, c, d, e))
        r = 0;
    return r;
}
#ifdef __cplusplus
}
#endif
