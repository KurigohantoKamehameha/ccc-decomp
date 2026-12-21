struct S { char p[0xC]; void *mob; };
extern "C" void *func_088E4740(void *);
extern "C" int func_088E533C(void *);
extern "C" void func_088E540C(void *, int, int);
template<class T> struct R { T *p; R(T *q) : p(q) {} };
extern "C" void func_088B6AA4(S *s, int id, int v)
{
    if (id >= 0) {
        void *m = func_088E4740(s->mob);
        if (m) {
            R<void> saved(m);
            int ok = func_088E533C(m);
            m = saved.p;
            if (ok)
                func_088E540C(m, id, v);
        }
    }
}
