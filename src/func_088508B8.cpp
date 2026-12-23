struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct Act { int f0; char _0[0x92C]; int f930; char _1[0x125C]; int f1B90; };
struct Unit { Act *f0; char p4[0x14]; int f18; char p1C[0x14]; V f30; char p40[0xA4]; int fE4; char pE8[0x105C]; int f1144; char p1148[0x110]; int f1258; char p125C[0x124]; int f1380; char p1384[0xC]; };
struct Ls { Unit *u[4]; Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct H { char pad0[0x74]; int f74; };
struct S { char pad0[0x54]; int f54; bool Has(int m) const { return (f54 & m) != 0; } int f58[4]; int f68[4]; int f78[4]; char pad88[0x10]; int f98[4]; int fA8[4]; int fB8; char padBC[0x10]; int fCC[4]; char padDC[0x18]; Ls fF4; char pad104[0x270]; int f374; char pad378[0x88]; int f400; char pad404[0x34]; int f438; };
struct Bt { char pad0[0x54]; int f54; };
struct Gs { char pad0[0x4]; int f4; };
extern "C" { extern Gs g_GameState; extern Bt *g_Battle; void func_0883CD78(int); void func_0883CDA8(int); H *func_0883CC1C(int); void func_0884AF64(H *, int, bool, bool); void *Mem_New(int); void func_08844AE8(void *, int); void func_08844FB4(Unit *, int, int, int, int, int, int);
void func_0883CC5C(int *, int); void func_0884EBA8(S *); void func_0884D7F4(S *, int, V *); void func_08845964(Unit *); void func_088410B0(Unit *, int); void func_08841114(Unit *, int); void func_08841178(Unit *, int); void func_08827DC8(Act *, int, int); int func_088283DC(Act *, int, int);
int SkillData_Get0E(int); int SkillData_Get12(int); int SkillData_Get10(int); void func_08865C80(Unit *, int, int, int, int, int, int, int, int); void func_088352CC(S *); void func_0884EBB8(S *); int Flag_Get(int); void Flag_Set(int, int); int func_089566C4(int, int); int func_08853F24(S *);
int Chara_GetMaxHp(Act *); int Chara_GetHp(Act *); void func_08826D0C(Act *, int); void func_088271B0(Act *, int); void func_08841760(Unit *, int); void func_08840E80(Unit *); }
struct Un : Unit { Un(int i) { func_08844AE8(this, i); } void *operator new(unsigned n) { return Mem_New(n); } };
inline int Cl6(int v) { int r = 0; bool n = v < 0; if (!n) { r = 6; if (!(r < v)) r = v; } return r; }
inline void Heal(Act *a) { func_08826D0C(a, Chara_GetMaxHp(a)); func_088271B0(a, Chara_GetHp(a)); }
extern "C" int func_088508B8(S *s)
{
    int res = 0; g_GameState.f4 |= 0x40; bool q = s->Has(0x10), p = (s->f54 & 8) != 0; func_0883CD78(0); func_0883CDA8(0); H *h = func_0883CC1C(0); if (h) func_0884AF64(h, s->fB8, q, p);
    unsigned char ok[4]; int snd[2]; V pos[4]; snd[0] = -1; snd[1] = -1; int n = 0;
    for (int i = 0; i < 4; i++) {
        if (s->f58[i] != -1) {
            s->fF4.u[i] = new Un(i);
            int c = s->fCC[i]; ok[i] = c != 0; func_08844FB4(s->fF4.At(i), s->f58[i], s->f68[i] + s->f78[i], c, -1, s->fA8[i], s->f98[i]);
            if (s->f58[i] == 0x11) snd[n++] = 0xAA; else if (s->f58[i] == 0x12) snd[n++] = 0xAB; else if (s->f58[i] == 0x13) snd[n++] = 0xAC; else if (s->f58[i] == 0x14) snd[n++] = 0xAD; else if (s->f58[i] == 0x21) snd[n++] = 0xAE; else if (s->f58[i] == 0x2D) snd[n++] = 0xAF;
        } else s->fF4.u[i] = 0;
    }
    func_0883CC5C(snd, n); func_0884EBA8(s); func_0884D7F4(s, 3, pos);
    H *h2 = func_0883CC1C(0);
    for (int i = 0; i < 4; i++) {
        int has = s->fF4.At(i) != 0; if (has) {
            Unit *u;
            if (h2) { u = s->fF4.At(i); u->f1380 = h2->f74; }
            u = s->fF4.At(i); u->f30 = pos[i];
            func_08845964(s->fF4.At(i));
            if (i == 0 || i == 2) { u = s->fF4.At(i); u->fE4 = 1; func_088410B0(u, 1); }
            else { u = s->fF4.At(i); u->fE4 = 0; func_088410B0(u, 0); }
            if (i == 0) { func_08841114(s->fF4.At(i), 2); if (s->fF4.At(2)) { int a = (int)s->fF4.At(2)->f0; u = s->fF4.At(i); u->f0->f930 = a; } }
            else if (i == 1) { func_08841114(s->fF4.At(i), 3); if (s->fF4.At(3)) { int a = (int)s->fF4.At(3)->f0; u = s->fF4.At(i); u->f0->f930 = a; } }
            if (i == 2) func_08841178(s->fF4.At(i), 0); else if (i == 3) func_08841178(s->fF4.At(i), 1);
            if (!ok[i]) { u = s->fF4.At(i); func_08827DC8(u->f0, 1, 1); }
            if (i == 0) {
                if ((u = s->fF4.At(i), u->f18) == 0x12) {
                    int z = 0;
                    for (int j = 0; j < 6; j++) { u = s->fF4.At(i); int k = func_088283DC(u->f0, j, z); if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x2D) { Unit *a = s->fF4.At(i); if (a->f1144 < 0xA) { a->f1144++; a->f1144 = Cl6(a->f1144); } } }
                } else if ((u = s->fF4.At(i), u->f18) == 0x11) {
                    int z = 0;
                    for (int j = 0; j < 6; j++) { u = s->fF4.At(i); int k = func_088283DC(u->f0, j, z); if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x30) { u = s->fF4.At(i); u->f1258 = SkillData_Get10(k); } }
                }
            }
            if (i == 1) {
                if ((u = s->fF4.At(i), u->f18) == 0x27 || (u = s->fF4.At(i), u->f18) == 0x28) s->f374 = 1;
                if ((u = s->fF4.At(i), u->f0)->f1B90 == 0x55 || (u = s->fF4.At(i), u->f0)->f1B90 == 0x56) func_08865C80(s->fF4.At(i), 0x22, 0xFF, 0, 3, 0, 0, 0, 0);
            }
        }
    }
    func_088352CC(s); func_0884EBB8(s);
    if (Flag_Get(0x14BA)) s->f54 |= 0x1000;
    if (g_Battle->f54 & 0x100000) s->f438 = func_089566C4(0x22C300B, 1);
    if (s->f54 & 0x200) func_08865C80(s->fF4.At(1), 9, 0xFF, 0, 1, 1, 0, 0, 0);
    if (s->f54 & 0x4000) func_08865C80(s->fF4.At(1), 9, 0xFF, 0, 1, 2, 0, 0, 0);
    if (s->f54 & 0x2000) {
        if (s->fF4.At(0)->f18 == 0x11) Flag_Set(0x1F, 1); else if (s->fF4.At(0)->f18 == 0x12) Flag_Set(0x20, 1); else if (s->fF4.At(0)->f18 == 0x13) Flag_Set(0x21, 1); else if (s->fF4.At(0)->f18 == 0x14) Flag_Set(0x22, 1);
        func_0883CD78(3);
    }
    s->f400 = func_08853F24(s);
    if (s->f54 & 8) { for (int i = 0; i < 4; i++) { int has = s->fF4.At(i) != 0; if (has) { Unit *u; u = s->fF4.At(i); Heal(u->f0); } } }
    else if (s->f54 & 0x30000) { if (Flag_Get(0x14B8)) for (int i = 0; i < 4; i++) if (i != 0 && i != 2) { Unit *u = s->fF4.At(i); if (u) { Act *a = u->f0; if (a) Heal(a); } } }
    for (int i = 0; i < 4; i++) { int has = s->fF4.At(i) != 0; if (has) { func_08841760(s->fF4.At(i), 0); func_08840E80(s->fF4.At(i)); } }
    return res;
}
