#include "game/screen_state.h"
#include "game/sg_funcs.h"
#include "game/sg_globals.h"

extern "C" {
typedef struct Q Q;
typedef struct T T;

struct Q {
    char pad[0x14];
    unsigned char b18;
};

struct T {
    char pad[0x230];
    int m;
    char p234[0x244 - 0x234];
    Q q;
};

extern const ScreenStateFunc Sg_UpdateOpen_method;

extern unsigned char Sg_IsReady(void)
{
    T *t = (T *)g_Sg;
    if (!t)
        return 0;
    Q *q = &t->q;
    int r = 0;
    if (Sg_IsState((ScreenState *)&t->m, Sg_UpdateOpen_method) != 0 && q->b18 == 0)
        r = 1;
    return r;
}
}
