#include "game/status_menu.h"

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

extern "C" void StatusMenu_SetParam(S *o, const T *v)
{
    T *c = &o->params;
    if (Diff(v, c)) {
        signed char x = v->started;
        c->started = x;
    }
}
