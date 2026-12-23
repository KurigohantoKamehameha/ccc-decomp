#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
struct Chara;

struct BattleView : Battle {
    BattleSide *Ptr(int i) { BattleSide *s = side; return s + i; }
};

struct S { char p0[8]; int f8; char pC[0x2F4]; Layout l300; char pad360[0x60]; Layout l3C0; Layout l420; Layout l480; char pad4E0[0xD0]; char f5B0[0x30]; char f5E0[0x158]; int f738, f73C, f740; bool f744, f745; char p746[0x86]; bool f7CC, f7CD, f7CE, f7CF, f7D0; char p7D1[3]; float f7D4, f7D8, f7DC, f7E0, f7E4; int f7E8, f7EC; char p7F0[0x4C]; int f83C; char p840[0xC8]; bool f908; char p909[0x1CB]; int fAD4, fAD8, fADC, fAE0; };
extern "C" {
extern float D_08A286A8;
extern void *g_Sound;
int func_0884BFF0(void);
bool Layout_IsMotionStop(void *);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void Layout_Update(void *);
void func_0885BD24(S *);
void func_0885D890(S *);
void func_08858424(S *);
void func_088587E8(S *);
void func_08860B9C(S *);
void func_08858778(S *);
void func_0885F3C8(S *);
float func_0882757C(Actor *);
float BattleUnit_HpPercent(int);
void func_088BAA6C(void *);
void func_088BAA7C(void *);
void func_088BA8B8(void *);
void func_08874300(void *);
}
inline void Se(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" void func_0885A218(S *s)
{
    D_08A286A8 = 0.0f;
    if (s->f740 != -1) {
        if (func_0884BFF0()) {
            BattleView *b = (BattleView *)Battle_Get();
            if (s->f740 == 3 && s->f8 == 3 && Layout_IsMotionStop(s) && s->f83C == 0 && s->f908)
                s->f908 = false;
            if (!(s->f7EC & 2)) {
                if (s->fAE0 >= 13) {
                    Se(0x22, true);
                    s->fAE0 = 0;
                    s->f7EC |= 2;
                } else
                    s->fAE0++;
            }
            Layout_Update(&s->l300);
            int k = b->turn;
            float step;
            if (k == 0)
                step = 0.05f;
            else if (k == 1)
                step = 0.06666667f;
            else
                step = 0.1f;
            s->f7E0 += step;
            if (s->f7E0 > 1.0f) {
                s->f7CF ^= 1;
                s->f7E0 = 0.0f;
            }
        }
        func_0885BD24(s);
        func_0885D890(s);
    }
    if (s->f744)
        Layout_Update(s);
    Layout_Update(&s->l480);
    func_08858424(s);
    func_088587E8(s);
    if (s->f745)
        func_08860B9C(s);
    func_08858778(s);
    s->f7DC += 0.05f;
    if (s->f7DC > 1.0f) {
        s->f7CE ^= 1;
        s->f7DC = 0.0f;
    }
    s->f7E4 += 0.2f;
    if (s->f7E4 > 1.0f) {
        s->f7D0 ^= 1;
        s->f7E4 = 0.0f;
    }
    if (s->f7EC & 1)
        func_0885F3C8(s);
    BattleView *b = (BattleView *)Battle_Get();
    if (b && b->Ptr(0)->f50 > 0 && s->f740 != 3) {
        D_08A286A8 += (func_0882757C((*b->units)->actor)) - BattleUnit_HpPercent(0);
    }
    if (s->f83C & 2)
        Layout_Update(&s->l3C0);
    if (s->fAD8 != -1 && s->fAD8 == 0) {
        if (++s->fAD4 > 5)
            s->fAD8 = 1;
    }
    Layout_Update(&s->l420);
    switch (s->f738) {
    case 0:
        func_088BAA6C(s->f5B0);
        s->f738++;
        break;
    case 1:
        if (--s->f73C <= 0) {
            s->f738++;
            func_088BAA7C(s->f5B0);
        }
        break;
    case 2:
        s->f738 = -1;
        break;
    }
    func_088BA8B8(s->f5B0);
    func_08874300(s->f5E0);
}
