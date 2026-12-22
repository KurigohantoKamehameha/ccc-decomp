struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
struct Unit;
struct R { int f0; Unit *f4; int f8, fC, f10, f14, f18; V v; unsigned char f30, f31; R(const R &o) : f0(o.f0), f4(o.f4), f8(o.f8), fC(o.fC), f10(o.f10), f14(o.f14), f18(o.f18), v(o.v), f30(o.f30), f31(o.f31) {} R() {} };
struct Bb { unsigned char f0; int f4, f8, fC, f10, f14, f18, f1C; unsigned char f20; int f24, f28, f2C, f30, f34, f38; float f3C; int f40; int Is20() const { return f20; } };
struct Unit { int f0; char pad4[0x8]; Unit* fC; char pad10[0x4]; int f14; char pad18[0x124]; int f13C; char pad140[0x40]; int f180[21]; char pad1D4[0x1078]; int f124C; int f1250; int f1254; };
struct Battle { char pad0[0x3E0]; int* f3E0; };
extern "C" { float func_08864344(Unit *); int func_088644DC(Unit *); unsigned char func_08828D54(int, int, Bb *, int *); int func_0886CE54(Unit *, int, int); Battle *Battle_Get(void);
void func_088570F4(int *, int, int, int, int, int, int); int func_08865C80(Unit *, int, int, int, int, int, int, int, int); int func_0884BDEC(Unit *); void func_08849554(Unit *, int, int);
void func_08857678(int *, int, int, int, int, int, int, int); void func_08841D80(Unit *); int func_088251EC(int, int, int); void func_088272C4(int, int); void func_088635E8(Unit *); void func_08842A90(Unit *, R); void Flag_Split(int, int *, int *); }
inline void AddC(int &a, int v) { a += v; }
inline bool Bt(const int (*f)[3], int i, int n) { int w, k; Flag_Split(n, &w, &k); return (f[i][w] & (1 << k)) != 0; }
inline bool Any(Unit *u, int f) { int n = 0; for (int i = 0; i < 7; i++) if (Bt((const int (*)[3])u->f180, i, f)) n++; return n > 0; }
struct Bv { unsigned char v[0x44]; };
inline int Pos(int v) { int r = -1; if (v > 0) r = v; return r; }
extern "C" void func_0883F04C(Unit *a, Unit *t, R r, Bb b)
{
    unsigned int kv2801 = 1u;
    if (r.f30)
    {
        int x = a->f0, y = t->f0;
        b.f3C = func_08864344(t);
        b.f40 = func_088644DC(t);
        int aid = -1;
        unsigned char ok = func_08828D54(x, y, &b, &aid);
        if (func_0886CE54(t, aid, b.f38))
        {
            int side = 0;
            if (t->f14 == 0 || t->f14 == 2)
                side = 1;
            Battle *bt = Battle_Get();
            if (bt)
                func_088570F4(bt->f3E0, side, -1, 0xC, 0, 0, 0x4000);
        }
        if (t->f1254)
            b.f20 = 1;
        if (r.f14)
        {
            int zkd = b.f24;
            if (func_08865C80(t, zkd, b.f28, b.f2C, b.f30, b.f34, b.f38, a->f14, kv2801) && zkd == 9 && func_0884BDEC(a->fC))
                func_08849554(a->fC, 0x16, 0);
            if (aid == 0xB)
            {
                int side = 0;
                if (t->f14 == 0 || t->f14 == 2)
                    side = 1;
                Battle *bt = Battle_Get();
                if (bt)
                    func_088570F4(bt->f3E0, side, -1, 0xC, 0, 0, a->f1254);
            }
        }
        if (!ok)
            r.f18 = -1;
        else
            if (!((Bv *)&b)->v[0x20] && Any(t, 0x18))
                b.f14 = 0;
        if (aid == 0x22)
        {
            a->f1250 += b.f18;
            a->f1254 |= 0x20000;
        }
        else
            a->f1250 += b.f14;
        if (!((Bv *)&b)->v[0x20])
            AddC(a->f13C, b.f14);
        if (((Bv *)&b)->v[0x20])
        {
            int d = Pos(b.f14), e = Pos(b.f18);
            Battle *bt = Battle_Get();
            if (bt)
                func_08857678(bt->f3E0, t->f14, d, e, 0xC, 0, 0, t->f1254);
            t->f124C = 0;
            t->f1250 = 0;
            t->f1254 = 0;
            if (d > 0)
                func_08841D80(t);
        }
        else
            if (ok && b.f4 == 1 && Any(t, 0x16))
            {
                int v = func_088251EC(b.f10, a->f0, 1);
                func_088272C4(t->f0, v);
                Battle *bt = Battle_Get();
                if (bt)
                    func_08857678(bt->f3E0, t->f14, -1, v, 0xC, 0, 0, 0);
                r.f18 = 8;
                func_088635E8(t);
                a->f1254 |= 1;
            }
        int k = a->f14;
        if ((k == 2 && t->f14 == 0) || (k == 3 && t->f14 == 1))
        {
            if (func_0884BDEC(t))
                func_08849554(t, 0x14, 0);
        }
    }
    func_08842A90(t, r);
}
