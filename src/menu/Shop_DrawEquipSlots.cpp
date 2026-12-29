#include "game/shop.h"
#include "game/item_param.h"
#include "game/actor_kinds.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/actor_funcs.h"
#include "game/selection_parts.h"
#include "game/chara_funcs.h"
#include "game/equip_globals.h"
#include "game/equip_menu_globals.h"
#include "game/layout_globals.h"
#include "game/shop_globals.h"
#include "game/surface_globals.h"
#include "game/layout_funcs.h"
#include "game/equip_funcs.h"
#include "game/shop_funcs.h"

extern "C" {
struct __attribute__((aligned(16))) VZ : Vec2WA {
    VZ()
    {
        x = 0.0f;
        y = 0.0f;
    }

    VZ(float a, float b)
    {
        x = a;
        y = b;
    }
};

struct __attribute__((aligned(16))) VN : Vec2WA {
    VN(float a, float b)
    {
        x = a;
        y = b;
    }
};

struct Surf {
    Vec2WA pos;
    char p[0x10];
    int color;
    char q[0x10];
    int flags;
    char r[0x18];
};

struct Sel {
    char p[0xC];
    int equipSlot;
    char q[0xC];
    int itemCategory, itemId;
};

extern const char *g_ShopFont07Part, *g_ShopItemIcon00Part, *g_ShopSharNo0600Part, *g_ShopSharNo0601Part,
    *g_ShopEquipSlotsFont00Part, *g_ShopItemIcon01Part;
void Layout_DrawTextNamed(Layout *, const char *, Vec2WA *, const char *, Vec2WA *, int, int, int, unsigned char);
}

inline void SetRgb(LayoutColor &c, int r, int g, int b)
{
    c.rgba[0] = r;
    c.rgba[1] = g;
    c.rgba[2] = b;
}

inline void Rgb(LayoutColor &c, unsigned int v)
{
    SetRgb(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF);
}

void Shop_DrawEquipSlots(Shop *shop)
{
    Sel *sel = (Sel *)&shop->params;
    EquipParam *e1 = (EquipParam *)Equip_GetSlot0();
    EquipParam *e2 = (EquipParam *)Equip_GetSlot1();
    const char *n1 = e1 ? e1->name : g_EquipSlotEmptyText;
    const char *n2 = e2 ? e2->name : g_EquipSlotEmptyText;
    Equip_GetOwnedCount((EquipParam *)e1);
    Equip_GetOwnedCount((EquipParam *)e2);
    int cur = sel->equipSlot;
    bool first = cur == 0;
    bool second = cur == 1;
    VZ p;
    Layout_DrawTextNamed(
        &shop->listLayout, g_ShopFont07Part, (Vec2WA *)&g_LayoutTextScale, n1, &p, 0, 3, first ? 0xFF48300D : -1, 1);
    p.y += 23.0f;
    Layout_DrawTextNamed(
        &shop->listLayout, g_ShopFont07Part, (Vec2WA *)&g_LayoutTextScale, n2, &p, 0, 3, second ? 0xFF48300D : -1, 1);
    if (first) {
        LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSlot01Part);
        c.rgba[0] = 13;
        c.rgba[1] = 48;
        c.rgba[2] = 72;
        c.rgba[3] = 255;
        Layout_OverridePartColorNamed(&shop->listLayout, g_ShopSlot01Part, c);
    }
    if (second) {
        LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSlot02Part);
        c.rgba[0] = 13;
        c.rgba[1] = 48;
        c.rgba[2] = 72;
        c.rgba[3] = 255;
        Layout_OverridePartColorNamed(&shop->listLayout, g_ShopSlot02Part, c);
    }
    VZ q;
    Layout_GetPartPos(&shop->listLayout, Layout_FindPart(&shop->listLayout, (int)g_ShopItemIcon00Part), (Vec2 *)&q);
    LayoutColor cq = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemIcon00Part);
    (*(Vec2WA *)&shop->equipIcons) = q;
    shop->equipIcons[0].color = cq.word;
    shop->equipIcons[0].flags &= ~g_SurfaceHidden;
    (*(Vec2WA *)&shop->equippedMarks) = q;
    shop->equippedMarks[0].color = cq.word;
    if (Equip_GetSlot0())
        shop->equippedMarks[0].flags &= ~g_SurfaceHidden;
    q.y += 23.0f;
    (*(Vec2WA *)&shop->equipIcons[1]) = q;
    shop->equipIcons[1].color = cq.word;
    shop->equipIcons[1].flags &= ~g_SurfaceHidden;
    (*(Vec2WA *)&shop->equippedMarks[1]) = q;
    shop->equippedMarks[1].color = cq.word;
    if (Equip_GetSlot1())
        shop->equippedMarks[1].flags &= ~g_SurfaceHidden;
    int hp = 0;
    void *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (actor)
        hp = Chara_GetMaxMp((Actor *)actor);
    VZ r;
    Layout_GetPartPos(&shop->listLayout, Layout_FindPart(&shop->listLayout, (int)g_ShopSharNo0600Part), (Vec2 *)&r);
    r.x -= 12.0f;
    LayoutColor cr = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSharNo0600Part);
    if (sel->equipSlot == 0)
        Shop_DrawCounter(shop, (const Vec2 *)&r, hp, cr.word);
    else if (sel->equipSlot == 1)
        Shop_DrawCounter(shop, (const Vec2 *)&r, hp, cr.word);
    VZ t;
    Layout_GetPartPos(&shop->listLayout, Layout_FindPart(&shop->listLayout, (int)g_ShopSharNo0601Part), (Vec2 *)&t);
    t.x -= 12.0f;
    LayoutColor ct = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSharNo0601Part);
    EquipParam *e = 0;
    int qty = 0;
    Equip_FindOwned(sel->itemCategory, sel->itemId, (const EquipParam **)&e, &qty);
    if (e) {
        int n;
        if (sel->equipSlot == 0)
            n = Equip_GetBoostedMpSlot0((EquipEntry *)e);
        else
            n = Equip_GetBoostedMpSlot1((EquipEntry *)e);
        if (!Equip_IsEquipped((EquipEntry *)e)) {
            if (n < hp)
                Rgb(ct, (*(unsigned int *)&g_StatUpColor));
            else if (hp < n)
                Rgb(ct, (*(unsigned int *)&g_StatDownColor));
        }
        Shop_DrawCounter(shop, (const Vec2 *)&t, n, ct.word);
    }
    {
        EquipParam *f = 0;
        int qty2 = 0;
        if (Equip_FindOwned(sel->itemCategory, sel->itemId, (const EquipParam **)&f, &qty2)) {
            VN u(-8.0f, 0.0f);
            Layout_DrawTextNamed(
                &shop->listLayout, g_ShopEquipSlotsFont00Part, (Vec2WA *)&g_LayoutTextScale, f->name, &u, 0, 3, -1, 0);
            VZ w;
            Layout_GetPartPos(
                &shop->listLayout, Layout_FindPart(&shop->listLayout, (int)g_ShopItemIcon01Part), (Vec2 *)&w);
            LayoutColor cw = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemIcon01Part);
            (*(Vec2WA *)&shop->equipIcons[2]) = w;
            shop->equipIcons[2].color = cw.word;
            shop->equipIcons[2].flags &= ~g_SurfaceHidden;
        }
    }
}
