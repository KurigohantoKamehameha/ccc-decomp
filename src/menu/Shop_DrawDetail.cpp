#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/shop.h"
#include "game/equip_funcs.h"
#include "game/command_funcs.h"
#include "game/surface_funcs.h"
#include "game/item_funcs.h"
#include "game/shop_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
extern "C" {
extern const ScreenStateFunc Shop_UpdateItemList_method;
extern const ScreenStateFunc Shop_UpdateEquipList_method;
extern const char *g_ShopItemIcon04Part, *g_ShopEqpColonPart, *g_ShopFont08Part, *g_ShopFont09Part;
}

inline int NoAlpha(int c)
{
    return ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF);
}

inline int Fade(int c, int k)
{
    return ((k >> 24) & 0xFF) << 24 | ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF);
}

void Shop_DrawDetail(Shop *shop)
{
    for (int i = 0; i < 2; i++) {
        Surface *icon = &shop->effectIcons[i];
        Surface *mark = &shop->skillIcons[i];
        icon->color = NoAlpha(icon->color);
        mark->color = NoAlpha(mark->color);
    }
    if (!Shop_IsState(&shop->state, Shop_UpdateItemList_method) &&
        !Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
        return;
    ShopParams *params = &shop->params;
    int idx = params->row + params->scroll;
    Pos2W o(-8.0f, 0.0f);
    if (params->menuRow == 0) {
        char *e = 0;
        int n;
        if (params->selling == 0) {
            e = (char *)Shop_GetItemAt(shop, idx);
        } else if (params->selling == 1) {
            n = 0;
            Item_GetOwned(params->scroll + params->row, (const ItemParam **)&e, &n);
        }
        if (!e)
            return;
        Pos2W p(0.0f, 0.0f);
        Layout *layout = (Layout *)((char *)&shop->listLayout);
        Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopItemIcon04Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed(layout, g_ShopItemIcon04Part);
        for (int i = 0; i < 1; i++) {
            int id = -1;
            if (shop->helpTab == 0)
                id = 0x1340011;
            else if (shop->helpTab == 1)
                id = 0x1340012;
            Surface *mark = &shop->effectIcons[i];
            Surface_SetResource(mark, id);
            mark->color = Fade(mark->color, c.word);
            mark->pos = p;
            p.y += 19.0f;
        }
        if (shop->helpTab == 0) {
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, e + 0x64, (const Vec2 *)&o, 16, 3, -1, 0);
        } else if (shop->helpTab == 1) {
            const char *a = e + 0x94;
            const char *b = e + 0xC4;
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, a, (const Vec2 *)&o, 16, 3, -1, 0);
            o.y += 20.0f;
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, b, (const Vec2 *)&o, 16, 3, -1, 0);
        }
    } else if (params->menuRow == 1) {
        char *e = 0;
        int n;
        if (params->f5A) {
            if (params->fC == 0)
                e = (char *)Equip_GetSlot0();
            else if (params->fC == 1)
                e = (char *)Equip_GetSlot1();
        } else if (params->selling == 0) {
            e = (char *)Shop_GetEquipAt(shop, idx);
        } else if (params->selling == 1) {
            n = 0;
            Equip_GetOwned(params->scroll + params->row, (const EquipParam **)&e, (int)&n);
        }
        if (!e)
            return;
        int a = -1;
        int b = -1;
        Equip_GetEffectIcons((EquipParam *)e, shop->helpTab, &a, &b);
        if (shop->helpTab == 1) {
            Surface_SetResource(&shop->effectIcons[0], a);
            Surface_SetResource(&shop->effectIcons[1], b);
        } else {
            Surface_SetResource(&shop->effectIcons[0], b);
            Surface_SetResource(&shop->effectIcons[1], a);
        }
        int c = -1;
        int d = -1;
        Equip_GetSkillIcons((EquipParam *)e, shop->helpTab, (unsigned int *)&c, (unsigned int *)&d);
        Surface_SetResource(&shop->skillIcons[0], c);
        Surface_SetResource(&shop->skillIcons[1], d);
        if (shop->helpTab == 0) {
            const char *t = (const char *)Command_FormatBoostMp((EquipParam *)e);
            const char *x = 0;
            const char *y = 0;
            const char *z = 0;
            Equip_FormatEffectText((EquipParam *)e, (char **)&x, &y, &z);
            Layout *layout = (Layout *)((char *)&shop->listLayout);
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, t, (const Vec2 *)&o, 16, 3, -1, 0);
            Layout_DrawTextNamed(
                layout, g_ShopFont09Part, (const Vec2 *)&g_LayoutTextScale, x, (const Vec2 *)&o, 16, 3, -1, 0);
            o.y = 20.0f;
            t = (const char *)Equip_GetSkillName((EquipParam *)e);
            Equip_GetSkillTexts((EquipParam *)e, &x, &y, &z);
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, t, (const Vec2 *)&o, 16, 3, -1, 0);
            Layout_DrawTextNamed(
                layout, g_ShopFont09Part, (const Vec2 *)&g_LayoutTextScale, x, (const Vec2 *)&o, 16, 3, -1, 0);
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopItemIcon04Part), (Vec2 *)&p);
            LayoutColor c1 = Layout_GetPartColorNamed(layout, g_ShopItemIcon04Part);
            Pos2W q(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopEqpColonPart), (Vec2 *)&q);
            LayoutColor c2 = Layout_GetPartColorNamed(layout, g_ShopEqpColonPart);
            for (int i = 0; i < 2; i++) {
                Surface *icon = &shop->skillIcons[i];
                icon->color = Fade(icon->color, c2.word);
                icon->pos = q;
                q.y += 20.0f;
                Surface *mark = &shop->effectIcons[i];
                mark->color = Fade(mark->color, c1.word);
                mark->pos = p;
                p.y += 20.0f;
            }
        } else if (shop->helpTab == 1) {
            const char *a = e + 0x58;
            const char *b = e + 0x88;
            Layout *layout = (Layout *)((char *)&shop->listLayout);
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, a, (const Vec2 *)&o, 16, 3, -1, 0);
            o.y += 20.0f;
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, b, (const Vec2 *)&o, 16, 3, -1, 0);
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopItemIcon04Part), (Vec2 *)&p);
            LayoutColor c1 = Layout_GetPartColorNamed(layout, g_ShopItemIcon04Part);
            for (int i = 0; i < 1; i++) {
                Surface *mark = &shop->effectIcons[i];
                mark->color = Fade(mark->color, c1.word);
                mark->pos = p;
                p.y += 19.0f;
            }
        }
    }
}
