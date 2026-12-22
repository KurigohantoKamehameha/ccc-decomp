struct Pd { char _0[0x3C]; int f3C; char _1[0x14]; int f54; };
struct Snd; struct Ie { int v; }; struct Ix2 { char p[0x104]; union { int f104[7]; Ie w[7]; struct { int v[7]; } a; }; }; struct Iv { int v[256]; }; struct Iw { int v[2]; };
struct E8 { unsigned char b; int i; };
struct M { char _0[0x740]; int f740; char _1[0xA8]; int f7EC; char _2[0xD0]; E8 f8C0[6]; void Clr(int i) { f8C0[i].b = 0; f8C0[i].i = 0; } bool On() const { return f7EC & 1; } };
struct Battle { char pad0[0x154]; int f154; };
struct S { char pad0[0xF0]; int fF0; char padF4[0x10]; int f104[7]; char pad120[0x2C]; int f14C; char pad150[0x6C]; int f1BC; char pad1C0[0x3C]; union { int f1FC; unsigned int u1FC; }; char pad200[0x10]; int f210; char pad214[0x110]; int f324; char pad328[0xB8]; M* f3E0; char pad3E4[0x44]; int f428; int At1(int i) const { return f104[i]; } int At2(int i) const { const int *p = f104; return p[i]; } bool Cu(int i) const { return f1FC == i; } bool Ok() const { return f1FC != -1; } };
extern "C" { extern Pd g_Pad; extern Snd *g_Sound; int func_08856E04(M *); int func_0884C310(void); void func_08857E9C(M *); int func_08857F2C(M *); void func_0884DF74(S *); void Sound_PlaySeIndex(Snd *, int, bool, void *, int, int);
void func_08856B94(M *, int, int, int, int); void func_08837088(S *, int *, int *, int); int func_08834DC8(S *, int, int *, int); int func_0890E978(Pd *, int); int func_0884B8E0(int); int func_088343BC(S *, int, int); Battle *Battle_Get(void); }
inline bool P3C(const Pd &p) { return p.f3C == 0; }
inline bool P54(const Pd &p) { return p.f54 == 0; }
inline void Se(int n, bool c = true) { Sound_PlaySeIndex(g_Sound, n, c, 0, 0x7F, 0x40); }
inline void Ad(int &a, int v) { a += v; }
inline int Low(int v) { int r = 0; bool n = v < 0; if (!n) r = v; return r; }
extern "C" int func_08836AF4(S *s)
{
    int res = 0;
    if (!s->f3E0)
        return res;
    if (func_08856E04(s->f3E0))
        return 1;
    if (s->f3E0->f740 == 3)
        return res;
    switch (s->f428) {
    case 0:
        if (P3C(g_Pad)) {
            if (s->f324 >= 6)
                Se(7);
            else if (func_0884C310() == 1 && !s->f3E0->On()) {
                func_08857E9C(s->f3E0);
                s->f428++;
                return res;
            } else if (!func_0884C310() && !s->f3E0->On())
                Se(7);
        }
        break;
    case 1:
        int r = func_08857F2C(s->f3E0);
        if (r > 0) {
            s->fF0 |= 4;
            func_0884DF74(s);
            return 1;
        }
        if (r < 0)
            s->f428 = 0;
        return res;
    }
    int *c = &s->f324;
    bool ok = false;
    bool top = false;
    int v = 0;
    if (*c >= 6) {
        if (P54(g_Pad) && !s->f3E0->On()) {
            func_08856B94(s->f3E0, 3, 1, 0, 1);
            for (int i = 0; i < 6; i++)
                func_08837088(s, s->f104, &s->f210, i);
            Se(4);
        } else
            ok = 1;
    } else {
        int d = 0;
        if (!s->f3E0->On())
            d = func_08834DC8(s, v, s->f104, *c);
        if (d)
            *c += d;
        else
            ok = 1;
        if (*c >= 6) {
            top = 1;
            func_08856B94(s->f3E0, 2, 1, 0, 1);
        }
    }
    if (ok && func_0890E978(&g_Pad, 0xA) && !s->f3E0->On()) {
        if (*c < 6) {
            if (*c == 0 && ((Iv *)&((Iv *)s)->v[*c])->v[0x41] == 0) {
                if (s->f1FC == *c && ((Iv *)s)->v[0x7F] != -1)
                    Se(5);
            } else
                Se(5);
            if (func_0884B8E0(s->f104[*c])) {
                if (s->f1BC > 0)
                    s->f1BC--;
            }
            v = func_088343BC(s, v, *c);
            Battle *b = Battle_Get();
            if (b)
                Ad(b->f154, -v);
            s->f104[*c] = 0;
            if (s->f1FC == *c)
                ((Iv *)s)->v[0x7F] = -1;
            s->f3E0->Clr(*c);
        }
        *c = *c - 1;
        *c = Low(*c);
        if (*c == 5) {
            func_08856B94(s->f3E0, 2, 1, 1, 1);
            Se(5);
        }
    }
    if (*c >= 6 && top) {
        *c = 6;
        s->f14C = 0;
    }
    return res;
}
