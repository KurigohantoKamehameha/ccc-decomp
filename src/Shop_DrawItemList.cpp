#include "game/layout.h"
#include "game/item_param.h"
extern "C" {
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
struct __attribute__((aligned(16))) V3 { float x, y, z; V3() { x = 0.0f; y = 0.0f; z = 0.0f; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf { V pos; char p[0x10]; int color; char q[0x10]; int flags; char r[0x18]; };

struct Req { int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9; signed char name[0x30]; unsigned char a, b, c, d, e; };
struct S { char p[0x2A0]; char lay[0x1F0]; Surf a490[7], a6C0[7], a8F0[7]; char q[0x190]; char seq[0x14]; Req req; char r[0xB2]; unsigned char itemListReady, fDD7; };
extern const char Shop_UpdateItemList_method[1], D_089A7898[1]; extern const char *g_ShopItemListSharPpt03Part, *g_ShopItemListItemIcon03Part, *g_ShopItemListSharNo0108Part, *g_ShopItemListSharCsr03Part2, *g_ShopItemListFont06Part, *g_ShopItemListSharNo0108Part2, *g_ShopItemListSharCsr03Part3, *g_ShopItemListFont06Part2; extern V g_LayoutTextScale; extern float g_DigitWidth; extern const float g_SmallDigitWidth, D_089B85DC; extern int g_ShopDigitImages[1], g_SurfaceHidden; extern unsigned int g_ShopDisabledColor;
bool Shop_IsState(void *, const char *); int Layout_FindPart(void *, const char *); void Layout_GetPartPos(void *, int, V *); Color Layout_GetPartColorNamed(void *, const char *); void Layout_GetPartOffset3Named(void *, const char *, V3 *); int Shop_CountOwnedItems(S *); int Item_CountOwned(void); void Layout_DrawText(void *, V *, V *, const char *, int, int, int); ItemParam *Shop_GetItemAt(S *, int); int Item_GetOwned(int, ItemParam **, int *); int Shop_CanBuyItem(ItemParam *, int, int); int Shop_CanSellItem(ItemParam *); int Shop_IsItemEntryKind2(S *, ItemParam *); int Item_GetIconImage(int, int); void Surface_SetResource(Surf *, int); V func_089986A8(const V *, const V *); void Number_DrawEx(int *, V *, V *, int, int, int, int, int, int, bool, int);
}
inline void Col(Surf *p, int c) { p->color = c; }
inline void Pos(Surf *p, const V &v) { p->pos = v; }
inline void Off(Surf *p) { p->flags &= ~g_SurfaceHidden; }
inline V DigitSize() { V r(g_SmallDigitWidth, D_089B85DC); return r; }
inline V Add(const V &a, const V &b) { V r = func_089986A8(&a, &b); return r; }
inline void Rgb2(Color &c, int r, int g, int b) { c.rgba[0] = r; c.rgba[1] = g; c.rgba[2] = b; }
inline void Rgbu(Color &c, unsigned int v) { Rgb2(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF); }
extern "C" void Shop_DrawItemList(S *shop)
{
    if (!Shop_IsState(shop->seq, Shop_UpdateItemList_method))
        return;
    if (!shop->itemListReady)
        return;
    V cur(0.0f, 0.0f);
    Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListSharPpt03Part), &cur);
    V ic(0.0f, 0.0f);
    Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListItemIcon03Part), &ic);
    Req *q = &shop->req;
    if (q->v0 == 0)
    {
        V step(-8.0f, 0.0f);
        V num(0.0f, 0.0f);
        Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListSharNo0108Part), &num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        Color cn = Layout_GetPartColorNamed(shop->lay, g_ShopItemListSharNo0108Part);
        V fr(0.0f, 0.0f);
        Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListSharCsr03Part2), &fr);
        V3 z;
        Layout_GetPartOffset3Named(shop->lay, g_ShopItemListSharCsr03Part2, &z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Shop_CountOwnedItems(shop);
        if (8 <= n)
            n = 7;
        if (n <= 0)
        {
            V e(0.0f, 0.0f);
            Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListFont06Part), &e);
            Color ec = Layout_GetPartColorNamed(shop->lay, g_ShopItemListFont06Part);
            Layout_DrawText(shop->lay, &e, &g_LayoutTextScale, D_089A7898, ec.word, 16, 3);
        }
        else
        {
            Req *r = q;
            for (int i = 0; i < n; i++)
            {
                ItemParam *it = Shop_GetItemAt(shop, r->v4 + i);
                if (it)
                {
                    V x_to;
                    V size;
                    V tp(0.0f, 0.0f);
                    Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListFont06Part), &tp);
                    Color c = Layout_GetPartColorNamed(shop->lay, g_ShopItemListFont06Part);
                    Color c2 = cn;
                    if (!Shop_CanBuyItem(it, r->v6, 0) || Shop_IsItemEntryKind2(shop, it) == 1)
                    {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->a490[i], c2.word);
                        Col(&shop->a6C0[i], c.word);
                        Col(&shop->a8F0[i], c.word);
                    }
                    else
                    {
                        Col(&shop->a6C0[i], c.word);
                        Col(&shop->a8F0[i], c.word);
                        if (i == r->v5)
                        {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->a490[i], c2.word);
                    }
                    Pos(&shop->a490[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->a6C0[i], Item_GetIconImage(it->category, it->id));
                    Pos(&shop->a6C0[i], ic);
                    ic.y += 19.0f;
                    Pos(&shop->a8F0[i], fr);
                    fr.y += 19.0f;
                    x_to = Add(tp, step);
                    Layout_DrawText(shop->lay, &x_to, &g_LayoutTextScale, it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    V np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DigitSize();
                    Number_DrawEx(g_ShopDigitImages, &size, &np, it->price, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->a490[i]);
                    Off(&shop->a6C0[i]);
                    Off(&shop->a8F0[i]);
                }
            }
        }
    }
    else
        if (q->v0 == 1)
        {
            int n = Item_CountOwned();
            if (n >= 8)
                n = 7;
            V step(-8.0f, 0.0f);
            V num(0.0f, 0.0f);
            Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListSharNo0108Part2), &num);
            num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
            num.x -= 2.0f;
            num.y -= 2.0f;
            Color cn = Layout_GetPartColorNamed(shop->lay, g_ShopItemListSharNo0108Part2);
            V fr(0.0f, 0.0f);
            Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListSharCsr03Part3), &fr);
            V3 z;
            Layout_GetPartOffset3Named(shop->lay, g_ShopItemListSharCsr03Part3, &z);
            fr.x -= z.x;
            fr.y -= z.y;
            if (n <= 0)
            {
                V e(0.0f, 0.0f);
                Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListFont06Part2), &e);
                Color ec = Layout_GetPartColorNamed(shop->lay, g_ShopItemListFont06Part2);
                Layout_DrawText(shop->lay, &e, &g_LayoutTextScale, D_089A7898, ec.word, 16, 3);
            }
            else
            {
                for (int i = 0; i < n; i++)
                {
                    ItemParam *it = 0;
                    int qty = 0;
                    if (Item_GetOwned(q->v4 + i, &it, &qty))
                    {
                        V x_to;
                        V size;
                        V tp(0.0f, 0.0f);
                        Layout_GetPartPos(shop->lay, Layout_FindPart(shop->lay, g_ShopItemListFont06Part2), &tp);
                        Color c = Layout_GetPartColorNamed(shop->lay, g_ShopItemListFont06Part2);
                        Color c2 = cn;
                        if (!Shop_CanSellItem(it))
                        {
                            unsigned int k = g_ShopDisabledColor;
                            Rgbu(c, k);
                            Rgbu(c2, k);
                            Col(&shop->a490[i], c2.word);
                            Col(&shop->a6C0[i], c.word);
                            Col(&shop->a8F0[i], c.word);
                        }
                        else
                        {
                            Col(&shop->a6C0[i], c.word);
                            Col(&shop->a8F0[i], c.word);
                            if (i == q->v5)
                            {
                                c2.rgba[0] = 13;
                                c.rgba[0] = 13;
                                c2.rgba[1] = 48;
                                c.rgba[1] = 48;
                                c2.rgba[2] = 72;
                                c.rgba[2] = 72;
                            }
                            Col(&shop->a490[i], c2.word);
                        }
                        Pos(&shop->a490[i], cur);
                        cur.y += 19.0f;
                        Surface_SetResource(&shop->a6C0[i], Item_GetIconImage(it->category, it->id));
                        Pos(&shop->a6C0[i], ic);
                        ic.y += 19.0f;
                        Pos(&shop->a8F0[i], fr);
                        fr.y += 19.0f;
                        x_to = Add(tp, step);
                        Layout_DrawText(shop->lay, &x_to, &g_LayoutTextScale, it->name, c.word, 0, 3);
                        step.y += 19.0f;
                        V np;
                        np.x = num.x;
                        np.y = num.y;
                        np.y += i * 19.0f;
                        size = DigitSize();
                        Number_DrawEx(g_ShopDigitImages, &size, &np, it->sellPrice, 6, 1, c2.word, 1, 15, 0, 0);
                        Off(&shop->a490[i]);
                        Off(&shop->a6C0[i]);
                        Off(&shop->a8F0[i]);
                    }
                }
            }
        }
}
