#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
struct Chara;

struct BattleView : Battle {
    BattleSide *Ptr(int i) { BattleSide *s = side; return s + i; }
};

extern "C" {
extern float D_08A286A8;
extern void *g_Sound;
int func_0884BFF0(void);
bool Layout_IsMotionStop(void *);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void Layout_Update(void *);
void func_0885BD24(BattleHud *);
void func_0885D890(BattleHud *);
void func_08858424(BattleHud *);
void func_088587E8(BattleHud *);
void func_08860B9C(BattleHud *);
void func_08858778(BattleHud *);
void func_0885F3C8(BattleHud *);
float Chara_GetMpPercent(Actor *);
float BattleUnit_MpPercent(int);
void FadeRect_FadeIn(void *);
void FadeRect_FadeOut(void *);
void FadeRect_Update(void *);
void func_08874300(void *);
}
inline void Se(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" void func_0885A218(BattleHud *s)
{
    D_08A286A8 = 0.0f;
    if (s->f740 != -1) {
        if (func_0884BFF0()) {
            BattleView *b = (BattleView *)Battle_Get();
            if (s->f740 == 3 && s->l0.motion == 3 && Layout_IsMotionStop(&s->l0) && s->f83C == 0 && s->f908)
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
            s->f7D4[3] += step;
            if (s->f7D4[3] > 1.0f) {
                *(bool *)&s->f7CC[3] ^= 1;
                s->f7D4[3] = 0.0f;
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
    s->f7D4[2] += 0.05f;
    if (s->f7D4[2] > 1.0f) {
        *(bool *)&s->f7CC[2] ^= 1;
        s->f7D4[2] = 0.0f;
    }
    s->f7D4[4] += 0.2f;
    if (s->f7D4[4] > 1.0f) {
        *(bool *)&s->f7CC[4] ^= 1;
        s->f7D4[4] = 0.0f;
    }
    if (s->f7EC & 1)
        func_0885F3C8(s);
    BattleView *b = (BattleView *)Battle_Get();
    if (b && b->Ptr(0)->f50 > 0 && s->f740 != 3) {
        D_08A286A8 += (Chara_GetMpPercent((*b->units)->actor)) - BattleUnit_MpPercent(0);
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
        FadeRect_FadeIn(s->f5B0);
        s->f738++;
        break;
    case 1:
        if (--s->f73C <= 0) {
            s->f738++;
            FadeRect_FadeOut(s->f5B0);
        }
        break;
    case 2:
        s->f738 = -1;
        break;
    }
    FadeRect_Update(s->f5B0);
    func_08874300(s->f5E0);
}
