#include "game/pending_list.h"
struct Group { unsigned int flags[3]; };
struct Tab { char p[0x5C]; int r[7]; };
struct Unit;
struct Res { int dmg, f4; Unit *src; int a, b, c, slot, f1C; Res() { dmg = 0; src = 0; f4 = -1; a = b = c = -1; slot = 0; f1C = 0; } };
struct Entry : PendingEntry { Entry() { id = extra = -1; owner = 0; for (int i = 0; i < 2; i++) first[i] = second[i] = third[i] = -1; } };
struct Info { bool Hit() const { return f8; } int Dmg() const { return fC; } bool crit; int f4; bool f8; int fC, f10, f14; float f18, f1C, f20; bool f24; float f28; int f2C, f30; Info() { crit = false; f4 = 0; f8 = false; fC = f10 = 0; f14 = 0; f18 = f1C = f20 = 0.0f; f2C = 0; f24 = true; f28 = -1.0f; f30 = 0; } };
struct Unit { Unit *Foe() const { return foe; } int F1124() const { return f1124; } int F18() const { return f18; } Tab *T() const { return f1138; } void *F0() const { return f0; } void *f0; Unit *foe; char p8[0xC]; int side, f18; char q[0xD0]; Res ec; char q2[0x34]; int f140; char q3[8]; int f14C; char q4[0x30]; Group groups[7]; char q5[0xF50]; int f1124; char q6[0x10]; Tab *f1138; int f113C, f1140; char q7[0x110]; int f1254, f1258; };
extern "C" {
void Flag_Split(unsigned, int *, int *);
int func_088633A8(Unit *, PendingEntry *);
int func_088242E4(int);
float func_08864090(Unit *);
float func_08863A34(Unit *, int);
float func_08863E00(Unit *);
int func_088644DC(Unit *);
int Chara_GetMaxHp(void *);
int func_08826B4C(void *);
void func_08828F88(void *, void *, Info *);
int func_0882678C(int, int, int, bool);
}
inline bool HasAt(Group *g, int i, int j) { int word, bit; Flag_Split(j, &word, &bit); return (g[i].flags[word] & (1 << bit)) != 0; }
inline bool AnyAt(Group *g, int j) { int n = 0; for (int i = 0; i < 7; i++) if (HasAt(g, i, j)) n++; return n > 0; }
inline int Rate(Tab *t, int k) { if (k == 1) return t->r[1]; if (k == 2) return t->r[2]; if (k == 3) return t->r[3]; if (k == 4) return t->r[4]; if (k == 5) return t->r[5]; if (k == 6) return t->r[6]; return t->r[0]; }
inline int Mul(int a, int b, int c, bool d) { return func_0882678C(a, b, c, d); }
extern "C" void func_08864F68(Unit *s, int unused, unsigned char flag, int slot, int kind)
{
    Entry e;
    Res r;
    if (!func_088633A8(s, &e)) {
        s->ec = r;
        return;
    }
    r.src = s;
    Unit *foe = s->Foe();
    if (!foe) {
        s->ec = r;
        return;
    }
    Info info;
    info.f4 = func_088242E4(s->F1124());
    info.f14 = flag != 0;
    if (AnyAt(foe->groups, 0x18))
        info.crit = true;
    info.f20 = func_08864090(s);
    info.f18 = func_08863A34(s, slot);
    info.f1C = func_08863E00(foe);
    info.f2C = func_088644DC(foe);
    if (s->F18() == 0x6F) {
        int m = Chara_GetMaxHp(s->f0);
        int lost = m - func_08826B4C(s->f0);
        info.f28 = ((float)info.f4 + (float)(info.f4 * lost) / (float)m) / 100.0f;
    }
    func_08828F88(s->f0, foe->f0, &info);
    bool hit = info.f8;
    int dmg = info.fC;
    int f4 = 4;
    if (flag)
        f4 = -1;
    Tab *TValue = s->T();
    if (hit) {
        s->f1140 |= 0x40;
        r.a = e.first[1];
        r.b = e.second[1];
        r.c = e.third[1];
        s->f1254 |= 4;
    } else {
        r.a = e.first[0];
        r.b = e.second[0];
        r.c = e.third[0];
    }
    if (flag)
        s->f1254 |= 1;
    int rate = Rate(TValue, kind);
    int add = 0;
    if (kind >= 2 && s->f1258 > 0)
        add = s->f1258;
    int z = add;
    dmg = (int)((float)dmg * ((float)(z + rate) / 100.0f));
    if (s->f140 & 0x10) {
        int who = 1;
        if (s->side == 0)
            who = 0;
        dmg = Mul(dmg, who, s->f14C, false);
    }
    r.dmg = dmg;
    r.f4 = f4;
    r.slot = slot;
    r.f1C = flag ? 0 : e.extra;
    s->ec = r;
}
