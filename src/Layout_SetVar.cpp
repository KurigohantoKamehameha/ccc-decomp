#include "game/layout_funcs.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

extern "C" void Layout_SetVar(Layout *layout, int var, int value)
{
    if (var >= 0) {
        LayoutRes *res = LayoutRes_Find(layout->resourceId);
        if (res) {
            R<LayoutRes> saved(res);
            int ok = LayoutRes_CreateVars(res);
            res = saved.p;
            if (ok)
                Mob_SetVar(res, var, value);
        }
    }
}
