#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/layout_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/sound_funcs.h"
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
void BattleHud_UpdateSupport(BattleHud *);
}

inline void Se(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_Update(BattleHud *hud)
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
        Layout_Update((Layout *)hud);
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
        FadeRect_FadeIn((FadeRect *)hud->messageFade);
        hud->messageStep++;
        break;
    case 1:
        if (--hud->messageFrames <= 0) {
            hud->messageStep++;
            FadeRect_FadeOut((FadeRect *)hud->messageFade);
        }
        break;
    case 2:
        hud->messageStep = -1;
        break;
    }
    FadeRect_Update((Rect *)hud->messageFade);
    PopupDialog_Update((SvtSelect *)hud->dialog);
}
