#include "game/battle.h"
#include "game/layout.h"

struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };
union LocalColor { struct { unsigned char r, g, b, a; }; int v; };
struct __attribute__((aligned(16))) P3 { float x, y, z; P3(float a, float b, float c) { x = a; y = b; z = c; } };
struct LocalSurface { P2 pos; char p[0x10]; LocalColor col; char q[0x20]; void Set(LocalColor k) { col.v = k.v; } virtual ~LocalSurface(); virtual void Draw(); };
struct Msg { int frame, side, part, fC; };
struct Hud { void *L60() { return l60; } char p[0x60]; char l60[0x420]; char l480[0x60]; LocalSurface surf[7]; char q[0x10]; Msg msg; };

extern "C" {
LocalColor Layout_GetPartColorNamed(Layout *, const char *);
LocalColor Layout_GetPartColor(Layout *, int);
extern const char s_dmg_no[1], s_help_icon[1], s_damage_pc[1], s_damage_enm[1], s_skl_font_pc[1], s_skl_font_enm[1], s_help_font[1], g_BattleHelpText[1];
extern bool g_BattleHelpVisible;
extern struct Nn { int v; operator int() const { return v; } } g_BattleHelpValue; extern int g_BattleHelpMode, g_BattleHelpImage, g_BattleHelpSide, g_LayoutHidden;
void *TexBank_GetImage(int);
int BattleHud_GetHelpKind(void);
void Digits_Split5(int, int *);
int BattleHud_DrawSprite(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
void Layout_ClearFlags(Layout *, int);
void Layout_SetFlags(Layout *, int);
void Layout_PlayMotion(Layout *, int, int, int);
bool Layout_IsMotionStop(Layout *);
void HudHelp_Clear(Msg *);
int Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, int, P2 *);
int Text_Measure(const char *, int, int);
void Text_DrawFormatted(float, float, float, float, int, int, int, int, int, int, const char *, int, int, int, int, int, int, int, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
}
inline int Digits(int n) { return n >= 10000 ? 5 : n >= 1000 ? 4 : n >= 100 ? 3 : n >= 10 ? 2 : 1; }
extern "C" void BattleHud_DrawHelp(void)
{
    Battle*b = 0;
    b = Battle_Get();
    if (!b)
        return;
    Hud *s = ((Hud *)b->hud);
    if (!s)
        return;
    Layout *l480 = (Layout *)s->l480;
    LocalColor c = Layout_GetPartColorNamed(l480, s_dmg_no);
    P3 at(240.0f, 248.0f, 0.0f);
    Layout *l60;
    const char *nm;
    bool on = g_BattleHelpVisible;
    l60 = (Layout *)s->l60;
    nm = s_help_icon;
    if (g_BattleHelpVisible && !(g_BattleHelpMode & 2) && (g_BattleHelpMode & 8))
    {
        int n = Digits(g_BattleHelpValue);
        TexBank_GetImage(g_BattleHelpImage);
        float w = 19.0f;
        P2 p(at.x - (float)n * w * 0.5f, at.y);
        int d[5];
        bool on[5];
        for (int i = 0; i < 5; i++)
        {
            d[i] = 0;
            on[i] = false;
        }
        int stage = BattleHud_GetHelpKind();
        if (stage == 0 || stage == 6)
            c.a = 255;
        Digits_Split5(g_BattleHelpValue, d);
        for (int i = 0; 5 > i; i++)
        {
            if (i == 0)
            {
                if (d[i] <= 0)
                    continue;
                on[i] = true;
            }
            else
                if (i == 4)
                    on[i] = true;
                else
                {
                    if (!on[i - 1] && d[i] <= 0)
                        continue;
                    on[i] = true;
                }
            BattleHud_DrawSprite(p.x, p.y, 1.0f, 1.0f, 0.0f, c.v, 0, 0, d[i] + 0x1090002, 0, 14, true, true);
            p.x += w;
        }
        if (g_BattleHelpSide == 0)
        {
            LocalColor t = Layout_GetPartColorNamed(l480, s_damage_pc);
            c.r = t.r;
            c.g = t.g;
            c.b = t.b;
            if (stage == 0 || stage == 6)
                c.a = 255;
        }
        else
            if (g_BattleHelpSide == 1)
            {
                LocalColor t = Layout_GetPartColorNamed(l480, s_damage_enm);
                c.r = t.r;
                c.g = t.g;
                c.b = t.b;
                if (stage == 0 || stage == 6)
                    c.a = 255;
            }
        int z = g_BattleHelpSide;
        LocalSurface *f = &s->surf[z];
        f->col.v = c.v;
        s->surf[z].Draw();
    }
    switch (s->msg.frame)
    {
    case 0:
        Layout_ClearFlags(l480, g_LayoutHidden);
        Layout_PlayMotion(l480, 0x11, 1, 0);
        s->msg.frame++;
        break;
    case 1:
        if (Layout_IsMotionStop(l480))
            s->msg.frame++;
        break;
    case 2:
        HudHelp_Clear(&s->msg);
        Layout_SetFlags(l480, g_LayoutHidden);
        break;
    }
    if (s->msg.frame >= 0 && s->msg.fC != 2)
    {
        int part = Layout_FindPart(l480, s->msg.side == 0 ? s_skl_font_pc : s_skl_font_enm);
        P2 p(0.0f, 0.0f);
        Layout_GetPartPos(l480, part, &p);
        if (s->msg.side == 1)
        {
            int tw = Text_Measure(g_BattleHelpText, 15, -1);
            p.x -= (float)tw;
            p.x += 15.0f;
        }
        LocalColor t = Layout_GetPartColor(l480, part);
        Text_DrawFormatted(p.x, p.y, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, g_BattleHelpText, 16, t.v, 0, 0x200000, 0, 14, 0, 0);
    }
    Layout_ShowPartNamed(l60, nm, false);
    if (g_BattleHelpMode & 2)
    {
        int part = Layout_FindPart(l60, s_help_font);
        LocalColor t = Layout_GetPartColor(l60, part);
        int cv = t.v;
        P2 p(0.0f, 0.0f);
        Layout_GetPartPos(l60, part, &p);
        p.y += 8.0f;
        Text_DrawFormatted(p.x, p.y, 1.0f, 1.0f, 15, 15, 4, 2, -1, 0x63, g_BattleHelpText, 16, cv, 0, 0x200000, 0, 14, 0, 0);
        Layout_ShowPartNamed(l60, nm, true);
    }
}
