#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"

struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };
union LocalColor { struct { unsigned char r, g, b, a; }; int v; };
extern "C" int BattleHud_DrawSprite(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
struct Rect { float x, y, w, h; };

extern "C" {
extern const char s_act_no_00[1], s_turn_no_00[1], s_turn_no_01[1], s_turn_name[1];
extern const int g_BattleHudDigitImages[10];
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_SetPartNamed(void *, const char *, int);
bool Battle_ShowsTurnLimit(void);
void Layout_Draw(void *);
void BattleHud_DrawCmdPanel(BattleHud *);
void BattleHud_DrawLog(BattleHud *);
void BattleHud_DrawResult(BattleHud *);
void BattleHud_HideLogParts(BattleHud *);
extern int g_LayoutHidden;
void Layout_SetFlags(void *, int);
void BattleHud_DrawUnitPanels(BattleHud *);
void BattleHud_DrawDamage(BattleHud *);
void BattleHud_DrawRecovery(BattleHud *);
void BattleHud_DrawEven(BattleHud *);
void BattleHud_DrawHelp(void);
void BattleHud_DrawSupport(BattleHud *);
void FadeRect_SetRect(void *, Rect *);
void FadeRect_Draw(void *);
extern P2 g_LayoutTextScale;
int Text_Measure(const char *, int, int);
void Layout_DrawText(void *, P2 *, P2 *, const char *, int, int, int);
void PopupDialog_Draw(void *);
}
extern "C" void BattleHud_Draw(BattleHud *hud)
{
    Battle *b = Battle_Get();
    if (b && !b->active)
        return;
    if (hud->turnCountVisible) {
        if (b->turnLimit > 0) {
            int n = b->turnLimit - b->turn;
            if (n >= 10)
                n = 9;
            else if (n < 0)
                n = 0;
            Layout_ShowPartNamed(hud, s_act_no_00, true);
            Layout_SetPartNamed(hud, s_act_no_00, g_BattleHudDigitImages[n]);
            Layout_ShowPartNamed(hud, s_turn_no_00, false);
            Layout_ShowPartNamed(hud, s_turn_no_01, false);
            Layout_SetPartNamed(hud, s_turn_name, 0x1F400C0);
        } else {
            Layout_ShowPartNamed(hud, s_act_no_00, false);
            Layout_ShowPartNamed(hud, s_turn_no_00, true);
            Layout_ShowPartNamed(hud, s_turn_no_01, true);
            int n = b->turn + 1;
            if (n >= 100)
                n = 99;
            int hi = n / 10;
            n = n % 10;
            Layout_SetPartNamed(hud, s_turn_no_01, g_BattleHudDigitImages[hi]);
            Layout_SetPartNamed(hud, s_turn_no_00, g_BattleHudDigitImages[n]);
            Layout_SetPartNamed(hud, s_turn_name, 0x1F400BF);
        }
    } else {
        Layout_ShowPartNamed(hud, s_act_no_00, true);
        Layout_ShowPartNamed(hud, s_turn_no_00, false);
        Layout_ShowPartNamed(hud, s_turn_no_01, false);
        Layout_SetPartNamed(hud, s_turn_name, 0x1F400BE);
    }
    int vis = 1;
    if (hud->cmdPanelKind == -1)
        vis = 0;
    else {
        if (Battle_ShowsTurnLimit() && hud->cmdPanelFlags == 0)
            Layout_Draw(&hud->turnLimitLayout);
        BattleHud_DrawCmdPanel(hud);
        BattleHud_DrawLog(hud);
    }
    if (hud->resultVisible)
        BattleHud_DrawResult(hud);
    else {
        if (hud->logFadeState != -1) {
            int al = 255;
            if (hud->logFadeState == 0) {
                al = ((hud->logFadeFrame - 1) * hud->logFadeFrame / 2) * 255 / 15;
            }
            unsigned int col = (al << 24) | 0xFFFFFF;
            P2 at(145.0f, 256.0f);
            P2 dum;
            BattleHud_DrawSprite(at.x, at.y, 1.0f, 1.0f, 0.0f, col, 0, 0, 0x1F400A4, 0, 12, true, true);
            BattleHud_HideLogParts(hud);
            Layout_SetFlags(&hud->helpLayout, g_LayoutHidden);
        }
        if (vis)
            BattleHud_DrawUnitPanels(hud);
        if (hud->cmdPanelVisible)
            Layout_Draw(hud);
        BattleHud_DrawDamage(hud);
        BattleHud_DrawRecovery(hud);
        BattleHud_DrawEven(hud);
        if (hud->helpVisible)
            BattleHud_DrawHelp();
        if (hud->supportFlags & 1)
            BattleHud_DrawSupport(hud);
        if (hud->cmdPanelFlags & 2)
            Layout_Draw(&hud->l3C0);
        Layout_Draw(&hud->l420);
        Layout_Draw(&hud->helpLayout);
        if (hud->messageStep >= 0) {
            Rect r;
            r.x = 0.0f;
            r.y = 240.0f;
            r.w = 480.0f;
            r.h = 272.0f;
            FadeRect_SetRect(hud->messageFade, &r);
            FadeRect_Draw(hud->messageFade);
            P2 pos(240.0f, (r.y + r.h) * 0.5f);
            const char *text = hud->message;
            int w = Text_Measure(text, (int)g_LayoutTextScale.x, -1);
            pos.x -= (float)(w >> 1);
            Layout_DrawText(&hud->helpLayout, &pos, &g_LayoutTextScale, text, -1, 0, 3);
        }
        PopupDialog_Draw(hud->dialog);
    }
}
