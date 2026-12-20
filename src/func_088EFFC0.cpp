#include "game/funcs.h"
extern "C" void *func_088E1A24(unsigned, int);
struct H {
    void *p;
    H() : p(0) {}
    static void *operator new(unsigned n) { return Mem_New(n); }
    static void *operator new(unsigned n, int k) { return func_088E1A24(n, k); }
};
extern "C" H *func_088EFFC0(void *a, int b, void *c, int d, void *e, int f, unsigned char tmp)
{
    H *h;
    if (tmp) h = new (1) H;
    else h = new H;
    if (h) {
        h->p = File_Load(a, b, (int)(c), d, (int)(e), f);
        if (h->p) return h;
        Mem_Free(h);
    }
    return 0;
}
