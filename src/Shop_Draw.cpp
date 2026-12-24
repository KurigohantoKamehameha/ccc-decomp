#include "game/vec.h"
#include "game/layout.h"

struct SurfB { char p[0x44]; virtual ~SurfB(); virtual void Draw(); };
struct Surf : SurfB { char q[8]; };
struct Color { int V() const { return *(const int *)this; } unsigned char r, g, b, a; Color() {} Color(int x) { *(int *)this = x; } Color(const Color &o) { *(int *)this = *(const int *)&o; } };
struct Size { float w, h; };
struct Sub { int kind, cur, f8, fC, f10, f14; char p[0x42]; unsigned char f5A; };
struct S { char p[0x50]; char f50[0x60]; char fB0[0x30]; char fE0[0x160]; char f240[0x60]; char f2A0[0x60]; Surf a[3], b[2], c[7], d[7], e[7], f[2], g[2]; char fC60[0x64]; Sub sub; char gap[0xD30 - 0xCC4 - 0x5C]; char fD30[0x9C]; int fDCC; };
extern "C" {
extern const char *g_ShopMpNoPart; extern Size g_LayoutTextScale; extern char g_ShopNumberText[0x40]; extern const char s_fmt_02d_3[1];
void Layout_ShowPart(void *, int, int); int Equip_GetSlot0(void); int Equip_GetSlot1(void); int Shop_GetEquipAt(S *, int); void Equip_GetOwned(int, int *, int *); int Equip_GetSkillName(int); const char *Equip_GetSkillData08(int);
int Layout_FindPart(void *, const char *); void Layout_GetPartPos(void *, int, Vec2A *); int Layout_GetPartColorNamed(void *, const char *); void *memset(void *, int, unsigned); int sprintf(char *, const char *, ...); void Layout_DrawText(void *, Vec2A *, Size *, char *, int, int, int);
void Shop_DrawMoney(S *); void Shop_DrawOwnedCount(S *); void Shop_DrawCenteredText(S *); void Shop_DrawDetail(S *); void Shop_DrawTopMenu(S *); void Shop_DrawCategoryMenu(S *); void Shop_DrawItemList(S *); void Shop_DrawEquipList(S *); void Shop_DrawConfirm(S *);
void FadeRect_Draw(void *); void Layout_Draw(void *); void PopupDialog_Draw(void *); void ScrollBar_Draw(void *); void MenuIndicator_Draw(void *); void Surface_Draw(void *);
void Shop_Draw(S *s)
{
    Layout *l = (Layout *)s->f2A0;
    Layout_ShowPart(l, 0x55, 0);
    if (!s->fDCC) {
        int item = 0;
        Sub *q = &s->sub;
        if (q->cur == 1) {
            int idx = q->f10 + q->f14;
            if (q->kind == 0) {
                if (q->f5A == 1) {
                    int t;
                    if (q->fC == 0)
                        t = Equip_GetSlot0();
                    else
                        t = Equip_GetSlot1();
                    item = t;
                } else {
                    item = Shop_GetEquipAt(s, idx);
                }
            } else if (q->kind == 1) {
                int n = 0;
                Equip_GetOwned(idx, &item, &n);
            }
            if (Equip_GetSkillName(item)) {
                Layout_ShowPart(l, 0x55, 1);
                const char *name = Equip_GetSkillData08(item);
                Vec2A pos;
                pos.x = 0.0f;
                pos.y = 0.0f;
                Vec2A *pp = &pos;
                Layout_GetPartPos(l, Layout_FindPart(l, g_ShopMpNoPart), pp);
                pos.x -= g_LayoutTextScale.w * 0.5f;
                pos.y += g_LayoutTextScale.h * 0.75f;
                Color c;
                Color t(Layout_GetPartColorNamed(l, g_ShopMpNoPart));
                c = t;
                int v = t.V();
                memset(g_ShopNumberText, 0, 0x40);
                sprintf(g_ShopNumberText, s_fmt_02d_3, name);
                Layout_DrawText(l, &pos, &g_LayoutTextScale, g_ShopNumberText, v, 16, 3);
            }
        }
    }
    Shop_DrawMoney(s);
    Shop_DrawOwnedCount(s);
    Shop_DrawCenteredText(s);
    Shop_DrawDetail(s);
    Shop_DrawTopMenu(s);
    Shop_DrawCategoryMenu(s);
    Shop_DrawItemList(s);
    Shop_DrawEquipList(s);
    Shop_DrawConfirm(s);
    FadeRect_Draw(s->fB0);
    Layout_Draw(s->f240);
    Layout_Draw(l);
    PopupDialog_Draw(s->fE0);
    ScrollBar_Draw(s->fD30);
    MenuIndicator_Draw(s->f50);
    for (int i = 0; i < 3; i++)
        s->a[i].Draw();
    for (int i = 0; i < 2; i++)
        s->b[i].Draw();
    for (int i = 0; i < 7; i++) {
        s->c[i].Draw();
        s->d[i].Draw();
        s->e[i].Draw();
    }
    for (int i = 0; i < 2; i++) {
        s->f[i].Draw();
        s->g[i].Draw();
    }
    Surface_Draw(s->fC60);
}
}
