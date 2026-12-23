struct P { int a, b, c, d, e, f, g, h; };
struct Unit { char pad0[0x4]; Unit* f4; char pad8[0xE0]; int fE8; P fEC; char pad10C[0x1034]; int f1140; char pad1144[0x108]; int f124C; int f1250; int f1254; void Inc() { int v = ++f124C; int r = 0; bool n = v < r; if (!n) { r = 99; if (!(r < v)) r = v; } f124C = r; } };
struct W { int a, b, c; int d; int e; };
struct M { char _0[0x898]; W f898[4]; void Set1(int i, int v) { f898[i].a = v; f898[i].b = -1; f898[i].c = 0; f898[i].d = 0; f898[i].e = 0; } void Set2(int i, int v, int u) { f898[i].a = v; f898[i].b = u; f898[i].c = 0; f898[i].d = 1; } void Set3(int i) { f898[i].b = -1; f898[i].c = 0; f898[i].d = 2; } void Set5(int i, int v) { if (f898[i].e == 0) { f898[i].a = v; f898[i].b = -1; f898[i].c = 0; f898[i].d = 0; f898[i].e = 1; } } };
struct T { int a, b, c; };
struct Q { int f0[52]; int fD0; int rest[14]; };
struct Bi { char pad0[0x728]; int f728; char pad72C[0x4C]; int f778; };
struct Bt { char pad0[0x360]; Bi* f360; };
struct Ls { Unit *u[4]; Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct Ar { int v[2]; int At(int i) const { return v[i]; } };
struct S { char pad0[0xF4]; Ls fF4; Q f104[2]; char pad31C[0x8]; int f324; char pad328[0x4]; int f32C; int f330[2]; int f338; int f33C; char pad340[0x8C]; int f3CC; int f3D0; char pad3D4[0xC]; M* f3E0; T f3E4[2]; char pad3FC[0xC]; Ar f408; char pad410[0x4]; };
extern "C" { extern Bt *g_Battle;  int func_0886325C(Unit *); int func_088645F0(Unit *, P, bool); void func_08842C6C(Unit *, int, int, int, int, int); void List_ClearNoFail_0899EFF8(int *); void func_0885AD90(M *, int, int);
void func_08841760(Unit *, int); void func_08840E80(Unit *); int func_088373B0(int); void func_08864F68(Unit *, bool, bool, int, int); }
inline bool Has(int f, int m) { return (f & m) != 0; }
extern "C" void func_0885368C(S *s)
{
    int id[2];
    unsigned char b[2];
    b[0] = 0;
    b[1] = 0;
    for (int i = 0; i < 2; i++)
    {
        int o = i == 0;
        id[i] = -1;
        Unit *u = s->fF4.At(i);
        Unit *t = u->f4;
        if (u)
        {
            if (func_0886325C(u))
            {
                bool m = false;
                if (s->f408.At(s->f324) == 7 || s->f408.At(s->f324) == 8)
                    m = true;
                else
                    if (s->f32C & 2)
                    {
                        if (!(s->f330[i] & 8))
                        {
                            P p = u->fEC;
                            id[i] = func_088645F0(t, p, Has(s->f330[i], 0x10));
                            b[i] = 1;
                        }
                        else
                            if (i == 0)
                            {
                                func_08842C6C(u, 0x1008000, 8, 0x60, 0, 0);
                                List_ClearNoFail_0899EFF8(&u->fE8);
                                List_ClearNoFail_0899EFF8(&t->fE8);
                                s->f330[0] |= 0x40; s->f330[1] |= 0x40; s->f33C = 2; s->f338 = 2;
                            }
                    }
                    else
                    {
                        P p = u->fEC;
                        id[i] = func_088645F0(t, p, Has(s->f330[i], 0x10));
                        P x, y;
                        P *px = &x, *py = &y;
                        b[i] = 1;
                    }
                if (Has(u->f1140, 0x80) && !m)
                {
                    id[i] = -1;
                    List_ClearNoFail_0899EFF8(&u->fE8);
                    b[i] = 0;
                }
                if ((s->f330[i] & 8) && !m)
                {
                    s->f3CC |= 1;
                    s->f3D0 = g_Battle->f360->f728;
                }
                else if ((s->f330[i] & 0x10) && !m)
                {
                    s->f3CC |= 2;
                    s->f3D0 = g_Battle->f360->f778;
                }
                if (!m)
                {
                    if (!(s->f330[i] & 8) && !(s->f330[i] & 0x10)) { u->Inc(); t->f124C = 0; t->f1250 = 0; t->f1254 = 0;  } else { if (u->f124C == 0) u->f124C = 1; }
                }
                if (s->f3E4[i].a != 0 && !(s->f330[o] & 0x20))
                {
                    func_0885AD90(s->f3E0, i, 0);
                    if (s->f3E4[i].a == 1)
                    {
                        s->f3E0->Set1(i, s->f3E4[i].b);
                    }
                    else
                        if (s->f3E4[i].a == 2)
                        {
                            s->f3E0->Set2(i, s->f3E4[i].b, s->f3E4[i].c);
                        }
                        else
                            if (s->f3E4[i].a == 3)
                            {
                                s->f3E0->Set3(i);
                            }
                    if (s->f3E4[o].a == 3)
                    {
                        s->f3E0->Set3(o);
                        s->f3E4[o].a = 0;
                    }
                    s->f3E4[i].a = 0;
                }
                else
                    if (s->f32C & 0x84)
                    {
                        if (s->f3E4[i].a == 0)
                        {
                            func_0885AD90(s->f3E0, i, 1);
                            s->f3E0->Set5(i, s->f3E4[i].b);
                        }
                        s->f3E4[i].a = 0;
                    }
            }
        }
    }
    for (int i = 0; i < 2; i++)
    {
        Unit *u = s->fF4.At(i);
        Unit *t = u->f4;
        if (u)
        {
            if (b[i])
            {
                if (id[i] != -1) { func_08841760(t, id[i]); func_08840E80(t); }
                bool x = Has(s->f330[i], 0x10), y = Has(u->f1140, 0x80);
                int z = func_088373B0(s->f104[i].f0[s->f324]);
                func_08864F68(u, x, y, z, s->f104[i].fD0);
            }
        }
    }
}
