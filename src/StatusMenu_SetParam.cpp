#include "game/status_menu.h"
#include "game/status_menu_funcs.h"

struct T {
    unsigned char started;
};

struct S {
    char pad[0x14];
    T params;
};

inline bool Same(const T *a, const T *b)
{
    return a == b;
}

inline bool Diff(const T *a, const T *b)
{
    return !Same(a, b);
}

void StatusMenu_SetParam(void *oArg, const void *vArg)
{
    S *o = (S *)oArg;
    const T *v = (const T *)vArg;
    T *c = &o->params;
    if (Diff(v, c)) {
        signed char x = v->started;
        c->started = x;
    }
}
