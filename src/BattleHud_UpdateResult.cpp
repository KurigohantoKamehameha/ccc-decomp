#include "game/layout.h"
#include "game/battle_hud.h"

struct Pad {
    int f[21];
    int pressed9;

    bool Hit() const { return pressed9 == 0; }
};

extern "C" {
extern Pad g_Pad;
extern void *g_Sound;
extern unsigned char g_ResultHasMoney;
void BattleHud_LoadResult(BattleHud *);
bool Layout_IsMotionStop(Layout *);
void Money_Add(int);
bool Save_StepLevelUp(int *, int *);
void BattleHud_CheckNewSkill(BattleHud *);
void BattleHud_EndLevelUp(BattleHud *);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void FadeRect_Update(void *);
void Layout_Update(Layout *);
void CharaAssets_Update(void);
}

inline void Se(int id, bool ch, int vol)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, vol, 0x40);
}

extern "C" void BattleHud_UpdateResult(BattleHud *hud)
{
    if (hud->resultPage == 0) {
        int ok = 0;
        int snd = 0;
        int st = hud->resultState;
        if (st == 0) {
            BattleHud_LoadResult(hud);
            hud->resultState = 1;
        } else if (st == 1) {
            if (!Layout_IsMotionStop(&hud->resultLayout))
                ok = 0;
            else {
                if (hud->resultFrame >= 10) {
                    hud->resultState = 2;
                    if (g_ResultHasMoney) {
                        snd = g_ResultHasMoney;
                        Money_Add(hud->resultMoney);
                    }
                } else
                    ok = 0;
                hud->resultFrame++;
            }
        } else if (st == 2)
            ok = 1;
        else if (st == 3) {
            if (!Layout_IsMotionStop(&hud->resultLayout))
                ok = 0;
            else {
                st = 2;
                hud->resultState = 2;
            }
        }
        if (hud->resultExp <= 0 || hud->resultLevel >= 99)
            ok = 0;
        if (hud->resultState >= 2 && (hud->resultExp <= 0 || hud->resultLevel >= 99))
            hud->resultState = hud->prevLevel == hud->resultLevel ? 4 : 5;
        if (hud->resultState != 0 && hud->resultState != 1 && hud->resultState != 4 && g_Pad.Hit() &&
            hud->resultSkipped == 0 && hud->resultPage != 1 && ok) {
            hud->resultSkipped = 1;
            int moved = 0;
            do {
                if (Save_StepLevelUp(&hud->resultExp, &hud->resultLevel)) {
                    moved = 1;
                    BattleHud_CheckNewSkill(hud);
                }
            } while (hud->resultLevel < 99 && hud->resultExp > 0);
            if (moved)
                BattleHud_EndLevelUp(hud);
            else
                Se(8, true, 0x7F);
            ok = 0;
        }
        int done = 0;
        if (ok) {
            if (Save_StepLevelUp(&hud->resultExp, &hud->resultLevel)) {
                BattleHud_CheckNewSkill(hud);
                BattleHud_EndLevelUp(hud);
            }
            done = 1;
        }
        if (done && hud->resultState >= 2)
            Se(9, true, 0x40);
        if (snd) {
            g_ResultHasMoney = 0;
            Se(0xB, true, 0x40);
        }
    } else if (hud->resultPage == 1) {
        if (Layout_IsMotionStop(&hud->resultLayout))
            hud->resultState = 4;
    }
    FadeRect_Update(hud->resultFade);
    Layout_Update(&hud->resultLayout);
    hud->blinkTimer[0] += 0.05f;
    if (hud->blinkTimer[0] > 1.0f) {
        *(bool *)&hud->blinkOn[0] ^= 1;
        hud->blinkTimer[0] = 0.0f;
    }
    CharaAssets_Update();
    if (hud->supportFlags & 4) {
        if (hud->resultTimer >= 18) {
            Se(0x4C, false, 0x7F);
            hud->supportFlags &= ~4;
            hud->resultTimer = 0;
        } else
            hud->resultTimer++;
    }
}
