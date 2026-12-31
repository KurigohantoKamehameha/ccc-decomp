#include "game/unsized.h"
#include "game/layout_part_pos.h"
#include "game/advice_funcs.h"
#include "game/choice_funcs.h"
#include "game/day_end_funcs.h"
#include "game/day_result_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/menu_funcs.h"
#include "game/menu_globals.h"
#include "game/menu_indicator_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/osioki_funcs.h"
#include "game/poem_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/progress_funcs.h"
#include "game/reizyu_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/sg_dir_funcs.h"
#include "game/sg_funcs.h"
#include "game/staff_roll_funcs.h"
#include "game/svt_select_funcs.h"
#include "game/ui_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

extern "C" {
extern char s_shar_32x32_00_5[UNSIZED];
}

void MenuIndicator_Init(Layout *indicator)
{
    Layout_Setup(indicator, 0x40A, 0x40A, 0x134, 0, 0);
    Layout_SetPart(indicator, 0, 0x134000F);
    Layout_TryPlayMotion(indicator, 0, 1, 0);
    Layout_SetLayer(indicator, 0);
    Layout_SetPriority(indicator, 0xE);
}

void MenuIndicator_Release(Layout *layout)
{
    struct Vec4 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    Layout_SetAllPartOffsets(layout, (const Vec2 *)&zero);
    Layout_Release(layout);
}

void MenuIndicator_Update(Layout *layout)
{
    Layout_Update(layout);
}

void MenuIndicator_Draw(Layout *layout)
{
    Layout_Draw(layout);
#ifdef CCC_PORT
    MenuPointer_ReportIndicator(layout);
#endif
}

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
    Layout_ReadPartPos(&panel->layout, g_MenuCursorPart, pos);
    float y = pos.y + *row * 21.0f;
    panel->positionAndTint(color, pos, y);
    *(Pos2 *)&panel->icons.pos = pos;
    if (panel->active == 1)
        SaveMenu_Close();
}

int Ui_AreAllDone(void)
{
    if ((Poem_IsOpen() == 0) && (NameEntry_IsOpen() == 0) && (SvtSelect_IsDone() != 0) && (DayResult_GetState() == 0) &&
        (Sg_IsDone() != 0) && (SgDir_IsDone() != 0) && (DayEnd_IsDone() != 0) && (Advice_IsDone() != 0) &&
        (Progress_IsDone() != 0) && (Reizyu_IsOpen() == 0) && (StaffRoll_IsDone() != 0) && (Choice_IsActive() == 0) &&
        (Osioki_IsBusy() == 0)) {
        return 1;
    }
    return 0;
}
