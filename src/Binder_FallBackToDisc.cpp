#include "game/binder.h"

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

extern "C" Binder *Binder_Get(void);
extern "C" int Install_SetMessage(void *, int);
extern "C" void Binder_CheckErrorKind(void);
extern "C" void Binder_RequestSwitch(int);

extern "C" void Binder_FallBackToDisc(void)
{
    Binder *x = Binder_Get();
    void *h = (*(void **)&x->errorKind);
    if (h && !x->errorShown) {
        R<Binder> r(x);
        int ok = Install_SetMessage(h, 1);
        x = r.p;
        if (ok) {
            r.p = x;
            Binder_CheckErrorKind();
            Binder_RequestSwitch(0);
            r.p->errorShown = 1;
        }
    }
}
