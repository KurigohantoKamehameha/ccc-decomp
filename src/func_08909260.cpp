extern "C" { extern int D_08A2B958; void *func_088E1AAC(unsigned, int); void *func_0898854C(char *, int, int, void (*)(void), int); void *__vec_new(int, int, int, void (*)(void)); }
extern "C" { void *Mem_New(unsigned); void *func_088E1A24(unsigned, int); struct Hd; int func_08908C34(Hd *); void *func_089090A0(void *); void *func_089090FC(void *); void *func_08909158(void *); void *func_089091B4(void *); int func_08908D5C(Hd *, void *); int func_08908DC8(Hd *, void *); int func_08908E38(Hd *, void *); int func_08908EA8(Hd *, void *); void func_08909210(void); }
struct Base { static void *operator new(unsigned n) { return Mem_New(n); } static void *operator new(unsigned n, int k) { return func_088E1A24(n, k); } };
struct P0 : Base { char b[0x20]; P0() { func_089090A0(this); } };
struct P1 : Base { char b[0x40]; P1() { func_089090FC(this); } };
struct P2 : Base { char b[0x200]; P2() { func_08909158(this); } };
struct P3 : Base { char b[0x400]; P3() { func_089091B4(this); } };
struct Slot { void *p; int k; };
struct T { char p[12]; Hd *h; };
struct E { char p[20]; T *t; };
struct O { Slot *s; int n; };
inline Slot *NewPool(int m) { Slot *r = 0; int n; int p = (int)func_088E1AAC((n = m) * 8 + D_08A2B958, 1); if (p) { int zd = D_08A2B958; r = (Slot *)func_0898854C((char *)(p + zd), n, 8, func_08909210, 0); } return r; }
extern "C" int func_08909260(O *o, E *e, int n, unsigned char pooled)
{
    if (!e || n <= 0) return 0;
    Slot *s;
    if (pooled) s = NewPool(n);
    else s = (Slot *)__vec_new(0, n, 8, func_08909210);
    if (!s) return 0;
    o->s = s;
    o->n = n;
    for (int i = 0; i < n; i++) {
        Hd *h = e[i].t->h;
        int k = func_08908C34(h);
        switch (k) {
        case 0: { P0 *p; if (pooled) p = new (1) P0; else p = new P0; if (p && func_08908D5C(h, p)) o->s[i].p = p; o->s[i].k = k; break; }
        case 1: { P1 *p; if (pooled) p = new (1) P1; else p = new P1; if (p && func_08908DC8(h, p)) o->s[i].p = p; o->s[i].k = k; break; }
        case 2: { P2 *p; if (pooled) p = new (1) P2; else p = new P2; if (p && func_08908E38(h, p)) o->s[i].p = p; o->s[i].k = k; break; }
        case 3: { P3 *p; if (pooled) p = new (1) P3; else p = new P3; if (p && func_08908EA8(h, p)) o->s[i].p = p; o->s[i].k = k; break; }
        }
    }
    return 1;
}
