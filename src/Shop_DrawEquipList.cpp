#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/shop.h"
#include "game/equip_funcs.h"
#include "game/number_funcs.h"
#include "game/surface_funcs.h"
#include "game/shop_funcs.h"
#include "game/item_funcs.h"
#include "game/selection_parts.h"
extern "C" {
struct __attribute__((aligned(16))) V3 {
    float x, y, z;

    V3()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct Item {
    int a, b;
    char name[0x48];
    int buyPrice, sellPrice, f58, f5C, f60;
};

extern const char D_089A7898[1];
extern const ScreenStateFunc Shop_UpdateEquipList_method;
extern const char *g_ShopEquipListSharPpt03Part, *g_ShopEquipListItemIcon03Part, *g_ShopEquipListSharNo0108Part,
    *g_ShopEquipListSharCsr03Part, *g_ShopEquipListFont06Part, *g_ShopEquipListSharNo0108Part2,
    *g_ShopEquipListSharCsr03Part2, *g_ShopEquipListFont06Part2;
extern Pos2W g_LayoutTextScale;
extern float g_DigitWidth;
extern const float g_SmallDigitWidth, D_089B85DC;
extern int g_ShopDigitImages[1], g_SurfaceHidden;
extern unsigned int g_ShopDisabledColor;
void Layout_GetPartPos(void *, int, Pos2W *);
LayoutColor Layout_GetPartColorNamed(void *, const char *);
void Layout_GetPartOffset3Named(void *, const char *, V3 *);
void Layout_DrawText(void *, Pos2W *, Pos2W *, const char *, int, int, int);
Pos2W Vfpu_Vec2Add(const Pos2W *, const Pos2W *);
}

inline void Col(Surface *p, int c)
{
    p->color = c;
}

inline void Pos(Surface *p, const Pos2W &v)
{
    p->pos = v;
}

inline void Off(Surface *p)
{
    p->flags &= ~g_SurfaceHidden;
}

inline Pos2W DigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline void Rgb2(LayoutColor &c, int r, int g, int b)
{
    c.rgba[0] = r;
    c.rgba[1] = g;
    c.rgba[2] = b;
}

inline void Rgbu(LayoutColor &c, unsigned int v)
{
    Rgb2(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF);
}

inline void Sub(Pos2W &d, float x, float y)
{
    d.x -= x;
    d.y -= y;
}

inline void Sub(Pos2W &d, const Pos2W &o)
{
    d.x -= o.x;
    d.y -= o.y;
}

void Shop_DrawEquipList(Shop *shop)
{
    if (!Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
        return;
    if (!shop->equipListReady)
        return;
    Pos2W cur(0.0f, 0.0f);
    Layout_GetPartPos(((char *)&shop->listLayout),
        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharPpt03Part), &cur);
    Pos2W ic(0.0f, 0.0f);
    Layout_GetPartPos(((char *)&shop->listLayout),
        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListItemIcon03Part), &ic);
    ShopParams *q = &shop->params;
    if (q->selling == 0) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(((char *)&shop->listLayout),
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharNo0108Part), &num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(((char *)&shop->listLayout), g_ShopEquipListSharNo0108Part);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(((char *)&shop->listLayout),
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharCsr03Part), &fr);
        V3 z;
        Layout_GetPartOffset3Named(((char *)&shop->listLayout), g_ShopEquipListSharCsr03Part, &z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Shop_CountOwnedEquips(shop);
        if (n >= 8)
            n = 7;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(((char *)&shop->listLayout),
                Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListFont06Part), &e);
            LayoutColor ec = Layout_GetPartColorNamed(((char *)&shop->listLayout), g_ShopEquipListFont06Part);
            Layout_DrawText(((char *)&shop->listLayout), &e, &g_LayoutTextScale, D_089A7898, ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                Item *it = (Item *)Shop_GetEquipAt(shop, q->scroll + i);
                if (it) {
                    Pos2W to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(((char *)&shop->listLayout),
                        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListFont06Part), &tp);
                    LayoutColor c = Layout_GetPartColorNamed(((char *)&shop->listLayout), g_ShopEquipListFont06Part);
                    LayoutColor c2 = cn;
                    if (!Shop_CanBuyEquip((EquipParam *)it, q->quantity, 0)) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == q->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    Pos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], 0x1340005);
                    Pos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    Pos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    to = Add(tp, step);
                    Layout_DrawText(((char *)&shop->listLayout), &to, &g_LayoutTextScale, it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->buyPrice, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
                }
            }
        }
    } else if (q->selling == 1) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(((char *)&shop->listLayout),
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharNo0108Part2), &num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(((char *)&shop->listLayout), g_ShopEquipListSharNo0108Part2);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(((char *)&shop->listLayout),
            Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListSharCsr03Part2), &fr);
        V3 z;
        Layout_GetPartOffset3Named(((char *)&shop->listLayout), g_ShopEquipListSharCsr03Part2, &z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Equip_CountOwnedAll();
        if (n >= 8)
            n = 7;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(((char *)&shop->listLayout),
                Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListFont06Part2), &e);
            LayoutColor ec = Layout_GetPartColorNamed(((char *)&shop->listLayout), g_ShopEquipListFont06Part2);
            Layout_DrawText(((char *)&shop->listLayout), &e, &g_LayoutTextScale, D_089A7898, ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                Item *it = 0;
                int qty = 0;
                if (Equip_GetOwned(q->scroll + i, (const EquipParam **)&it, (int)&qty)) {
                    Pos2W to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(((char *)&shop->listLayout),
                        Layout_FindPart(((char *)&shop->listLayout), (int)g_ShopEquipListFont06Part2), &tp);
                    LayoutColor c = Layout_GetPartColorNamed(((char *)&shop->listLayout), g_ShopEquipListFont06Part2);
                    LayoutColor c2 = cn;
                    if (!Shop_CanSellEquip((int *)it)) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == q->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    Pos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], 0x1340005);
                    Pos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    Pos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    to = Add(tp, step);
                    Layout_DrawText(((char *)&shop->listLayout), &to, &g_LayoutTextScale, it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->sellPrice, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
                }
            }
        }
    }
}
