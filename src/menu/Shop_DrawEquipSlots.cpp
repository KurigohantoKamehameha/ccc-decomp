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

struct Entry {
    int a, b;
    char name[4];
};

struct Sel {
    char p[0xC];
    int equipSlot;
    char q[0xC];
    int itemCategory, itemId;
};

struct Shop {
    char p[0x2A0];
    Layout lay;
    Surf a, b, c, d, e;
    char q[0x834];
    Sel sel;
};

extern const char *g_ShopFont07Part, *g_ShopItemIcon00Part, *g_ShopSharNo0600Part, *g_ShopSharNo0601Part,
    *g_ShopEquipSlotsFont00Part, *g_ShopItemIcon01Part;
Entry *Equip_GetSlot0(void);
Entry *Equip_GetSlot1(void);
int Equip_GetOwnedCount(Entry *);
void Layout_DrawTextNamed(Layout *, const char *, Vec2WA *, const char *, Vec2WA *, int, int, int, unsigned char);
void Layout_GetPartPos(Layout *, int, Vec2WA *);
LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
void Layout_OverridePartColorNamed(Layout *, const char *, LayoutColor);
void Shop_DrawCounter(Shop *, Vec2WA *, int, LayoutColor);
int Equip_FindOwned(int, int, Entry **, int *);
int Equip_GetBoostedMpSlot0(Entry *);
int Equip_GetBoostedMpSlot1(Entry *);
int Equip_IsEquipped(Entry *);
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

extern "C" void Shop_DrawEquipSlots(Shop *shop)
{
    Sel *sel = &shop->sel;
    Entry *e1 = Equip_GetSlot0();
    Entry *e2 = Equip_GetSlot1();
    const char *n1 = e1 ? e1->name : g_EquipSlotEmptyText;
    const char *n2 = e2 ? e2->name : g_EquipSlotEmptyText;
    Equip_GetOwnedCount(e1);
    Equip_GetOwnedCount(e2);
    int cur = sel->equipSlot;
    bool first = cur == 0;
    bool second = cur == 1;
    VZ p;
    Layout_DrawTextNamed(
        &shop->lay, g_ShopFont07Part, (Vec2WA *)&g_LayoutTextScale, n1, &p, 0, 3, first ? 0xFF48300D : -1, 1);
    p.y += 23.0f;
    Layout_DrawTextNamed(
        &shop->lay, g_ShopFont07Part, (Vec2WA *)&g_LayoutTextScale, n2, &p, 0, 3, second ? 0xFF48300D : -1, 1);
    if (first) {
        LayoutColor c = Layout_GetPartColorNamed(&shop->lay, g_ShopSlot01Part);
        c.rgba[0] = 13;
        c.rgba[1] = 48;
        c.rgba[2] = 72;
        c.rgba[3] = 255;
        Layout_OverridePartColorNamed(&shop->lay, g_ShopSlot01Part, c);
    }
    if (second) {
        LayoutColor c = Layout_GetPartColorNamed(&shop->lay, g_ShopSlot02Part);
        c.rgba[0] = 13;
        c.rgba[1] = 48;
        c.rgba[2] = 72;
        c.rgba[3] = 255;
        Layout_OverridePartColorNamed(&shop->lay, g_ShopSlot02Part, c);
    }
    VZ q;
    Layout_GetPartPos(&shop->lay, Layout_FindPart(&shop->lay, (int)g_ShopItemIcon00Part), &q);
    LayoutColor cq = Layout_GetPartColorNamed(&shop->lay, g_ShopItemIcon00Part);
    shop->a.pos = q;
    shop->a.color = cq.word;
    shop->a.flags &= ~g_SurfaceHidden;
    shop->d.pos = q;
    shop->d.color = cq.word;
    if (Equip_GetSlot0())
        shop->d.flags &= ~g_SurfaceHidden;
    q.y += 23.0f;
    shop->b.pos = q;
    shop->b.color = cq.word;
    shop->b.flags &= ~g_SurfaceHidden;
    shop->e.pos = q;
    shop->e.color = cq.word;
    if (Equip_GetSlot1())
        shop->e.flags &= ~g_SurfaceHidden;
    int hp = 0;
    void *actor = Actor_FindByKind(0);
    if (actor)
        hp = Chara_GetMaxMp((Actor *)actor);
    VZ r;
    Layout_GetPartPos(&shop->lay, Layout_FindPart(&shop->lay, (int)g_ShopSharNo0600Part), &r);
    r.x -= 12.0f;
    LayoutColor cr = Layout_GetPartColorNamed(&shop->lay, g_ShopSharNo0600Part);
    if (sel->equipSlot == 0)
        Shop_DrawCounter(shop, &r, hp, cr);
    else if (sel->equipSlot == 1)
        Shop_DrawCounter(shop, &r, hp, cr);
    VZ t;
    Layout_GetPartPos(&shop->lay, Layout_FindPart(&shop->lay, (int)g_ShopSharNo0601Part), &t);
    t.x -= 12.0f;
    LayoutColor ct = Layout_GetPartColorNamed(&shop->lay, g_ShopSharNo0601Part);
    Entry *e = 0;
    int qty = 0;
    Equip_FindOwned(sel->itemCategory, sel->itemId, &e, &qty);
    if (e) {
        int n;
        if (sel->equipSlot == 0)
            n = Equip_GetBoostedMpSlot0(e);
        else
            n = Equip_GetBoostedMpSlot1(e);
        if (!Equip_IsEquipped(e)) {
            if (n < hp)
                Rgb(ct, (*(unsigned int *)&g_StatUpColor));
            else if (hp < n)
                Rgb(ct, (*(unsigned int *)&g_StatDownColor));
        }
        Shop_DrawCounter(shop, &t, n, ct);
    }
    {
        Entry *f = 0;
        int qty2 = 0;
        if (Equip_FindOwned(sel->itemCategory, sel->itemId, &f, &qty2)) {
            VN u(-8.0f, 0.0f);
            Layout_DrawTextNamed(
                &shop->lay, g_ShopEquipSlotsFont00Part, (Vec2WA *)&g_LayoutTextScale, f->name, &u, 0, 3, -1, 0);
            VZ w;
            Layout_GetPartPos(&shop->lay, Layout_FindPart(&shop->lay, (int)g_ShopItemIcon01Part), &w);
            LayoutColor cw = Layout_GetPartColorNamed(&shop->lay, g_ShopItemIcon01Part);
            shop->c.pos = w;
            shop->c.color = cw.word;
            shop->c.flags &= ~g_SurfaceHidden;
        }
    }
}
