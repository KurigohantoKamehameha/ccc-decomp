template<class T> struct R { T *p; R(T *q) : p(q) {} };
struct X { char pad[0x24]; void *errorKind; unsigned char errorShown; };
extern "C" X *Binder_Get(void);
extern "C" int Install_SetMessage(void *, int);
extern "C" void Binder_CheckErrorKind(void);
extern "C" void Binder_RequestSwitch(int);
extern "C" void Binder_FallBackToDisc(void)
{
    X *x = Binder_Get();
    void *h = x->errorKind;
    if (h && !x->errorShown) {
        R<X> r(x);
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
