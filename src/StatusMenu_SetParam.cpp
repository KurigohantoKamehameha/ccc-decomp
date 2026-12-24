#include "game/status_menu.h"

struct T { unsigned char a; };

inline bool Same(const T *a, const T *b) { return a == b; }
inline bool Diff(const T *a, const T *b) { return !Same(a, b); }
extern "C" void StatusMenu_SetParam(StatusMenu *o, const T *v)
{
    T *c = ((T *)&o->f14);
    if (Diff(v, c)) {
        signed char x = v->a;
        c->a = x;
    }
}
