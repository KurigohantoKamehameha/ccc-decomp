#include "game/layout_funcs.h"
#include "game/mob.h"
#include "game/item_menu.h"
#include "game/panel_surface.h"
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

inline void SetRes(Surface *surface, int r)
{
    Surface_SetResource(surface, r);
}

inline void SetAlpha(Surface *surface, const LayoutColor &c)
{
    int v = surface->color;
    surface->color =
        ((((int)c.word >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void SetCol(Surface *surface, int c)
{
    surface->color = c;
}

inline void Show(Surface *surface)
{
    surface->flags &= ~g_SurfaceHidden;
}

inline void Hide(Surface *surface)
{
    surface->flags |= g_SurfaceHidden;
}

struct Row {
    Surface a, b, c, d;
};

extern "C" {
extern const char *g_ItemMenuFont00Part, *g_ItemMenuListSharCsr00Part, *g_ItemMenuSharX00Part, *g_ItemMenuSharNo01Part,
    *g_ItemMenuItemIcon00Part;
extern const char g_ItemDigitImages[1];
}

inline int Count(ItemMenu *itemMenu)
{
    return itemMenu->tab == 0 ? ItemMenu_CountItems((ItemMenu *)itemMenu) : ItemMenu_CountEquips((ItemMenu *)itemMenu);
}

inline Pos2 Scale()
{
    Pos2 r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void ItemMenu_DrawList(ItemMenu *itemMenu)
{
    ItemMenuParams *data = &(*(ItemMenuParams *)&((ItemMenu *)itemMenu)->params);
    int n = Count((ItemMenu *)itemMenu);
    if (n > 6)
        n = 6;
    for (int i = 0; i < 6; i++)
        Hide(&((ItemMenu *)itemMenu)->rows[i].equippedMark);
    Pos2 p0(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuFont00Part), (Vec2 *)&p0);
    p0.x -= 8.0f;
    LayoutColor c0 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuFont00Part);
    Pos2 p1(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuListSharCsr00Part),
        (Vec2 *)&p1);
    LayoutColor c1 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuListSharCsr00Part);
    Pos2 p2(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuSharX00Part), (Vec2 *)&p2);
    LayoutColor c2 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuSharX00Part);
    Pos2 p3(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuSharNo01Part), (Vec2 *)&p3);
    p3.x += g_SmallDigitWidth;
    p3.y -= 2.0f;
    LayoutColor c3 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuSharNo01Part);
    Pos2 p4(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuItemIcon00Part), (Vec2 *)&p4);
    p4.x -= 2.0f;
    LayoutColor c4 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuItemIcon00Part);
    for (int i = 0; i < 6; i++) {
        Hide(&((ItemMenu *)itemMenu)->rows[i].icon);
        Hide(&((ItemMenu *)itemMenu)->rows[i].icon2);
        Hide(&((ItemMenu *)itemMenu)->rows[i].equippedMark);
        Hide(&((ItemMenu *)itemMenu)->rows[i].surfaceF0);
    }
    if (n == 0)
        Layout_DrawText((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), (const Vec2 *)&p0, &g_LayoutTextScale,
            "-NO DATA-", c0.word, 16, 3);
    else if (((ItemMenu *)itemMenu)->tab == 0) {
        for (int i = 0; i < n; i++) {
            int e = 0;
            EquipEntry *item = (EquipEntry *)ItemMenu_GetItemAt((int)((ItemMenu *)itemMenu), data->itemScroll + i, &e);
            if (!item)
                continue;
            int k0 = c0.word, k1 = c2.word, k2 = c3.word;
            if (i == data->itemRow) {
                k0 = (c0.a << 24) | 0x4C4C06;
                k1 = (c2.a << 24) | 0x4C4C06;
                k2 = (c3.a << 24) | 0x4C4C06;
            }
            Layout_DrawText((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), (const Vec2 *)&p0, &g_LayoutTextScale,
                item->param.name, k0, 0, 3);
            p0.y += 21.0f;
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].icon.pos) = p1;
            SetAlpha(&((ItemMenu *)itemMenu)->rows[i].icon, c1);
            Show(&((ItemMenu *)itemMenu)->rows[i].icon);
            p1.y += 21.0f;
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].surfaceF0.pos) = p2;
            SetCol(&((ItemMenu *)itemMenu)->rows[i].surfaceF0, k1);
            Show(&((ItemMenu *)itemMenu)->rows[i].surfaceF0);
            p2.y += 21.0f;
            SetRes(&((ItemMenu *)itemMenu)->rows[i].icon2, Item_GetIconImage(item->param.category, item->param.id));
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].icon2.pos) = p4;
            SetAlpha(&((ItemMenu *)itemMenu)->rows[i].icon2, c4);
            Show(&((ItemMenu *)itemMenu)->rows[i].icon2);
            p4.y += 21.0f;
            Pos2 sc = Scale();
            Number_DrawEx((int *)g_ItemDigitImages, (Vec2A *)&sc, (Vec2A *)&p3, e, 1, 1, k2, 1, 15, 0, 0);
            p3.y += 21.0f;
        }
    } else if (((ItemMenu *)itemMenu)->tab == 1) {
        for (int i = 0; i < n; i++) {
            int e = 0;
            EquipEntry *item =
                (EquipEntry *)ItemMenu_GetEquipAt((int)((ItemMenu *)itemMenu), data->equipScroll + i, (int)&e);
            if (!item)
                continue;
            int k0 = c0.word, k1 = c2.word, k2 = c3.word;
            if (i == data->equipRow) {
                k0 = (c0.a << 24) | 0x4C4C06;
                k1 = (c2.a << 24) | 0x4C4C06;
                k2 = (c3.a << 24) | 0x4C4C06;
            }
            Layout_DrawText((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), (const Vec2 *)&p0, &g_LayoutTextScale,
                item->param.name, k0, 0, 3);
            p0.y += 21.0f;
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].icon.pos) = p1;
            SetAlpha(&((ItemMenu *)itemMenu)->rows[i].icon, c1);
            Show(&((ItemMenu *)itemMenu)->rows[i].icon);
            p1.y += 21.0f;
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].surfaceF0.pos) = p2;
            SetCol(&((ItemMenu *)itemMenu)->rows[i].surfaceF0, k1);
            Show(&((ItemMenu *)itemMenu)->rows[i].surfaceF0);
            p2.y += 21.0f;
            SetRes(&((ItemMenu *)itemMenu)->rows[i].icon2, 0x1340005);
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].icon2.pos) = p4;
            SetAlpha(&((ItemMenu *)itemMenu)->rows[i].icon2, c4);
            Show(&((ItemMenu *)itemMenu)->rows[i].icon2);
            if (Equip_IsEquipped((EquipEntry *)item)) {
                Show(&((ItemMenu *)itemMenu)->rows[i].equippedMark);
                (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].equippedMark.pos) = p4;
                SetAlpha(&((ItemMenu *)itemMenu)->rows[i].equippedMark, c4);
                Show(&((ItemMenu *)itemMenu)->rows[i].equippedMark);
            }
            p4.y += 21.0f;
            Pos2 sc = Scale();
            Number_DrawEx((int *)g_ItemDigitImages, (Vec2A *)&sc, (Vec2A *)&p3, e, 1, 1, k2, 1, 15, 0, 0);
            p3.y += 21.0f;
        }
    }
}
