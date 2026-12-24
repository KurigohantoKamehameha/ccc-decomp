#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/install_funcs.h"
#include "game/install_globals.h"

extern "C" char D_089BE63C[1];
extern "C" int func_08970A00(int, int, const char *, int, const char *, int, int, int *);

int Install_OpenSavedDns(void)
{
    Binder *g = Binder_Get();
    const char *t = D_089BE63C;
    const char *s = D_089BE5C0;
    int z0 = 0;
    int z1 = 0;
    int r = -1;
    if (g->bindState != 2)
        r = func_08970A00(g->binder, z0, t, z1, s, g->work, g->workSize, &g->bindId);
    return r;
}
