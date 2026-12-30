#include "game/hud_help.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/battle_hud_funcs.h"
#include "game/hud_help_funcs.h"
#include "game/digits_funcs.h"
#include "game/battle_funcs.h"
#include "game/text_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/battle_hud_globals.h"
#include "game/layout_globals.h"

struct LocalSurface {
    Pos2 pos;
    char p[0x10];
    LayoutColor col;
    char q[0x20];

    void Set(LayoutColor k) { col.word = k.word; }

    virtual ~LocalSurface();
    virtual void Draw();
};

struct Hud {
    void *L60() { return l60; }

    char p[0x60];
    char l60[0x420];
    char l480[0x60];
    LocalSurface surf[7];
    char q[0x10];
    HudHelp msg;
};

extern "C" {
extern const char s_dmg_no[1], s_help_icon[1], s_damage_pc[1], s_damage_enm[1], s_skl_font_pc[1], s_skl_font_enm[1],
    s_help_font[1];

extern struct Nn {
    int v;

    operator int() const { return v; }
} g_BattleHelpValue;
}

inline int Digits(int n)
{
    return n >= 10000 ? 5 : n >= 1000 ? 4 : n >= 100 ? 3 : n >= 10 ? 2 : 1;
}

void BattleHud_DrawHelp(void)
{
    Battle *battle = 0;
    battle = Battle_Get();
    if (!battle)
        return;
    Hud *hud = ((Hud *)battle->hud);
    if (!hud)
        return;
    Layout *l480 = (Layout *)hud->l480;
    LayoutColor c = Layout_GetPartColorNamed(l480, s_dmg_no);
    Pos3 at(240.0f, 248.0f, 0.0f);
    Layout *l60;
    const char *nm;
    bool on = g_BattleHelpVisible;
    l60 = (Layout *)hud->l60;
    nm = s_help_icon;
    if (g_BattleHelpVisible && !(g_BattleHelpMode & 2) && (g_BattleHelpMode & 8)) {
        int n = Digits(g_BattleHelpValue);
        TexBank_GetImage(g_BattleHelpImage);
        float w = 19.0f;
        Pos2 p(at.x - (float)n * w * 0.5f, at.y);
        int d[5];
        bool on[5];
        for (int i = 0; i < 5; i++) {
            d[i] = 0;
            on[i] = false;
        }
        int stage = BattleHud_GetHelpKind();
        if (stage == 0 || stage == 6)
            c.a = 255;
        Digits_Split5(g_BattleHelpValue, d);
        for (int i = 0; 5 > i; i++) {
            if (i == 0) {
                if (d[i] <= 0)
                    continue;
                on[i] = true;
            } else if (i == 4)
                on[i] = true;
            else {
                if (!on[i - 1] && d[i] <= 0)
                    continue;
                on[i] = true;
            }
            BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.word, 0, 0, d[i] + 0x1090002, 0, 14, true, true);
            p.x += w;
        }
        if (g_BattleHelpSide == 0) {
            LayoutColor t = Layout_GetPartColorNamed(l480, s_damage_pc);
            c.r = t.r;
            c.g = t.g;
            c.b = t.b;
            if (stage == 0 || stage == 6)
                c.a = 255;
        } else if (g_BattleHelpSide == 1) {
            LayoutColor t = Layout_GetPartColorNamed(l480, s_damage_enm);
            c.r = t.r;
            c.g = t.g;
            c.b = t.b;
            if (stage == 0 || stage == 6)
                c.a = 255;
        }
        int z = g_BattleHelpSide;
        LocalSurface *surface = &hud->surf[z];
        surface->col.word = c.word;
        hud->surf[z].Draw();
    }
    switch (hud->msg.frame) {
    case 0:
        Layout_ClearFlags(l480, g_LayoutHidden);
        Layout_PlayMotion(l480, 0x11, 1, 0);
        hud->msg.frame++;
        break;
    case 1:
        if (Layout_IsMotionStop(l480))
            hud->msg.frame++;
        break;
    case 2:
        HudHelp_Clear((HudHelp *)&hud->msg);
        Layout_SetFlags(l480, g_LayoutHidden);
        break;
    }
    if (hud->msg.frame >= 0 && hud->msg.kind != 2) {
        int part = Layout_FindPart(l480, (const char *)(int)(hud->msg.side == 0 ? s_skl_font_pc : s_skl_font_enm));
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(l480, part, (Vec2 *)&p);
        if (hud->msg.side == 1) {
            int tw = Text_Measure(g_BattleHelpText, 15, -1);
            p.x -= (float)tw;
            p.x += 15.0f;
        }
        LayoutColor t = Layout_GetPartColor(l480, part);
        Text_DrawFormatted(
            p.x, p.y, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, g_BattleHelpText, 16, t.word, 0, 0x200000, 0, 14, 0, 0);
    }
    Layout_ShowPartNamed(l60, nm, false);
    if (g_BattleHelpMode & 2) {
        int part = Layout_FindPart(l60, s_help_font);
        LayoutColor t = Layout_GetPartColor(l60, part);
        int cv = t.word;
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(l60, part, (Vec2 *)&p);
        p.y += 8.0f;
        Text_DrawFormatted(
            p.x, p.y, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, g_BattleHelpText, 16, cv, 0, 0x200000, 0, 14, 0, 0);
        Layout_ShowPartNamed(l60, nm, true);
    }
}
