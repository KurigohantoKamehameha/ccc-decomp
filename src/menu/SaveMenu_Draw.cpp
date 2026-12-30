#include "game/system_dialog_funcs.h"
#include "game/layout_funcs.h"
#include "game/types.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/save_menu.h"
#include "game/fade_rect_funcs.h"
#include "game/chunk_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/selection_parts.h"
#include "game/layout_globals.h"
#include "game/system_dialog_globals.h"
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"

inline bool IsGray(LayoutColor color)
{
    return color.rgba[0] == 0x96 && color.rgba[1] == 0x96 && color.rgba[2] == 0x96;
}

extern "C" {
extern const char *const g_SaveMenuSelectedParts[5], *const g_SaveMenuParts[5];
extern const char s_stm_cgr_00_00[1], s_font_00_6[1];

void SaveMenu_Draw(SaveMenu *menu)
{
    if (menu->mode == 4)
        FadeRect_Draw(&menu->fade);
    int *sel = &menu->params.cursor;
    unsigned int i = 0;
    while (i <= 4) {
        if (i == *sel) {
            const char *name = g_SaveMenuSelectedParts[i];
            LayoutColor c = Layout_GetPartColorNamed(&menu->layout, name);
            if (!(c.rgba[0] == 0x96 && c.rgba[1] == 0x96 && c.rgba[2] == 0x96)) {
                c.rgba[0] = 0xD;
                c.rgba[1] = 0x30;
                c.rgba[2] = 0x48;
                Layout_SetPartColorNamed(&menu->layout, name, c);
            }
            break;
        }
        ++i;
    }
    for (unsigned int i = 0; i <= 4; ++i) {
        if (i == *sel) {
            const char *name = g_SaveMenuParts[i];
            LayoutColor c = Layout_GetPartColorNamed(&menu->layout, name);
            if (!(c.rgba[0] == 0x96 && c.rgba[1] == 0x96 && c.rgba[2] == 0x96)) {
                c.rgba[0] = 0xD;
                c.rgba[1] = 0x30;
                c.rgba[2] = 0x48;
                Layout_SetPartColorNamed(&menu->layout, name, c);
            }
            break;
        }
    }
    Layout_Draw(&menu->layout);
    PopupDialog_Draw(&menu->dialog);
    Layout_SetPriority(&menu->indicator, 0xE);
    Layout_SetLayer(&menu->indicator, Layout_GetLayer(&menu->layout));
    MenuIndicator_Draw(&menu->indicator);
    if (g_SystemDialog && !SystemDialog_IsBusy(g_SystemDialog)) {
        int k = *sel;
        Vec2A p;
        LayoutColor c =
            Layout_GetPartRgbOverride(&menu->layout, Layout_FindPart((Layout *)(&menu->layout), s_stm_cgr_00_00));
        if (c.rgba[0] == 0x96 && c.rgba[1] == 0x96 && c.rgba[2] == 0x96 && k == 0)
            k = 5;
        if (SaveMenu_HasTwoEntries(menu) && k == 1)
            k = 2;
        const char *text = (const char *)Chunk_Find(((char *)&menu->text), k);
        p.y = 0;
        p.x = -g_LayoutTextOffsetY;
        Vec2A *pPtr = &p;
        Layout_DrawTextNamed(
            &menu->layout, s_font_00_6, (const Vec2 *)&g_LayoutTextScale, text, (const Vec2 *)pPtr, 0, 3, -1, false);
    }
}
}
