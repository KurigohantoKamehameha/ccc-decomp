extern "C" {
struct __attribute__((aligned(16))) Pt { float x, y; };
struct Info { char pad0[0x14]; int f14; };
struct Unit { char pad0[0x4]; Info* f4; char pad8[0x14]; };
struct Battle { char pad0[0xF4]; Unit* units[4]; };
struct Layout { char p0[0x40]; Pt f40; char p50[0x10]; void Pos(Pt p) { f40 = p; } void PosR(const Pt &p) { f40 = p; } void PosP(const Pt *p) { f40 = *p; } };
struct Marker { unsigned char f0; char pad1[0x3]; int f4; int f8; int fC; int f10; char pad14[0x4]; int f18; int f1C; };
struct S { char pad0[0xC0]; Layout l[2]; char pad180[0x5CC]; Marker m[2]; char pad78C[0x74]; };
extern char D_089B170C[1];
Battle *Battle_Get(void);
void Layout_PlayMotion(Layout *, char *, int, char *);
int sprintf(char *, const char *, ...);
Pt func_0885796C(S *, Marker *);
void func_088560B4(Layout *, int, int);
void Layout_ShowPart(Layout *, int, void *);
void func_088561FC(Layout *, unsigned int);
inline Unit *At(Unit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
void func_088570F4(S *s, int idx, int value, int x, int y, int z, unsigned int flags)
{
    Battle *b = 0;
    b = Battle_Get();
    if (b) {
        bool show = value >= 0;
        int zn = Clamp(value, 0, 99999);
        int one = 1;
        bool side = idx != 0 && idx != 2;
        Layout *l = s->l + side;
        Layout_PlayMotion(l, 0, 1, 0);
        s->m[side].f0 = one;
        Unit *u = At(b->units, idx);
        s->m[side].f4 = u->f4->f14;
        s->m[side].f8 = x;
        s->m[side].fC = y;
        s->m[side].f10 = z;
        s->m[side].f18 = zn;
        char buf[0x24];
        s->m[side].f1C = sprintf(buf, D_089B170C, zn);
        Pt q = func_0885796C(s, side + s->m);
        l->f40 = q;
        if (show) {
            int c = 0x1090002;
            if (flags & 0x20000)
                c = 0x1090021;
            func_088560B4(l, zn, c);
        } else {
            for (int i = 0; i < 5; ++i)
                Layout_ShowPart(l, 4 - i, 0);
        }
        flags &= ~0x20000;
        func_088561FC(l, flags);
    }
}
}
