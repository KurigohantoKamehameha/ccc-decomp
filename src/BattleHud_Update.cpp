#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
struct Chara;

struct BattleView : Battle {
    BattleSide *Ptr(int i) { BattleSide *s = side; return s + i; }
};

extern "C" {
extern float g_HudMpDrain;
extern void *g_Sound;
int Battle_ShowsTurnLimit(void);
bool Layout_IsMotionStop(void *);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void Layout_Update(void *);
void BattleHud_UpdateCmdPanel(BattleHud *);
void BattleHud_UpdateLog(BattleHud *);
void BattleHud_UpdateDamage(BattleHud *);
void BattleHud_UpdateRecovery(BattleHud *);
void BattleHud_UpdateResult(BattleHud *);
void BattleHud_UpdateEven(BattleHud *);
void BattleHud_UpdateSupport(BattleHud *);
float Chara_GetMpPercent(Actor *);
float BattleUnit_MpPercent(int);
void FadeRect_FadeIn(void *);
void FadeRect_FadeOut(void *);
void FadeRect_Update(void *);
void PopupDialog_Update(void *);
}
inline void Se(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" void BattleHud_Update(BattleHud *s)
{
    g_HudMpDrain = 0.0f;
    if (s->f740 != -1) {
        if (Battle_ShowsTurnLimit()) {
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
        BattleHud_UpdateCmdPanel(s);
        BattleHud_UpdateLog(s);
    }
    if (s->f744)
        Layout_Update(s);
    Layout_Update(&s->l480);
    BattleHud_UpdateDamage(s);
    BattleHud_UpdateRecovery(s);
    if (s->f745)
        BattleHud_UpdateResult(s);
    BattleHud_UpdateEven(s);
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
        BattleHud_UpdateSupport(s);
    BattleView *b = (BattleView *)Battle_Get();
    if (b && b->Ptr(0)->f50 > 0 && s->f740 != 3) {
        g_HudMpDrain += (Chara_GetMpPercent((*b->units)->actor)) - BattleUnit_MpPercent(0);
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
    PopupDialog_Update(s->f5E0);
}
