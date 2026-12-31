#include "game/ref.h"
#include "game/layout_part_pos.h"
#include "game/equip_menu.h"
#include "game/panel_surface.h"
#include "game/scroll_bar.h"
#include "game/actor_kinds.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/item_param.h"
#include "game/vec_copy.h"
#include "game/actor_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/number_funcs.h"
#include "game/equip_menu_funcs.h"
#include "game/chara_funcs.h"
#include "game/equip_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_parts.h"
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/dungeon_menu_globals.h"
#include "game/equip_globals.h"
#include "game/equip_menu_globals.h"
#include "game/layout_globals.h"
#include "game/shop_globals.h"
#include "game/surface_globals.h"
#include "game/text_globals.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

extern "C" {
extern const ScreenStateFunc EquipMenu_UpdateMain_method;
extern REF(const char) g_EquipMenuFont00Part;
extern REF(const char) g_EquipMenuEquioIcon00Part;
extern REF(const char) g_EquipMenuFont03Part;
extern REF(const char) g_EquipMenuSharX00Part2;
extern REF(const char) g_EquipMenuSharNo0100Part;
extern REF(const char) g_EquipMenuEquipIcon03Part;
extern REF(const char) g_EquipEmptyText;
extern REF(const char) g_EquipMenuFont01Part;
extern REF(const char) g_EquipMenuFont02Part;
extern REF(const char) g_EquipMenuSharNo0600Part;
extern REF(const char) g_EquipMenuSharNo0601Part;
}

inline void SetColor(Surface *surface, int color)
{
    surface->color = color;
}

inline void SetRgbBytes(LayoutColor &color, int red, int green, int blue)
{
    color.r = red;
    color.g = green;
    color.b = blue;
}

inline void SetRgb(LayoutColor &color, unsigned int rgb)
{
    SetRgbBytes(color, rgb & 0xFF, (rgb >> 8) & 0xFF, (rgb >> 16) & 0xFF);
}

inline bool IsSlotSelected(const EquipMenuParams &params, int slot)
{
    return params.slot == slot;
}

inline Pos2 Size9()
{
    Pos2 r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

static inline void DrawEquippedName(EquipMenu *menu, Pos2 &pos, const LayoutColor &color, const EquipMenuParams &params)
{
    if (params.slot == 0) {
        const char *name = g_EquipSlotEmptyText;
        EquipEntry *entry = (EquipEntry *)Equip_GetSlot0();
        unsigned int rgba = color.word;
        if (entry) {
            name = ((char *)&entry->param.name);
            menu->listIcons[0].Show();
            if (Equip_IsEquipped(entry))
                menu->listEquippedMarks[0].Show();
        }
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, &g_LayoutTextScale, name, rgba, 0, 3);
    } else if (params.slot == 1) {
        const char *name = g_EquipSlotEmptyText;
        EquipEntry *entry = (EquipEntry *)Equip_GetSlot1();
        unsigned int rgba = color.word;
        if (entry) {
            name = ((char *)&entry->param.name);
            menu->listIcons[0].Show();
            if (Equip_IsEquipped(entry))
                menu->listEquippedMarks[0].Show();
        }
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, &g_LayoutTextScale, name, rgba, 0, 3);
    }
}

static inline void DrawSlotNames(EquipMenu *menu, const EquipMenuParams &params, Pos2 &offset)
{
    bool on = false;
    int motion = menu->layout.motion;
    if (motion == 5 || motion == 6 || motion == 7)
        on = true;
    EquipEntry *slot0 = (EquipEntry *)Equip_GetSlot0();
    const char *name0 = g_EquipEmptyText;
    if (slot0)
        name0 = ((char *)&slot0->param.name);
    Layout_DrawTextNamed(&menu->layout, g_EquipMenuFont01Part, &g_LayoutTextScale, name0, (const Vec2 *)&offset, 0, 3,
        0xFF4C4C06, on ? IsSlotSelected(params, 0) : false);
    EquipEntry *slot1 = (EquipEntry *)Equip_GetSlot1();
    const char *name1 = g_EquipEmptyText;
    if (slot1)
        name1 = ((char *)&slot1->param.name);
    Layout_DrawTextNamed(&menu->layout, g_EquipMenuFont02Part, &g_LayoutTextScale, name1, (const Vec2 *)&offset, 0, 3,
        0xFF4C4C06, on ? IsSlotSelected(params, 1) : false);
    if (params.slot == 0)
        EquipMenu_DrawDetail(menu, (EquipParam *)slot0);
    else if (params.slot == 1)
        EquipMenu_DrawDetail(menu, (EquipParam *)slot1);
}

static inline void DrawMpPreview(
    EquipMenu *menu, EquipEntry *entry, const EquipMenuParams &params, const int &maxMp, Pos2 &pos, LayoutColor &color)
{
    EquipMenu_DrawNumber(menu, (const Vec2 *)&pos, maxMp, color.word);
    int newMp = 0;
    if (entry) {
        if (params.slot == 0)
            newMp = Equip_GetBoostedMpSlot0(entry);
        else
            newMp = Equip_GetBoostedMpSlot1(entry);
    }
    Layout_ReadPartPos(&menu->layout, g_EquipMenuSharNo0601Part, pos);
    pos.x -= 12.0f;
    color = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuSharNo0601Part);
    if (!Equip_IsEquipped(entry)) {
        if (newMp < maxMp)
            SetRgb(color, g_StatUpColor.word);
        else if (maxMp < newMp)
            SetRgb(color, g_StatDownColor.word);
    }
    EquipMenu_DrawNumber(menu, (const Vec2 *)&pos, newMp, color.word);
}

static inline void DrawIconsAndDialog(EquipMenu *menu)
{
    for (int i = 0; i < 5; i++)
        menu->countMarks[i].Draw();
    for (int i = 0; i < 2; i++) {
        menu->slotIcons[i].Draw();
        menu->slotEquippedMarks[i].Draw();
    }
    for (int i = 0; i < 2; i++)
        menu->effectIcons[i].Draw();
    for (int i = 0; i < 6; i++) {
        menu->listIcons[i].Draw();
        menu->listEquippedMarks[i].Draw();
    }
    for (int i = 0; i < 2; i++)
        menu->skillIcons[i].Draw();
    PopupDialog_Draw(&menu->dialog);
}

static inline void PlaceListRow(EquipMenu *menu, Pos2 &namePos, Pos2 &markPos, const Pos2 &iconPos,
    const LayoutColor &color, const int &i, const unsigned int &textColor)
{
    namePos.y += 21.0f;
    menu->countMarks[i].Show();
    *(Pos2 *)&menu->countMarks[i].pos = markPos;
    SetColor(&menu->countMarks[i], textColor);
    markPos.y += 21.0f;
    *(Pos2 *)&menu->listIcons[i + 1].pos = iconPos;
    *(Pos2 *)&menu->listEquippedMarks[i + 1].pos = iconPos;
    SetColor(&menu->listIcons[i + 1], color.word);
    SetColor(&menu->listEquippedMarks[i + 1], color.word);
    menu->listIcons[i + 1].Show();
}

static inline void HideListRows(EquipMenu *menu)
{
    for (int i = 0; i < 5; i++)
        menu->countMarks[i].Hide();
    for (int i = 1; i < 6; i++) {
        menu->listIcons[i].Hide();
        menu->listEquippedMarks[i].Hide();
    }
}

void EquipMenu_Draw(EquipMenu *menu)
{
#ifdef CCC_PORT
    WidePlace page(LABEL_MENU_NUMBERS);
#endif
    if (EquipMenu_IsState(&menu->state, EquipMenu_UpdateMain_method)) {
        EquipEntry *selected = 0;
        Pos2 pos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuFont00Part, pos);
        pos.x -= 8.0f;
        LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuFont00Part);
        menu->listIcons[0].Hide();
        menu->listEquippedMarks[0].Hide();
        Pos2 iconPos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuEquioIcon00Part, iconPos);
        LayoutColor iconColor = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuEquioIcon00Part);
        *(Pos2 *)&menu->listIcons[0].pos = iconPos;
        *(Pos2 *)&menu->listEquippedMarks[0].pos = iconPos;
        SetColor(&menu->listIcons[0], iconColor.word);
        SetColor(&menu->listEquippedMarks[0], iconColor.word);
        EquipMenuParams slotParams = menu->params;
        DrawEquippedName(menu, pos, color, slotParams);
        EquipMenuParams listParams = menu->params;
        HideListRows(menu);
        Pos2 namePos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuFont03Part, namePos);
        namePos.x -= 8.0f;
        LayoutColor nameColor = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuFont03Part);
        Pos2 markPos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuSharX00Part2, markPos);
        Pos2 countPos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_EquipMenuSharNo0100Part, countPos);
        countPos.x += g_SmallDigitWidth;
        countPos.y -= 2.0f;
        LayoutColor countColor = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuSharNo0100Part);
        EquipEntry items[5];
        int count = Equip_ListOwned(items, 5, listParams.scroll);
        if (count <= 0) {
            Layout_DrawText(
                &menu->layout, (const Vec2 *)&namePos, &g_LayoutTextScale, "-NO DATA-", nameColor.word, 0, 3);
        } else {
            Pos2 rowIconPos(0.0f, 0.0f);
            Layout_ReadPartPos(&menu->layout, g_EquipMenuEquipIcon03Part, rowIconPos);
            LayoutColor rowIconColor = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuEquipIcon03Part);
            for (int i = 0; i < count && i < 5; i++) {
                unsigned int textColor = nameColor.word;
                if (i == listParams.row)
                    textColor = ((nameColor.a << 24) | 0x4C4C06);
                Layout_DrawText(
                    &menu->layout, (const Vec2 *)&namePos, &g_LayoutTextScale, items[i].param.name, textColor, 0, 3);
                PlaceListRow(menu, namePos, markPos, rowIconPos, rowIconColor, i, textColor);
                if (!Equip_IsNotEquipped(&items[i]))
                    menu->listEquippedMarks[i + 1].Show();
                rowIconPos.y += 21.0f;
                int owned = items[i].count;
                unsigned int numberColor = countColor.word;
                if (i == listParams.row)
                    numberColor = ((countColor.a << 24) | 0x4C4C06);
                Pos2 digitSize;
                Number_DrawEx((int *)g_EquipDigitImages, (Vec2A *)(&(digitSize = Size9())), (Vec2A *)&countPos, owned,
                    1, 1, numberColor, 1, 15, 0, 0);
                countPos.y += 21.0f;
            }
            if (EquipMenu_IsSecondListSelected(menu)) {
                selected = &items[listParams.row];
                EquipMenu_DrawDetail(menu, (EquipParam *)selected);
            }
        }
        if (EquipMenu_IsFirstListSelected(menu) == 1) {
            EquipMenuParams params = menu->params;
            Pos2 nameOffset(-8.0f, 0.0f);
            DrawSlotNames(menu, params, nameOffset);
        }
        if (EquipMenu_IsSecondListSelected(menu) == 1) {
            EquipMenuParams params = menu->params;
            int maxMp = 0;
            Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
            if (player)
                maxMp = Chara_GetMaxMp(player);
            Pos2 q(0.0f, 0.0f);
            Layout_ReadPartPos(&menu->layout, g_EquipMenuSharNo0600Part, q);
            q.x -= 12.0f;
            LayoutColor textColor = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuSharNo0600Part);
            DrawMpPreview(menu, selected, params, maxMp, q, textColor);
        }
    }
    Layout_Draw(&menu->layout);
    {
        const char *name = g_EquipMenuSharCsr00Part;
        if (!EquipMenu_IsSecondListSelected(menu))
            name = g_EquipMenuCsl01Part;
        Pos2 cursorPos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, name, cursorPos);
        LayoutColor cursorColor = Layout_GetPartColorNamed(&menu->layout, name);
        *(Pos2 *)&menu->indicator.pos = cursorPos;
        SetAllPartAlpha(&menu->indicator, cursorColor);
        MenuIndicator_Draw(&menu->indicator);
        LayoutColor barColor = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuScrollbarPart);
        ScrollBar_SetAlphaFromColor(&menu->scrollBar, barColor.word);
        ScrollBar_Draw(&menu->scrollBar);
    }
    DrawIconsAndDialog(menu);
}
