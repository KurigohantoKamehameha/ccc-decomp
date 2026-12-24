#include "game/binder.h"

extern "C" Binder *Binder_Get(void);
extern "C" char D_089BE5C0[];
extern "C" int func_08970620(int, int, const char *, int, int, int *);

extern "C" int Install_OpenDiscDns(void)
{
    Binder *g = Binder_Get();
    const char *s = D_089BE5C0;
    int r = -1;
    if (g->bindState != 1)
        r = func_08970620(g->binder, 0, s, g->work, g->workSize, &g->bindId);
    return r;
}
