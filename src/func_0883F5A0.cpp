struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *); void Vfpu_Vec3Add(V *, const V *, const V *); void Vfpu_Vec3Scale(V *, const V *, float); void Vfpu_Vec3Normalize(V *, const V *);
}
struct Unit;
struct R { int f0; Unit *f4; int f8, fC, f10, f14, f18; V v; unsigned char f30, f31; R(const R &o) : f0(o.f0), f4(o.f4), f8(o.f8), fC(o.fC), f10(o.f10), f14(o.f14), f18(o.f18), v(o.v), f30(o.f30), f31(o.f31) {} R() {} };
struct A { unsigned char f0; int f4, f8, fC, f10, f14; float f18, f1C, f20, f24, f28, f2C, f30; int f34, f38; };
struct Bb { unsigned char f0; int v[16]; };
struct Unit { char pad0[0x4]; Unit* f4; char pad8[0x50]; int f58; A f5C; char pad98[0xE8]; int f180[21]; char pad1D4[0x108C]; R f1260; char pad12A0[0x4]; Bb f12A4; int f12E8; };
struct Battle { char pad0[0xF4]; Unit* units[4]; };
struct Un : Unit { void Rd(R *a) const { a->f0 = f1260.f0; a->f4 = f1260.f4; a->f8 = f1260.f8; a->fC = f1260.fC; a->f10 = f1260.f10; a->f14 = f1260.f14; a->f18 = f1260.f18; a->v.x = f1260.v.x; a->v.y = f1260.v.y; a->v.z = f1260.v.z; a->f30 = f1260.f30; a->f31 = f1260.f31; } };
struct Rq { A a; Bb b; Rq() {} Rq(A x, Bb y) : a(x), b(y) {} };
extern "C" { int SkillData_Get0A(int); int SkillData_Get0C(int); void func_088266A0(int *, int *, int *); Unit *func_0883E198(Unit *, int); void Flag_Split(int, int *, int *);
void func_0883E43C(Unit *, Unit *, R, A *); void func_0883F04C(Unit *, Unit *, R, Bb *); }
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline bool Has(Unit **u, int i) { bool r = At(u, i) != 0; return r; }
inline bool Bt(const int (*f)[3], int i, int n) { int w, k; Flag_Split(n, &w, &k); return (f[i][w] & (1 << k)) != 0; }
inline bool Any(Unit *u) { int n = 0; for (int i = 0; i < 7; i++) if (Bt((const int (*)[3])u->f180, i, 0x18)) n++; return n > 0; }
extern "C" void func_0883F5A0(Battle *b, Un *q)
{
    R r;
    q->Rd(&r);
    Unit *u = r.f4;
    int id = u->f58;
    Rq rq;
    rq.a = u->f5C;
    rq.b = u->f12A4;
    int kind = -1, sub = -1;
    int mode = u->f12E8;
    switch (mode) {
    case 1:
        kind = SkillData_Get0A(id);
        sub = SkillData_Get0C(id);
        break;
    case 2:
        func_088266A0(&rq.b.v[0], &kind, &sub);
        break;
    }
    Unit *t = 0;
    switch (kind) {
    case 0:
        t = u;
        break;
    case 1:
        t = u->f4;
        break;
    case 2:
        t = u;
        break;
    }
    if (!t)
        return;
    for (int i = 0; i < 4; i++) {
        if (!Has(b->units, i))
            continue;
        Unit *g = 0;
        bool done = false;
        if (sub == 0) {
            g = func_0883E198(t, 0);
            if (kind == 2 && i == 0)
                t = u->f4;
            else
                done = true;
        } else if (sub == 1) {
            g = func_0883E198(t, 1);
            if (kind == 2 && i == 0)
                t = u->f4;
            else
                done = true;
        } else if (sub == 2) {
            if (i == 0 || i == 2)
                g = func_0883E198(t, 0);
            else if (i == 1 || i == 3) {
                g = func_0883E198(t, 1);
                if (kind == 2 && i == 1)
                    t = u->f4;
                else
                    done = true;
            }
        } else {
            if (i == 0)
                g = func_0883E198(t, 0);
            else if (i == 1) {
                g = func_0883E198(t, 1);
                t = u->f4;
            } else if (i == 2)
                g = func_0883E198(t, 0);
            else if (i == 3) {
                g = func_0883E198(t, 1);
                done = true;
            }
        }
        if (g) {
            if (Any(g)) {
                rq.b.f0 = 1;
                rq.a.f0 = 1;
            }
            if (mode == 1)
                func_0883E43C(u, g, r, &rq.a);
            else {
                R x, y;
                R *px = &x, *py = &y;
                func_0883F04C(u, g, r, &rq.b);
            }
        }
        if (done)
            break;
    }
}
