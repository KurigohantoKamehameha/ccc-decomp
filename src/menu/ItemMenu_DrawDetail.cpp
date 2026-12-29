#include "game/item_menu.h"
#include "game/panel_surface.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/command_funcs.h"
#include "game/surface_funcs.h"
#include "game/libc_funcs.h"
#include "game/equip_funcs.h"
#include "game/item_menu_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/surface_globals.h"

inline void SetRes(Surface *self, int r)
{
    Surface_SetResource(self, r);
}

inline void Show(Surface *self)
{
    self->flags &= ~g_SurfaceHidden;
}

inline void Hide(Surface *self)
{
    self->flags |= g_SurfaceHidden;
}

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

extern "C" {
extern const char *g_ItemMenuFont01Part, *g_ItemMenuFont02Part, *g_ItemMenuMpNoPart, *g_ItemMenuItemHelp00Part;
void Layout_DrawTextNamed(
    void *, const char *, const Vec2 *, const char *, const Pos2 *, int, unsigned int, unsigned int, unsigned int);
extern char g_ItemDetailMpText[0x40];
extern const char s_fmt_02d_2[1];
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

void ItemMenu_DrawDetail(ItemMenu *itemMenu)
{
    Data *data = (Data *)&itemMenu->params;
    Pos2 pos;
    Pos2 *pp = &pos;
    int x, y;
    x = itemMenu->tab == 0 ? data->a : data->c;
    y = itemMenu->tab == 0 ? data->b : data->d;
    int idx = x + y;
    if (itemMenu->tab == 0) {
        for (int i = 0; i < 2; i++)
            Surface_SetResource(&itemMenu->icons[i].surface50, -1);
    } else {
        int e = 0;
        char *h = (char *)ItemMenu_GetEquipAt((int)itemMenu, idx, (int)&e);
        int a = -1, b = -1;
        Equip_GetSkillIcons((EquipParam *)h, itemMenu->helpTab, (unsigned int *)&a, (unsigned int *)&b);
        Surface_SetResource(&itemMenu->icons[0].surface50, a);
        Surface_SetResource(&itemMenu->icons[1].surface50, b);
    }
    int mp = 0;
    pos.x = -8.0f;
    pos.y = 0.0f;
    if (itemMenu->tab == 0) {
        int e = 0;
        char *h = (char *)ItemMenu_GetItemAt((int)itemMenu, idx, &e);
        if (h) {
            if (itemMenu->helpTab == 0)
                Layout_DrawTextNamed(((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale,
                    ((Eq *)h)->a, &pos, 16, 3, -1, 0);
            else {
                const char *t1 = h + 0x94;
                h += 0xC4;
                Layout_DrawTextNamed(
                    ((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale, t1, &pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed(
                    ((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale, h, &pos, 16, 3, -1, 0);
            }
        }
        mp = -1;
    } else {
        int e = 0;
        char *h = (char *)ItemMenu_GetEquipAt((int)itemMenu, idx, (int)&e);
        if (h) {
            if (itemMenu->helpTab == 0) {
                const char *t = (const char *)Command_FormatBoostMp((EquipParam *)h);
                const char *u = 0;
                int v = 0, w = 0;
                Equip_FormatEffectText((EquipParam *)h, (char **)&u, (const char **)&v, (const char **)&w);
                Layout_DrawTextNamed(
                    ((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale, t, &pos, 16, 3, -1, 0);
                Layout_DrawTextNamed(
                    ((char *)&itemMenu->layout), g_ItemMenuFont02Part, &g_LayoutTextScale, u, &pos, 16, 3, -1, 0);
                pos.y = 21.0f;
                t = (const char *)Equip_GetSkillName((EquipParam *)h);
                Equip_GetSkillTexts((EquipParam *)h, &u, &v, &w);
                Layout_DrawTextNamed(
                    ((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale, t, &pos, 16, 3, -1, 0);
                Layout_DrawTextNamed(
                    ((char *)&itemMenu->layout), g_ItemMenuFont02Part, &g_LayoutTextScale, u, &pos, 16, 3, -1, 0);
            } else {
                const char *t2 = h + 0x58, *t3 = h + 0x88;
                Layout_DrawTextNamed(((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale,
                    ((It *)h)->a, &pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed(
                    ((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale, t3, &pos, 16, 3, -1, 0);
            }
            if (itemMenu->helpTab == 0)
                mp = Equip_GetSkillData08((EquipParam *)h);
        }
        if (ItemMenu_CountEquips(itemMenu) <= 0)
            mp = -1;
    }
    if (mp < 0) {
        Layout_ShowPart((Layout *)((char *)&itemMenu->layout), 0x1B, false);
        for (int i = 0; i < 2; i++)
            Hide(&itemMenu->icons[i].surface0);
        if (itemMenu->tab == 0 && ItemMenu_CountItems(itemMenu) > 0) {
            SetRes(&itemMenu->icons[0].surface0, Res(itemMenu->helpTab));
            itemMenu->icons[0].surface0.flags &= ~g_SurfaceHidden;
        }
    } else {
        for (int i = 0; i < 2; i++) {
            Show(&itemMenu->icons[i].surface0);
            if (itemMenu->tab == 0)
                SetRes(&itemMenu->icons[i].surface0, Res(itemMenu->helpTab));
        }
        if (itemMenu->tab == 1) {
            int j = data->c + data->d;
            int e = 0;
            char *h = (char *)ItemMenu_GetEquipAt((int)itemMenu, j, (int)&e);
            int a = -1, b = -1;
            Equip_GetEffectIcons((EquipParam *)h, itemMenu->helpTab, &a, &b);
            if (itemMenu->helpTab == 1) {
                Surface_SetResource(&itemMenu->icons[0].surface0, a);
                Surface_SetResource(&itemMenu->icons[1].surface0, b);
            } else {
                Surface_SetResource(&itemMenu->icons[0].surface0, b);
                Surface_SetResource(&itemMenu->icons[1].surface0, a);
            }
        }
        if (itemMenu->helpTab == 0 && itemMenu->icons[1].surface50.image >= 0) {
            Layout_ShowPart((Layout *)((char *)&itemMenu->layout), 0x1B, true);
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)((char *)&itemMenu->layout),
                Layout_FindPart((Layout *)((char *)&itemMenu->layout), g_ItemMenuMpNoPart), (Vec2 *)&p);
            p.x -= g_LayoutTextScale.x * 0.5f;
            p.y += g_LayoutTextScale.y * 0.75f;
            LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuMpNoPart);
            memset(g_ItemDetailMpText, 0, 0x40);
            sprintf(g_ItemDetailMpText, s_fmt_02d_2, mp);
            Layout_DrawText((Layout *)((char *)&itemMenu->layout), (const Vec2 *)&p, &g_LayoutTextScale,
                g_ItemDetailMpText, c.word, 16, 3);
        } else
            Layout_ShowPart((Layout *)((char *)&itemMenu->layout), 0x1B, false);
    }
    if (itemMenu->helpTab == 0)
        Layout_SetPartNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuItemHelp00Part, 0x1350005);
    else if (itemMenu->helpTab == 1)
        Layout_SetPartNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuItemHelp00Part, 0x1350006);
}
