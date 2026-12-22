extern "C" { int func_08890C1C(void *); void Mem_Free(void *); }
template<class T> struct R { T p; R(T q) : p(q) {} };
struct H { int flags; void *self; H(void *s, int f) { self = s; flags = f; } };
extern "C" void func_08890BCC(void *self, int flags)
{
    int g = flags;
    void *q = self;
    if (q) {
        H h(q, g);
        func_08890C1C(q);
        q = h.self;
        g = h.flags;
        if (g & 1)
            Mem_Free(q);
    }
}
