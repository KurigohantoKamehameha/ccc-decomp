#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"

struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };
union LocalColor { struct { unsigned char r, g, b, a; }; int v; };
extern "C" int func_08854B0C(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
struct Rect { float x, y, w, h; };

extern "C" {
extern const char D_089B1854[1], D_089B1860[1], D_089B186C[1], D_089B1878[1];
extern const int D_089B182C[10];
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_SetPartNamed(void *, const char *, int);
bool func_0884BFF0(void);
void Layout_Draw(void *);
void func_0885C038(BattleHud *);
void func_0885DC4C(BattleHud *);
void func_08860F5C(BattleHud *);
void func_08858D4C(BattleHud *);
extern int g_LayoutHidden;
void Layout_SetFlags(void *, int);
void func_08858138(BattleHud *);
void func_088585DC(BattleHud *);
void func_088589BC(BattleHud *);
void func_088587C0(BattleHud *);
void func_08859388(void);
void func_0885FFC0(BattleHud *);
void FadeRect_SetRect(void *, Rect *);
void FadeRect_Draw(void *);
extern P2 g_LayoutTextScale;
int Text_Measure(const char *, int, int);
void Layout_DrawText(void *, P2 *, P2 *, const char *, int, int, int);
void PopupDialog_Draw(void *);
}
extern "C" void func_0885A5BC(BattleHud *s)
{
    Battle *b = Battle_Get();
    if (b && !b->f48)
        return;
    if (s->fADC) {
        if (b->fBC > 0) {
            int n = b->fBC - b->turn;
            if (n >= 10)
                n = 9;
            else if (n < 0)
                n = 0;
            Layout_ShowPartNamed(s, D_089B1854, true);
            Layout_SetPartNamed(s, D_089B1854, D_089B182C[n]);
            Layout_ShowPartNamed(s, D_089B1860, false);
            Layout_ShowPartNamed(s, D_089B186C, false);
            Layout_SetPartNamed(s, D_089B1878, 0x1F400C0);
        } else {
            Layout_ShowPartNamed(s, D_089B1854, false);
            Layout_ShowPartNamed(s, D_089B1860, true);
            Layout_ShowPartNamed(s, D_089B186C, true);
            int n = b->turn + 1;
            if (n >= 100)
                n = 99;
            int hi = n / 10;
            n = n % 10;
            Layout_SetPartNamed(s, D_089B186C, D_089B182C[hi]);
            Layout_SetPartNamed(s, D_089B1860, D_089B182C[n]);
            Layout_SetPartNamed(s, D_089B1878, 0x1F400BF);
        }
    } else {
        Layout_ShowPartNamed(s, D_089B1854, true);
        Layout_ShowPartNamed(s, D_089B1860, false);
        Layout_ShowPartNamed(s, D_089B186C, false);
        Layout_SetPartNamed(s, D_089B1878, 0x1F400BE);
    }
    int vis = 1;
    if (s->f740 == -1)
        vis = 0;
    else {
        if (func_0884BFF0() && s->f83C == 0)
            Layout_Draw(&s->l300);
        func_0885C038(s);
        func_0885DC4C(s);
    }
    if (s->f745)
        func_08860F5C(s);
    else {
        if (s->fAD8 != -1) {
            int al = 255;
            if (s->fAD8 == 0) {
                al = ((s->fAD4 - 1) * s->fAD4 / 2) * 255 / 15;
            }
            unsigned int col = (al << 24) | 0xFFFFFF;
            P2 at(145.0f, 256.0f);
            P2 dum;
            func_08854B0C(at.x, at.y, 1.0f, 1.0f, 0.0f, col, 0, 0, 0x1F400A4, 0, 12, true, true);
            func_08858D4C(s);
            Layout_SetFlags(&s->l480, g_LayoutHidden);
        }
        if (vis)
            func_08858138(s);
        if (s->f744)
            Layout_Draw(s);
        func_088585DC(s);
        func_088589BC(s);
        func_088587C0(s);
        if (s->f814)
            func_08859388();
        if (s->f7EC & 1)
            func_0885FFC0(s);
        if (s->f83C & 2)
            Layout_Draw(&s->l3C0);
        Layout_Draw(&s->l420);
        Layout_Draw(&s->l480);
        if (s->f738 >= 0) {
            Rect r;
            r.x = 0.0f;
            r.y = 240.0f;
            r.w = 480.0f;
            r.h = 272.0f;
            FadeRect_SetRect(s->f5B0, &r);
            FadeRect_Draw(s->f5B0);
            P2 pos(240.0f, (r.y + r.h) * 0.5f);
            const char *text = s->f730;
            int w = Text_Measure(text, (int)g_LayoutTextScale.x, -1);
            pos.x -= (float)(w >> 1);
            Layout_DrawText(&s->l480, &pos, &g_LayoutTextScale, text, -1, 0, 3);
        }
        PopupDialog_Draw(s->f5E0);
    }
}
