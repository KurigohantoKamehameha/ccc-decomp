#include "game/vec.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/equip_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/surface_funcs.h"
#include "game/shop_funcs.h"
#include "game/libc_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/layout_globals.h"

struct SurfB {
    char p[0x44];
    virtual ~SurfB();
    virtual void Draw();
};

struct Surf : SurfB {
    char q[8];
};

struct Color {
    int V() const { return *(const int *)this; }

    unsigned char r, g, b, a;

    Color() {}

    Color(int x) { *(int *)this = x; }

    Color(const Color &o) { *(int *)this = *(const int *)&o; }
};

struct Sub {
    int kind, cur, f8, fC, scroll, row;
    char p[0x42];
    unsigned char f5A;
};

struct S {
    char p[0x50];
    char indicator[0x60];
    char fade[0x30];
    char dialog[0x160];
    char layout[0x60];
    char listLayout[0x60];
    Surf a[3], b[2], c[7], d[7], e[7], f[2], g[2];
    char confirmIcon[0x64];
    Sub sub;
    char gap[0xD30 - 0xCC4 - 0x5C];
    char scrollBar[0x9C];
    int helpTab;
};

extern "C" {
extern const char *g_ShopMpNoPart;
extern char g_ShopNumberText[0x40];
extern const char s_fmt_02d_3[1];
bool Layout_ShowPart(void *, int, bool);
void Layout_GetPartPos(void *, int, Vec2A *);
int Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, Vec2A *, Size2 *, char *, int, int, int);
void Layout_Draw(void *);

extern "C" int Layout_FindPart(Layout *layout, const char *name);

void Shop_Draw(void *shopArg)
{
    S *shop = (S *)shopArg;
    Layout *layout = (Layout *)shop->listLayout;
    Layout_ShowPart(layout, 0x55, 0);
    if (!shop->helpTab) {
        int item = 0;
        Sub *sub = &shop->sub;
        if (sub->cur == 1) {
            int idx = sub->scroll + sub->row;
            if (sub->kind == 0) {
                if (sub->f5A == 1) {
                    int t;
                    if (sub->fC == 0)
                        t = Equip_GetSlot0();
                    else
                        t = Equip_GetSlot1();
                    item = t;
                } else {
                    item = (int)Shop_GetEquipAt((Shop *)shop, idx);
                }
            } else if (sub->kind == 1) {
                int n = 0;
                Equip_GetOwned(idx, (const EquipParam **)&item, (int)&n);
            }
            if (Equip_GetSkillName((EquipParam *)item)) {
                Layout_ShowPart(layout, 0x55, 1);
                const char *name = (const char *)Equip_GetSkillData08((EquipParam *)item);
                Vec2A pos;
                pos.x = 0.0f;
                pos.y = 0.0f;
                Vec2A *pp = &pos;
                Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopMpNoPart), pp);
                pos.x -= (*(Size2 *)&g_LayoutTextScale).w * 0.5f;
                pos.y += (*(Size2 *)&g_LayoutTextScale).h * 0.75f;
                Color c;
                Color t(Layout_GetPartColorNamed(layout, g_ShopMpNoPart));
                c = t;
                int v = t.V();
                memset(g_ShopNumberText, 0, 0x40);
                sprintf(g_ShopNumberText, s_fmt_02d_3, name);
                Layout_DrawText(layout, &pos, ((Size2 *)&g_LayoutTextScale), g_ShopNumberText, v, 16, 3);
            }
        }
    }
    Shop_DrawMoney((Shop *)shop);
    Shop_DrawOwnedCount((Shop *)shop);
    Shop_DrawCenteredText((Shop *)shop);
    Shop_DrawDetail((Shop *)shop);
    Shop_DrawTopMenu((Shop *)shop);
    Shop_DrawCategoryMenu((Shop *)shop);
    Shop_DrawItemList((Shop *)shop);
    Shop_DrawEquipList((Shop *)shop);
    Shop_DrawConfirm((Shop *)shop);
    FadeRect_Draw((FadeRect *)shop->fade);
    Layout_Draw(shop->layout);
    Layout_Draw(layout);
    PopupDialog_Draw((PopupDialog *)shop->dialog);
    ScrollBar_Draw((ScrollBar *)shop->scrollBar);
    MenuIndicator_Draw((Layout *)shop->indicator);
    for (int i = 0; i < 3; i++)
        shop->a[i].Draw();
    for (int i = 0; i < 2; i++)
        shop->b[i].Draw();
    for (int i = 0; i < 7; i++) {
        shop->c[i].Draw();
        shop->d[i].Draw();
        shop->e[i].Draw();
    }
    for (int i = 0; i < 2; i++) {
        shop->f[i].Draw();
        shop->g[i].Draw();
    }
    Surface_Draw((Surface *)shop->confirmIcon);
}
}
