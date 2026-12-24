#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/scroll_bar_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/shop_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/selection_parts.h"

typedef union Color
{
    unsigned int word;
    unsigned char rgba[4];
} Color;

extern "C" void Layout_SetPartColor(Layout *, int, Color);

struct Menu {
    char pad[0x50];
    Layout icons;
    char widget[0x30];
    char list[0x160];
    Layout first;
    Layout second;
    char gap300[0x9B0];
    char sequence[0x14];

    struct Control {
        char pad[0x59];
        unsigned char active;
    } control;

    char gapD1E[0x12];
    char label[0x90];
    const char *part;

    void tint(Color color)
    {
        for (int i = 0; i < icons.partCount; ++i)
            Layout_SetPartColor(&icons, i, color);
    }
};

extern "C" const char *g_ShopShar32x3214Part;
extern "C" const char Shop_UpdateTopMenu_method[1], Shop_UpdateCategoryMenu_method[1], Shop_UpdateItemList_method[1],
    Shop_UpdateEquipList_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" int Shop_IsState(void *, const char *);
extern "C" void Layout_SetAllPartOffsets(Layout *, const Pos2 *);
extern "C" void MenuIndicator_Update(Layout *);
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_GetPartPos(Layout *, int, Pos2 *);

void Shop_Update(Menu *menu)
{
    Shop_CallState(menu->sequence, menu);
    FadeRect_Update((Rect *)menu->widget);
    Layout_Update(&menu->first);
    Layout_Update(&menu->second);
    PopupDialog_Update((SvtSelect *)menu->list);
    Color label = Layout_GetPartColorNamed(&menu->second, g_ShopShar32x3214Part);
    ScrollBar_SetAlphaFromColor((ScrollBar *)menu->label, label.word);
    Pos2 anchor(0.0f, 0.0f);
    Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, (int)g_ShopShar32x3214Part), &anchor);
    ScrollBar_SetPos(menu->label, &anchor);
    ScrollBar_Update((BarData *)menu->label);

    Pos2 pos(0.0f, 0.0f);
    Color color;
    color.word = 0;
    if (Shop_IsState(menu->sequence, Shop_UpdateTopMenu_method) ||
        Shop_IsState(menu->sequence, Shop_UpdateCategoryMenu_method)) {
        Layout_GetPartPos(&menu->first, Layout_FindPart(&menu->first, (int)menu->part), &pos);
        color = Layout_GetPartColorNamed(&menu->first, menu->part);
    } else if (Shop_IsState(menu->sequence, Shop_UpdateItemList_method) ||
               Shop_IsState(menu->sequence, Shop_UpdateEquipList_method)) {
        Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, (int)menu->part), &pos);
        pos.x -= 1.0f;
        color = Layout_GetPartColorNamed(&menu->second, menu->part);
    }
    Layout_SetAllPartOffsets(&menu->icons, &pos);
    MenuIndicator_Update(&menu->icons);
    menu->tint(color);
    Menu::Control *control = &menu->control;
    if (control->active == 1)
        Shop_Close();
}
