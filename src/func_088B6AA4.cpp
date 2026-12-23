#include "game/layout_funcs.h"

template<class T> struct R { T *p; R(T *q) : p(q) {} };
extern "C" void func_088B6AA4(Layout *l, int var, int value)
{
    if (var >= 0) {
        LayoutRes *res = LayoutRes_Find(l->resourceId);
        if (res) {
            R<LayoutRes> saved(res);
            int ok = Mob_CreateVars(res);
            res = saved.p;
            if (ok)
                Mob_SetVar(res, var, value);
        }
    }
}
