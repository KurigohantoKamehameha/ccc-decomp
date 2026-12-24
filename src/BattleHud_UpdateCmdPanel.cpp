#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern int D_08A286AC;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_UpdateCmdPanel(BattleHud *hud)
{
    Battle *b = Battle_Get();
    if (b) {
        if (BattleHud_IsCmdPanelReady(hud)) {
            if (hud->lastActionIdx != b->actionIdx) {
                hud->lastActionIdx = b->actionIdx;
                hud->blinkOn[0] = false;
                hud->blinkTimer[0] = 0.0f;
            }
            hud->blinkTimer[0] += 0.05f;
            if (hud->blinkTimer[0] > 1.0f) {
                *(bool *)&hud->blinkOn[0] ^= 1;
                hud->blinkTimer[0] = 0.0f;
            }
            hud->blinkTimer[1] += 0.05f;
            if (hud->blinkTimer[1] > 1.0f) {
                *(bool *)&hud->blinkOn[1] ^= 1;
                hud->blinkTimer[1] = 0.0f;
            }
            for (int i = 0; i < 6; i++) {
                if (hud->supportMarks[i].on) {
                    if (++hud->supportMarks[i].time > 16)
                        hud->supportMarks[i].on = false;
                }
            }
        } else if (hud->cmdPanelKind == 0 || hud->cmdPanelKind == 1) {
            if (Layout_IsMotionStop((Layout *)hud)) {
                if (hud->cmdPanelFlags & 1) {
                    hud->cmdPanelFlags &= ~1;
                    hud->cmdPanelFlags |= 2;
                    int m = -1;
                    switch (hud->cmdPanelRequest - 1) {
                    case 1:
                        m = 0x12;
                        break;
                    case 2:
                        m = 0x13;
                        break;
                    case 3:
                        m = 0x14;
                        break;
                    }
                    if (m >= 0) {
                        Layout_PlayMotion(&hud->l3C0, m, 1, 0);
                        D_08A286AC = 0;
                    } else
                        hud->cmdPanelFlags = 0;
                } else if (hud->cmdPanelFlags & 2) {
                    if (D_08A286AC == 0x62)
                        Play(0x77, false);
                    if (Layout_IsMotionStop(&hud->l3C0))
                        hud->cmdPanelFlags = 0;
                    D_08A286AC++;
                } else {
                    if (!hud->cmdPanelShown) {
                        hud->cmdPanelShown = true;
                        Battle_PlayTurnVoice(b);
                    }
                    bool ch = false;
                    if (hud->revealIndex < 0) {
                        hud->revealIndex = 0;
                        ch = true;
                    }
                    for (int i = 0; i < hud->foeCmdCount; i++) {
                        bool ok = hud->revealIndex >= i;
                        if (!ok && hud->revealFrames[i - 1] >= 3) {
                            if (hud->revealFrames[i - 1] == 3) {
                                hud->revealIndex++;
                                ch = true;
                            }
                            ok = true;
                        }
                        if (ok) {
                            if (++hud->revealFrames[i] > 16) {
                                hud->revealFrames[i] = 17;
                                if (i == hud->foeCmdCount - 1)
                                    hud->revealing = false;
                            }
                        }
                    }
                    if (ch)
                        Play(0xC, false);
                }
            }
        }
    }
}
