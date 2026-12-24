#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/fade_rect_funcs.h"
#include "game/menu_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/save_menu_funcs.h"

struct Panel {
    char pad[0x50];
    Layout layout;
    Layout icons;
    char widget[0x3C];
    char sequence[0x14];
    int row;
    char gap5[12];
    char list[0x130];
    int mode;
    char gap6[0x14];
    unsigned char active;

    void positionAndTint(LayoutColor color, Pos2 &point, float y)
    {
        int i = 0;
        int count = icons.partCount;
        point.y = y;
        if (i < count)
            do {
                Layout_SetPartAlpha(&icons, i, color);
                ++i;
            } while (i < icons.partCount);
    }
};

extern "C" char s_shar_32x32_00_5[1];
extern "C" const char *g_MenuCursorPart;

void Menu_UpdateRowIcons(Panel *panel)
{
    SaveMenu_CallState(panel->sequence, (SaveMenu *)panel);
    if (panel->mode == 4)
        FadeRect_Update((Rect *)panel->widget);
    Layout_Update(&panel->layout);
    PopupDialog_Update((SvtSelect *)panel->list);
    MenuIndicator_Update(&panel->icons);
    int *row = &panel->row;
    LayoutColor color = Layout_GetPartColorNamed(&panel->layout, s_shar_32x32_00_5);
    Pos2 pos(0.0f, 0.0f);
    Layout_GetPartPos(&panel->layout, Layout_FindPart(&panel->layout, g_MenuCursorPart), (Vec2 *)&pos);
    float y = pos.y + *row * 21.0f;
    panel->positionAndTint(color, pos, y);
    *(Pos2 *)&panel->icons.pos = pos;
    if (panel->active == 1)
        SaveMenu_Close();
}
