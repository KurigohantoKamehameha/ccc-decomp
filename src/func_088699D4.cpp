#include "game/battle.h"
#include "game/battle_unit.h"
extern "C" { void Flag_Split(unsigned, int *, int *); }
struct Chara;

struct BattleUnitView : BattleUnit {
    int K() const { return kind; }
    bool Has(int i, int j) { int word, bit; Flag_Split(j, &word, &bit); EffectGroup *g = effects; return (g[i].flags[word] & (1 << bit)) != 0; }
    bool Any() const { for (int i = 0; i < 7; i++) for (int j = 0; j < 3; j++) if (effects[i].flags[j]) return true; return false; }
    void Clear(int i, int j) { int word, bit; Flag_Split(j, &word, &bit); effects[i].flags[word] &= ~(1 << bit); effectTurns[i][j] = 0; effectAmounts[i][j] = 0; effectTypes[i][j] = 0; effectIds[i][j] = 0; }
};

extern "C" {
bool func_08866618(BattleUnitView *, int);
int func_0883CD3C(void);
int func_0883CD00(void);
void func_0883CD78(int);
void *func_0883CC1C(int);
void func_0884AE10(void *);
void func_0884E61C(Battle *);
void func_0883CDA8(int);
}
extern "C" int func_088699D4(BattleUnitView *u, int a, int b)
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
                    if (u->kind == 0x13 || u->kind == 0x2D)
                        v = 1;
                    bt->f4C = v;
                    if (u->kind == 0x12 || u->kind == 0x21) {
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
                        if (((BattleUnitView *)u->f4)->Has(0, 0x1B))
                            ((BattleUnitView *)u->f4)->Clear(0, 0x1B);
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
