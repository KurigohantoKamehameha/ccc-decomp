#include "game/vec.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/command_funcs.h"
#include "game/surface_funcs.h"
#include "game/selection_parts.h"
#include "game/libc_funcs.h"
#include "game/equip_funcs.h"

extern "C" {
extern unsigned int g_SurfaceHidden;
}

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

struct Surface {
    char p[0x20];
    Color col;
    int layer, priority, image, f30, flags, enabled;
    char q[0x14];

    void SetRes(int r) { Surface_SetResource(this, r); }

    void Show() { flags &= ~g_SurfaceHidden; }

    void Hide() { flags |= g_SurfaceHidden; }
};

struct Pair {
    Surface frame, icon;
};

struct Eq {
    char p[0x64];
    char a[0x30], b[0x30], c[0x30];
};

struct It {
    char p[0x58];
    char a[0x30], b[0x30];
};

struct Data {
    int a, b, c, d, e, f;
    bool g;
};

struct ItemMenu {
    char p[0x50];
    char l50[0x7E0];
    Pair pr[2];
    char x[0x130];
    Data d;
    int tab, helpTab;
};

extern "C" {
char *ItemMenu_GetEquipAt(ItemMenu *, int, int *);
char *ItemMenu_GetItemAt(ItemMenu *, int, int *);
extern const char *g_ItemMenuFont01Part, *g_ItemMenuFont02Part, *g_ItemMenuMpNoPart, *g_ItemMenuItemHelp00Part;
extern const Vec2 g_LayoutTextScale;
void Layout_DrawTextNamed(
    void *, const char *, const Vec2 *, const char *, const Pos2 *, int, unsigned int, unsigned int, unsigned int);
int ItemMenu_CountEquips(ItemMenu *);
int ItemMenu_CountItems(ItemMenu *);
extern unsigned int g_SurfaceHidden;
void Layout_ShowPart(void *, int, bool);
void Layout_GetPartPos(void *, int, Pos2 *);
Color Layout_GetPartColorNamed(void *, const char *);
extern char g_ItemDetailMpText[0x40];
extern const char s_fmt_02d_2[1];
void Layout_DrawText(void *, const Pos2 *, const Vec2 *, const char *, int, int, int);
void Layout_SetPartNamed(void *, const char *, int);
}

inline int Res(int m)
{
    int r = -1;
    if (m == 0)
        r = 0x1340011;
    else if (m == 1)
        r = 0x1340012;
    return r;
}

extern "C" void ItemMenu_DrawDetail(ItemMenu *itemMenu)
{
    Data *d = &itemMenu->d;
    Pos2 pos;
    Pos2 *pp = &pos;
    int x, y;
    x = itemMenu->tab == 0 ? d->a : d->c;
    y = itemMenu->tab == 0 ? d->b : d->d;
    int idx = x + y;
    if (itemMenu->tab == 0) {
        for (int i = 0; i < 2; i++)
            Surface_SetResource(&itemMenu->pr[i].icon, -1);
    } else {
        int e = 0;
        char *h = ItemMenu_GetEquipAt(itemMenu, idx, &e);
        int a = -1, b = -1;
        Equip_GetSkillIcons((EquipParam *)h, itemMenu->helpTab, (unsigned int *)&a, (unsigned int *)&b);
        Surface_SetResource(&itemMenu->pr[0].icon, a);
        Surface_SetResource(&itemMenu->pr[1].icon, b);
    }
    int mp = 0;
    pos.x = -8.0f;
    pos.y = 0.0f;
    if (itemMenu->tab == 0) {
        int e = 0;
        char *h = ItemMenu_GetItemAt(itemMenu, idx, &e);
        if (h) {
            if (itemMenu->helpTab == 0)
                Layout_DrawTextNamed(
                    itemMenu->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, ((Eq *)h)->a, &pos, 16, 3, -1, 0);
            else {
                const char *t1 = h + 0x94;
                h += 0xC4;
                Layout_DrawTextNamed(itemMenu->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, t1, &pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed(itemMenu->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, h, &pos, 16, 3, -1, 0);
            }
        }
        mp = -1;
    } else {
        int e = 0;
        char *h = ItemMenu_GetEquipAt(itemMenu, idx, &e);
        if (h) {
            if (itemMenu->helpTab == 0) {
                const char *t = (const char *)Command_FormatBoostMp((EquipParam *)h);
                const char *u = 0;
                int v = 0, w = 0;
                Equip_FormatEffectText((EquipParam *)h, (char **)&u, (const char **)&v, (const char **)&w);
                Layout_DrawTextNamed(itemMenu->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, t, &pos, 16, 3, -1, 0);
                Layout_DrawTextNamed(itemMenu->l50, g_ItemMenuFont02Part, &g_LayoutTextScale, u, &pos, 16, 3, -1, 0);
                pos.y = 21.0f;
                t = (const char *)Equip_GetSkillName((EquipParam *)h);
                Equip_GetSkillTexts((EquipParam *)h, &u, &v, &w);
                Layout_DrawTextNamed(itemMenu->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, t, &pos, 16, 3, -1, 0);
                Layout_DrawTextNamed(itemMenu->l50, g_ItemMenuFont02Part, &g_LayoutTextScale, u, &pos, 16, 3, -1, 0);
            } else {
                const char *t2 = h + 0x58, *t3 = h + 0x88;
                Layout_DrawTextNamed(
                    itemMenu->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, ((It *)h)->a, &pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed(itemMenu->l50, g_ItemMenuFont01Part, &g_LayoutTextScale, t3, &pos, 16, 3, -1, 0);
            }
            if (itemMenu->helpTab == 0)
                mp = Equip_GetSkillData08((EquipParam *)h);
        }
        if (ItemMenu_CountEquips(itemMenu) <= 0)
            mp = -1;
    }
    if (mp < 0) {
        Layout_ShowPart(itemMenu->l50, 0x1B, false);
        for (int i = 0; i < 2; i++)
            itemMenu->pr[i].frame.Hide();
        if (itemMenu->tab == 0 && ItemMenu_CountItems(itemMenu) > 0) {
            itemMenu->pr[0].frame.SetRes(Res(itemMenu->helpTab));
            itemMenu->pr[0].frame.flags &= ~g_SurfaceHidden;
        }
    } else {
        for (int i = 0; i < 2; i++) {
            itemMenu->pr[i].frame.Show();
            if (itemMenu->tab == 0)
                itemMenu->pr[i].frame.SetRes(Res(itemMenu->helpTab));
        }
        if (itemMenu->tab == 1) {
            int j = d->c + d->d;
            int e = 0;
            char *h = ItemMenu_GetEquipAt(itemMenu, j, &e);
            int a = -1, b = -1;
            Equip_GetEffectIcons((EquipParam *)h, itemMenu->helpTab, &a, &b);
            if (itemMenu->helpTab == 1) {
                Surface_SetResource(&itemMenu->pr[0].frame, a);
                Surface_SetResource(&itemMenu->pr[1].frame, b);
            } else {
                Surface_SetResource(&itemMenu->pr[0].frame, b);
                Surface_SetResource(&itemMenu->pr[1].frame, a);
            }
        }
        if (itemMenu->helpTab == 0 && itemMenu->pr[1].icon.image >= 0) {
            Layout_ShowPart(itemMenu->l50, 0x1B, true);
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos(itemMenu->l50, Layout_FindPart(itemMenu->l50, (int)g_ItemMenuMpNoPart), &p);
            p.x -= g_LayoutTextScale.x * 0.5f;
            p.y += g_LayoutTextScale.y * 0.75f;
            Color c = Layout_GetPartColorNamed(itemMenu->l50, g_ItemMenuMpNoPart);
            memset(g_ItemDetailMpText, 0, 0x40);
            sprintf(g_ItemDetailMpText, s_fmt_02d_2, mp);
            Layout_DrawText(itemMenu->l50, &p, &g_LayoutTextScale, g_ItemDetailMpText, c.v, 16, 3);
        } else
            Layout_ShowPart(itemMenu->l50, 0x1B, false);
    }
    if (itemMenu->helpTab == 0)
        Layout_SetPartNamed(itemMenu->l50, g_ItemMenuItemHelp00Part, 0x1350005);
    else if (itemMenu->helpTab == 1)
        Layout_SetPartNamed(itemMenu->l50, g_ItemMenuItemHelp00Part, 0x1350006);
}
