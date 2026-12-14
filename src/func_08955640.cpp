struct I { int v; I(int x) : v(x) {} };
struct E { char p[0x48]; short id; };
extern "C" E *func_089554A8(void);
extern "C" void func_089550DC(E *, int, int);
extern "C" int func_08955640(int a, int b)
{
    I hb(b);
    I ha(a);
    E *e = func_089554A8();
    b = hb.v;
    a = ha.v;
    if (e) {
        func_089550DC(e, a, b);
        return e->id;
    }
    return -1;
}
