#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/install_funcs.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

void Binder_FallBackToDisc(void)
{
    Binder *x = Binder_Get();
    void *h = (*(void **)&x->errorKind);
    if (h && !x->errorShown) {
        R<Binder> r(x);
        int ok = Install_SetMessage((int)h, 1);
        x = r.p;
        if (ok) {
            r.p = x;
            Binder_CheckErrorKind();
            Binder_RequestSwitch(0);
            r.p->errorShown = 1;
        }
    }
}
