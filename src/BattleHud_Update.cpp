#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
struct Chara;

struct BattleView : Battle {
    BattleSide *Ptr(int i)
    {
        BattleSide *s = side;
        return s + i;
    }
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

inline void Se(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

extern "C" void BattleHud_Update(BattleHud *hud)
{
    g_HudMpDrain = 0.0f;
    if (hud->cmdPanelKind != -1) {
        if (Battle_ShowsTurnLimit()) {
            BattleView *b = (BattleView *)Battle_Get();
            if (hud->cmdPanelKind == 3 && hud->cmdLayout.motion == 3 && Layout_IsMotionStop(&hud->cmdLayout) &&
                hud->cmdPanelFlags == 0 && hud->cmdPanelOpen)
                hud->cmdPanelOpen = false;
            if (!(hud->supportFlags & 2)) {
                if (hud->resultTimer >= 13) {
                    Se(0x22, true);
                    hud->resultTimer = 0;
                    hud->supportFlags |= 2;
                } else
                    hud->resultTimer++;
            }
            Layout_Update(&hud->turnLimitLayout);
            int k = b->turn;
            float step;
            if (k == 0)
                step = 0.05f;
            else if (k == 1)
                step = 0.06666667f;
            else
                step = 0.1f;
            hud->blinkTimer[3] += step;
            if (hud->blinkTimer[3] > 1.0f) {
                *(bool *)&hud->blinkOn[3] ^= 1;
                hud->blinkTimer[3] = 0.0f;
            }
        }
        BattleHud_UpdateCmdPanel(hud);
        BattleHud_UpdateLog(hud);
    }
    if (hud->cmdPanelVisible)
        Layout_Update(hud);
    Layout_Update(&hud->helpLayout);
    BattleHud_UpdateDamage(hud);
    BattleHud_UpdateRecovery(hud);
    if (hud->resultVisible)
        BattleHud_UpdateResult(hud);
    BattleHud_UpdateEven(hud);
    hud->blinkTimer[2] += 0.05f;
    if (hud->blinkTimer[2] > 1.0f) {
        *(bool *)&hud->blinkOn[2] ^= 1;
        hud->blinkTimer[2] = 0.0f;
    }
    hud->blinkTimer[4] += 0.2f;
    if (hud->blinkTimer[4] > 1.0f) {
        *(bool *)&hud->blinkOn[4] ^= 1;
        hud->blinkTimer[4] = 0.0f;
    }
    if (hud->supportFlags & 1)
        BattleHud_UpdateSupport(hud);
    BattleView *b = (BattleView *)Battle_Get();
    if (b && b->Ptr(0)->mpUsed > 0 && hud->cmdPanelKind != 3) {
        g_HudMpDrain += (Chara_GetMpPercent((*b->units)->actor)) - BattleUnit_MpPercent(0);
    }
    if (hud->cmdPanelFlags & 2)
        Layout_Update(&hud->l3C0);
    if (hud->logFadeState != -1 && hud->logFadeState == 0) {
        if (++hud->logFadeFrame > 5)
            hud->logFadeState = 1;
    }
    Layout_Update(&hud->l420);
    switch (hud->messageStep) {
    case 0:
        FadeRect_FadeIn(hud->messageFade);
        hud->messageStep++;
        break;
    case 1:
        if (--hud->messageFrames <= 0) {
            hud->messageStep++;
            FadeRect_FadeOut(hud->messageFade);
        }
        break;
    case 2:
        hud->messageStep = -1;
        break;
    }
    FadeRect_Update(hud->messageFade);
    PopupDialog_Update(hud->dialog);
}
