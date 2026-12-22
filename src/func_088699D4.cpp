extern "C" { void Flag_Split(unsigned, int *, int *); }
struct Group { unsigned int flags[3]; };
struct Chara;
struct Unit { Chara *f0; Unit *f4; char p8[0xC]; int side; int f18; char p1C[0x164]; Group groups[7]; int a1D4[7][35], a5A8[7][35], a97C[7][35], aD50[7][35]; char p1124[0x20]; int f1144; char p1148[0x21C]; bool f1364; int f1368, f136C, f1370;
    int K() const { return f18; }
    bool Has(int i, int j) { int word, bit; Flag_Split(j, &word, &bit); Group *g = groups; return (g[i].flags[word] & (1 << bit)) != 0; }
    bool Any() const { for (int i = 0; i < 7; i++) for (int j = 0; j < 3; j++) if (groups[i].flags[j]) return true; return false; }
    void Clear(int i, int j) { int word, bit; Flag_Split(j, &word, &bit); groups[i].flags[word] &= ~(1 << bit); aD50[i][j] = 0; a97C[i][j] = 0; a5A8[i][j] = 0; a1D4[i][j] = 0; }
};
struct Battle { char p[0x4C]; int f4C; char q[0x2F8]; int f348; };
extern "C" {
Battle *Battle_Get(void);
bool func_08866618(Unit *, int);
int func_0883CD3C(void);
int func_0883CD00(void);
void func_0883CD78(int);
void *func_0883CC1C(int);
void func_0884AE10(void *);
void func_0884E61C(Battle *);
void func_0883CDA8(int);
}
extern "C" int func_088699D4(Unit *u, int a, int b)
{
    if (func_08866618(u, b)) {
        Battle *bt = Battle_Get();
        if (bt) {
            int cur = func_0883CD3C();
            int k = a;
            if (a == -1)
                k = cur;
            int kk = k;
            int old = func_0883CD00();
            func_0883CD78(kk);
            if (func_0883CD00() != 3) {
                if ((k == 1 || k == 2) && a != -1) {
                    int v = 3;
                    if (u->f18 == 0x13 || u->f18 == 0x2D)
                        v = 1;
                    bt->f4C = v;
                    if (u->f18 == 0x12 || u->f18 == 0x21) {
                        u->f1144 = 10;
                        if (u->K() == 0x21 && u->side == 1) {
                            Battle *q = Battle_Get();
                            if (q)
                                q->f348 |= 8;
                        }
                    }
                    if (u->Has(0, 0x19))
                        u->Clear(0, 0x19);
                    if (u->f4) {
                        if (u->f4->f1144 >= 10) {
                            u->f4->f1144 = 0;
                            if (u->side == 0) {
                                Battle *q = Battle_Get();
                                if (q)
                                    q->f348 |= 0x10;
                            }
                        }
                        if (u->f4->Has(0, 0x1B))
                            u->f4->Clear(0, 0x1B);
                    }
                }
                void *p = func_0883CC1C(kk);
                if (p)
                    func_0884AE10(p);
                func_0884E61C(bt);
                if (a != -1) {
                    if (u->side == 0 && k == 1)
                        func_0883CDA8(0);
                    else if (u->side == 1 && k == 2)
                        func_0883CDA8(0);
                }
            } else
                func_0883CDA8(old);
        }
    }
    return 0;
}
