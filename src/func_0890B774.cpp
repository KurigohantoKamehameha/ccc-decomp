template<class T> struct R { T *p; R(T *q) : p(q) {} };
struct X { char pad[0x24]; void *f24; unsigned char done; };
extern "C" X *func_0890B188(void);
extern "C" int Install_SetMessage(void *, int);
extern "C" void func_0890B0F4(void);
extern "C" void func_0890B8F0(int);
extern "C" void func_0890B774(void)
{
    X *x = func_0890B188();
    void *h = x->f24;
    if (h && !x->done) {
        R<X> r(x);
        int ok = Install_SetMessage(h, 1);
        x = r.p;
        if (ok) {
            r.p = x;
            func_0890B0F4();
            func_0890B8F0(0);
            r.p->done = 1;
        }
    }
}
