#include "game/vec.h"
#include "game/layout.h"
#include "game/battle_hud.h"

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    unsigned int v;
};

struct __attribute__((aligned(16))) A2 : Vec2 {};

extern "C" {
extern const int g_BattleLogAlpha[5];
extern const float g_BattleLogScale[5];
extern const char s_act_no_00[1], s_bst_font_pc[1], s_bst_icon_pc[1], s_cmd_pc_01[1], s_cmd_pc_00[1], s_bst_font_enm[1],
    s_bst_icon_enm[1], s_cmd_enm_01[1], s_cmd_enm_00[1];
int Layout_FindPart(void *, const char *);
Color Layout_GetPartColor(void *, int);
void Layout_SetPartScale(void *, int, Vec2 *);
void Layout_SetPartColor(void *, int, Color);
void Layout_SetPart(void *, int, int);
int Battle_IsAutoBattle(void);
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_GetPartPos(void *, int, Vec2 *);
int BattleHud_DrawSprite(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
}

extern "C" void BattleHud_DrawLog(BattleHud *hud)
{
    float ang = 0.0f;
    A2 sc;
    Color c;
    Color c0, c1;
    if (hud->logId != -1) {
        int tex = -1;
        if (hud->logLevel >= 7)
            tex = 0x1F400C3;
        else if (hud->logLevel > 0)
            tex = hud->logLevel + 0x1F4003D;
        int alpha = g_BattleLogAlpha[hud->logFrame];
        float k = g_BattleLogScale[hud->logFrame];
        int p = Layout_FindPart(hud, s_act_no_00);
        if (tex != -1) {
            c = Layout_GetPartColor(hud, p);
            c.a = alpha;
            sc.x = k;
            sc.y = k;
            Layout_SetPartScale(hud, p, &sc);
            Layout_SetPartColor(hud, p, c);
            Layout_SetPart(hud, p, tex);
        } else
            Layout_SetPart(hud, p, 0x1F4003E);
    }
    for (int i = 0; i < 2; i++) {
        Battle_IsAutoBattle();
        int id = hud->logTurns[i].id;
        if (id != -1) {
            int tl = 0, tr = 0;
            if (id == 0) {
                tl = 0x1F40012;
                tr = 0x1F40036;
            } else if (id == 1) {
                tl = 0x1F40013;
                tr = 0x1F40037;
            } else if (id == 2) {
                tl = 0x1F40014;
                tr = 0x1F40038;
            } else if (id == 3) {
                tl = 0x1F40011;
                tr = 0x1F40039;
            } else if (id == 4) {
                tl = 0x1F40005;
                tr = 0x1F4003A;
            }
            A2 p0, p1;
            p0.x = 0.0f;
            p0.y = 0.0f;
            p1.x = 0.0f;
            p1.y = 0.0f;
            int a, b, c, d;
            bool on = true;
            if (i == 0) {
                a = Layout_FindPart(&hud->helpLayout, s_bst_font_pc);
                b = Layout_FindPart(&hud->helpLayout, s_bst_icon_pc);
                c = Layout_FindPart(&hud->helpLayout, s_cmd_pc_01);
                d = Layout_FindPart(&hud->helpLayout, s_cmd_pc_01);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_00, false);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_pc_01, false);
            } else {
                a = Layout_FindPart(&hud->helpLayout, s_bst_font_enm);
                b = Layout_FindPart(&hud->helpLayout, s_bst_icon_enm);
                c = Layout_FindPart(&hud->helpLayout, s_cmd_enm_01);
                d = Layout_FindPart(&hud->helpLayout, s_cmd_enm_01);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_00, false);
                Layout_ShowPartNamed(&hud->helpLayout, s_cmd_enm_01, false);
                on = false;
            }
            Layout_GetPartPos(&hud->helpLayout, a, &p0);
            Layout_GetPartPos(&hud->helpLayout, b, &p1);
            c0 = Layout_GetPartColor(&hud->helpLayout, c);
            c1 = Layout_GetPartColor(&hud->helpLayout, d);
            BattleHud_DrawSprite(p1.x, p1.y, 1.0f, 1.0f, ang, c1.v, 0, 0, tl, 0, 12, 1, true);
            BattleHud_DrawSprite(p0.x, p0.y, 1.0f, 1.0f, ang, c0.v, 0, 0, tr, 0, 12, on, true);
        }
    }
}
