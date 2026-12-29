#include "game/item_param.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/number_funcs.h"
#include "game/equip_funcs.h"
#include "game/surface_funcs.h"
#include "game/item_funcs.h"
#include "game/item_menu_funcs.h"
#include "game/dungeon_menu_globals.h"
#include "game/layout_globals.h"
#include "game/shop_globals.h"
#include "game/surface_globals.h"
#include "game/text_globals.h"

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

struct Surface {
    Pos2 pos;
    char p[0x10];
    Color col;
    int layer, priority, image, f30, flags, enabled;
    char q[0x14];

    void SetRes(int r) { Surface_SetResource(this, r); }

    void SetAlpha(const Color &c)
    {
        int v = col.v;
        col.v = (((c.v >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }

    void SetCol(int c) { col.v = c; }

    void Show() { flags &= ~g_SurfaceHidden; }

    void Hide() { flags |= g_SurfaceHidden; }
};

struct Row {
    Surface a, b, c, d;
};

struct Data {
    int a, b, c, d, e, f;
    bool g;
};

struct S {
    char p[0x50];
    char l50[0x60];
    Row rows[6];
    char x[0x270];
    Data d;
    int tab, helpTab;
};

extern "C" {
extern const char *g_ItemMenuFont00Part, *g_ItemMenuListSharCsr00Part, *g_ItemMenuSharX00Part, *g_ItemMenuSharNo01Part,
    *g_ItemMenuItemIcon00Part;
void Layout_GetPartPos(void *, int, Pos2 *);
Color Layout_GetPartColorNamed(void *, const char *);
void Layout_DrawText(void *, const Pos2 *, const Vec2 *, const char *, unsigned int, int, int);
extern const char g_ItemDigitImages[1];
}

inline int Count(S *s)
{
    return s->tab == 0 ? ItemMenu_CountItems((ItemMenu *)s) : ItemMenu_CountEquips((ItemMenu *)s);
}

inline Pos2 Scale()
{
    Pos2 r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

extern "C" int Layout_FindPart(Layout *layout, const char *name);

void ItemMenu_DrawList(ItemMenu *itemMenu)
{
    Data *data = &((S *)itemMenu)->d;
    int n = Count((S *)itemMenu);
    if (n > 6)
        n = 6;
    for (int i = 0; i < 6; i++)
        ((S *)itemMenu)->rows[i].c.Hide();
    Pos2 p0(0.0f, 0.0f);
    Layout_GetPartPos(
        ((S *)itemMenu)->l50, Layout_FindPart((Layout *)(((S *)itemMenu)->l50), g_ItemMenuFont00Part), &p0);
    p0.x -= 8.0f;
    Color c0 = Layout_GetPartColorNamed(((S *)itemMenu)->l50, g_ItemMenuFont00Part);
    Pos2 p1(0.0f, 0.0f);
    Layout_GetPartPos(
        ((S *)itemMenu)->l50, Layout_FindPart((Layout *)(((S *)itemMenu)->l50), g_ItemMenuListSharCsr00Part), &p1);
    Color c1 = Layout_GetPartColorNamed(((S *)itemMenu)->l50, g_ItemMenuListSharCsr00Part);
    Pos2 p2(0.0f, 0.0f);
    Layout_GetPartPos(
        ((S *)itemMenu)->l50, Layout_FindPart((Layout *)(((S *)itemMenu)->l50), g_ItemMenuSharX00Part), &p2);
    Color c2 = Layout_GetPartColorNamed(((S *)itemMenu)->l50, g_ItemMenuSharX00Part);
    Pos2 p3(0.0f, 0.0f);
    Layout_GetPartPos(
        ((S *)itemMenu)->l50, Layout_FindPart((Layout *)(((S *)itemMenu)->l50), g_ItemMenuSharNo01Part), &p3);
    p3.x += g_SmallDigitWidth;
    p3.y -= 2.0f;
    Color c3 = Layout_GetPartColorNamed(((S *)itemMenu)->l50, g_ItemMenuSharNo01Part);
    Pos2 p4(0.0f, 0.0f);
    Layout_GetPartPos(
        ((S *)itemMenu)->l50, Layout_FindPart((Layout *)(((S *)itemMenu)->l50), g_ItemMenuItemIcon00Part), &p4);
    p4.x -= 2.0f;
    Color c4 = Layout_GetPartColorNamed(((S *)itemMenu)->l50, g_ItemMenuItemIcon00Part);
    for (int i = 0; i < 6; i++) {
        ((S *)itemMenu)->rows[i].a.Hide();
        ((S *)itemMenu)->rows[i].b.Hide();
        ((S *)itemMenu)->rows[i].c.Hide();
        ((S *)itemMenu)->rows[i].d.Hide();
    }
    if (n == 0)
        Layout_DrawText(((S *)itemMenu)->l50, &p0, &g_LayoutTextScale, "-NO DATA-", c0.v, 16, 3);
    else if (((S *)itemMenu)->tab == 0) {
        for (int i = 0; i < n; i++) {
            int e = 0;
            EquipEntry *item = (EquipEntry *)ItemMenu_GetItemAt((int)((S *)itemMenu), data->a + i, &e);
            if (!item)
                continue;
            int k0 = c0.v, k1 = c2.v, k2 = c3.v;
            if (i == data->b) {
                k0 = (c0.a << 24) | 0x4C4C06;
                k1 = (c2.a << 24) | 0x4C4C06;
                k2 = (c3.a << 24) | 0x4C4C06;
            }
            Layout_DrawText(((S *)itemMenu)->l50, &p0, &g_LayoutTextScale, item->param.name, k0, 0, 3);
            p0.y += 21.0f;
            ((S *)itemMenu)->rows[i].a.pos = p1;
            ((S *)itemMenu)->rows[i].a.SetAlpha(c1);
            ((S *)itemMenu)->rows[i].a.Show();
            p1.y += 21.0f;
            ((S *)itemMenu)->rows[i].d.pos = p2;
            ((S *)itemMenu)->rows[i].d.SetCol(k1);
            ((S *)itemMenu)->rows[i].d.Show();
            p2.y += 21.0f;
            ((S *)itemMenu)->rows[i].b.SetRes(Item_GetIconImage(item->param.category, item->param.id));
            ((S *)itemMenu)->rows[i].b.pos = p4;
            ((S *)itemMenu)->rows[i].b.SetAlpha(c4);
            ((S *)itemMenu)->rows[i].b.Show();
            p4.y += 21.0f;
            Pos2 sc = Scale();
            Number_DrawEx((int *)g_ItemDigitImages, (Vec2A *)&sc, (Vec2A *)&p3, e, 1, 1, k2, 1, 15, 0, 0);
            p3.y += 21.0f;
        }
    } else if (((S *)itemMenu)->tab == 1) {
        for (int i = 0; i < n; i++) {
            int e = 0;
            EquipEntry *item = (EquipEntry *)ItemMenu_GetEquipAt((int)((S *)itemMenu), data->c + i, (int)&e);
            if (!item)
                continue;
            int k0 = c0.v, k1 = c2.v, k2 = c3.v;
            if (i == data->d) {
                k0 = (c0.a << 24) | 0x4C4C06;
                k1 = (c2.a << 24) | 0x4C4C06;
                k2 = (c3.a << 24) | 0x4C4C06;
            }
            Layout_DrawText(((S *)itemMenu)->l50, &p0, &g_LayoutTextScale, item->param.name, k0, 0, 3);
            p0.y += 21.0f;
            ((S *)itemMenu)->rows[i].a.pos = p1;
            ((S *)itemMenu)->rows[i].a.SetAlpha(c1);
            ((S *)itemMenu)->rows[i].a.Show();
            p1.y += 21.0f;
            ((S *)itemMenu)->rows[i].d.pos = p2;
            ((S *)itemMenu)->rows[i].d.SetCol(k1);
            ((S *)itemMenu)->rows[i].d.Show();
            p2.y += 21.0f;
            ((S *)itemMenu)->rows[i].b.SetRes(0x1340005);
            ((S *)itemMenu)->rows[i].b.pos = p4;
            ((S *)itemMenu)->rows[i].b.SetAlpha(c4);
            ((S *)itemMenu)->rows[i].b.Show();
            if (Equip_IsEquipped((EquipEntry *)item)) {
                ((S *)itemMenu)->rows[i].c.Show();
                ((S *)itemMenu)->rows[i].c.pos = p4;
                ((S *)itemMenu)->rows[i].c.SetAlpha(c4);
                ((S *)itemMenu)->rows[i].c.Show();
            }
            p4.y += 21.0f;
            Pos2 sc = Scale();
            Number_DrawEx((int *)g_ItemDigitImages, (Vec2A *)&sc, (Vec2A *)&p3, e, 1, 1, k2, 1, 15, 0, 0);
            p3.y += 21.0f;
        }
    }
}
