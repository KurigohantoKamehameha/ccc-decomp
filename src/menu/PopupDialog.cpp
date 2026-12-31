#include "game/addr.h"
#include "game/unsized.h"
#include "game/layout_part_pos.h"
#include "game/vfpu_funcs.h"
#include "game/popup_dialog.h"
#include "game/dialog_globals.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/mob.h"
#include "game/popup_dialog_funcs.h"
#include "game/popup_dialog_globals.h"
#include "game/save.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/vec_copy.h"
#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

extern "C" {
extern const char s_shar_32x32_00_2[UNSIZED], s_shar_32x32_01_2[UNSIZED], s_shar_32x32_02_2[UNSIZED],
    s_shar_32x32_03[UNSIZED], s_shar_32x32_04[UNSIZED], s_shar_32x32_05[UNSIZED], s_shar_csr_00[UNSIZED];
}

PopupDialog *PopupDialog_Ctor(PopupDialog *dialog)
{
    FileBuf_Ctor((FileRef *)dialog);
    Layout_Init(&dialog->layout);
    Layout_Ctor(&dialog->indicator);
    dialog->offset.x = 0;
    dialog->offset.y = 0;
    dialog->noPause = 0;
    dialog->mode = -1;
    dialog->state = 0;
    dialog->choice = -1;
    dialog->yesSound = 3;
    dialog->noSound = -1;
    dialog->fade = 0;
    dialog->layer = 1;
    dialog->icon1 = -1;
    dialog->icon2 = -1;
    dialog->hideDim = 0;
    dialog->motionStarted = 0;
    for (int i = 0; i < 6; i++)
        dialog->messages[i] = 0;
    FileRef_Set(dialog, *(int *)g_DialogText, *(int *)g_DialogTextSize);
    return dialog;
}

PopupDialog *PopupDialog_CtorEx(PopupDialog *dialog, int mode, int noPause)
{
    FileBuf_Ctor((FileRef *)dialog);
    Layout_Init(&dialog->layout);
    Layout_Ctor(&dialog->indicator);
    dialog->offset.x = 0;
    dialog->offset.y = 0;
    dialog->noPause = 0;
    dialog->mode = -1;
    dialog->state = 0;
    dialog->choice = -1;
    dialog->yesSound = 3;
    dialog->noSound = -1;
    dialog->fade = 0;
    dialog->layer = 1;
    dialog->icon1 = -1;
    dialog->icon2 = -1;
    dialog->hideDim = 0;
    dialog->motionStarted = 0;
    for (int i = 0; i < 6; i++)
        dialog->messages[i] = 0;
    FileRef_Set(dialog, *(int *)g_DialogText, *(int *)g_DialogTextSize);
    PopupDialog_SetNoPause(dialog, noPause);
    PopupDialog_SetMode(dialog, mode);
    return dialog;
}

void PopupDialog_Dtor(PopupDialog *dialog, int flags)
{
    if (!dialog)
        return;
    Layout_Dtor(&dialog->indicator, 2);
    Layout_Delete(&dialog->layout, 2);
    FileBuf_Dtor((Addr)dialog, 2);
    if (flags & 1)
        Mem_Free(dialog);
}

void PopupDialog_SetText(PopupDialog *dialog, const char *text, int index)
{
    if (text && index >= 0 && index < 6) {
        dialog->messages[index] = (char *)text;
        if (!dialog->state) {
            Layout_Setup(&dialog->layout, 0x41E, 0x41E, -1, 0, 0);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_00_2, 0x134000C);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_01_2, 0x1340056);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_02_2, 0x134000C);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_03, 0x134000C);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_04, 0x1340056);
            Layout_SetPartNamed(&dialog->layout, s_shar_32x32_05, 0x134000C);
            Layout_ShowPartNamed(&dialog->layout, s_shar_csr_00, 0);
            if (dialog->mode == 3 || dialog->mode == 4 || dialog->mode == 5 || dialog->mode == 6)
                MenuIndicator_Init(&dialog->indicator);
            dialog->motionStarted = 0;
            dialog->state = 1;
            dialog->choice = dialog->mode == 3 || dialog->mode == 5 ? 0 : 1;
            dialog->fade = 0.05f;
            if (!dialog->noPause)
                (*(int *)&g_GameState) = 1;
        }
        if (dialog->mode == 3 || dialog->mode == 4 || dialog->mode == 5 || dialog->mode == 6)
            Layout_ClearFlags(&dialog->indicator, g_LayoutHidden);
        else
            Layout_SetFlags(&dialog->indicator, g_LayoutHidden);
    }
}

void PopupDialog_SetNoPause(PopupDialog *dialog, int noPause)
{
    dialog->noPause = noPause;
}

void PopupDialog_SetMode(PopupDialog *dialog, int mode)
{
    if (dialog->mode == mode)
        return;
    dialog->mode = mode;
    switch (dialog->mode) {
    case 0:
        dialog->choice = -1;
        break;
    case 1:
        dialog->choice = -1;
        break;
    case 2:
        dialog->choice = -1;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        dialog->choice = dialog->mode != 3;
        FileRef_Set(dialog, (*(int *)g_DialogText), (*(int *)g_DialogTextSize));
        break;
    }
}

void PopupDialog_SetLayer(PopupDialog *dialog, int layer)
{
    dialog->layer = layer < 0 ? 0 : layer;
}

void PopupDialog_SetHideDim(PopupDialog *dialog, unsigned char hideDim)
{
    dialog->hideDim = hideDim;
}

void PopupDialog_SetState(PopupDialog *dialog, int state)
{
    dialog->state = state;
}

int PopupDialog_IsOpen(PopupDialog *dialog)
{
    return (dialog->state != 0);
}

int PopupDialog_Close(PopupDialog *dialog)
{
    int result = Layout_Release(&dialog->layout);
    dialog->state = 0;
    return result;
}

inline Pos2W operator+(const Pos2W &a, const Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

inline Pos2W &operator+=(Pos2W &pos, const Pos2W &offset)
{
    pos = pos + offset;
    return pos;
}

inline LayoutColor GetPartColor(Layout *layout, const char *part)
{
    return Layout_GetPartColorNamed(layout, part);
}

void PopupDialog_PositionIcons(PopupDialog *dialog)
{
    if (dialog->mode == 3 || dialog->mode == 4 || dialog->mode == 5 || dialog->mode == 6) {
        Pos2W pos(0.0f, 0.0f);
        Layout_ReadPartPos(&dialog->layout, g_PopupDialogSharCsr00Part, pos);
        Pos2W shift(0.0f, 0.0f);
        if (dialog->choice == 1)
            shift.y = 20.0f;
        Layout_SetPartOffsetNamed(&dialog->layout, s_shar_32x32_02_2, (const Vec2 *)&shift);
        GetPartColor(&dialog->layout, g_PopupDialogSharCsr00Part);
        Layout_SetPriority(&dialog->indicator, 14);
        Layout_SetLayer(&dialog->indicator, dialog->layer);
        pos += shift;
        pos += (*(Pos2W *)&dialog->offset);
        *(Pos2W *)&dialog->indicator.pos = pos;
    }
}

struct PopupDialogView : PopupDialog {
    int Se() const { return choice == 0 ? (yesSound >= 0 ? yesSound : 3) : (noSound >= 0 ? noSound : 3); }
};

inline int Pressed(int se)
{
    int isPressed = MenuInput_IsCirclePressed(se);
    return isPressed;
}

static inline void PlayOpenMotion(PopupDialogView *view)
{
    if (!view->motionStarted) {
        switch (view->mode) {
        case 0:
        case 1:
        case 2:
            Layout_PlayMotion(&view->layout, 0, 1, 0);
            view->motionStarted = true;
            break;
        case 3:
        case 4:
            Layout_PlayMotion(&view->layout, 1, 1, 0);
            view->motionStarted = true;
            break;
        case 5:
        case 6:
            Layout_PlayMotion(&view->layout, 2, 1, 0);
            view->motionStarted = true;
            break;
        }
    } else {
        switch (view->mode) {
        case 0:
        case 1:
        case 2:
            if (Layout_IsMotionStopAt(&view->layout, 0) == 1)
                view->state = 2;
            break;
        case 3:
        case 4:
            if (Layout_IsMotionStopAt(&view->layout, 1) == 1)
                view->state = 2;
            break;
        case 5:
        case 6:
            if (Layout_IsMotionStopAt(&view->layout, 2) == 1)
                view->state = 2;
            break;
        }
        view->fade += 0.25f;
        if (!(view->fade < 1.0f))
            view->fade = 1.0f;
    }
}

void PopupDialog_Update(SvtSelect *svtSelect)
{
    PopupDialogView *view = (PopupDialogView *)svtSelect;
    if (view->mode != -1) {
        switch (view->state) {
        case 1:
            PlayOpenMotion(view);
            break;
        case 2:
            if (view->mode == 3 || view->mode == 4 || view->mode == 5 || view->mode == 6) {
#ifdef CCC_PORT
                MenuPointer_ReportList(&view->choice, view->choice, 2, view->choice, 2);
#endif
                if (MenuInput_IsUpDownPressed())
                    view->choice = view->choice == 0;
                else if (MenuInput_IsCrossPressed(1))
                    view->choice = 1;
            }
            if (view->mode != 0) {
                int hit;
                if (view->mode == 3 || view->mode == 4 || view->mode == 5 || view->mode == 6)
                    hit = Pressed(-1);
                else
                    hit = MenuInput_IsCirclePressed(-1);
                if (hit) {
                    if (view->mode == 3 || view->mode == 4 || view->mode == 5 || view->mode == 6)
                        Se_Play(view->Se());
                    else
                        Se_Play(SE_CONFIRM);
                    view->motionStarted = false;
                    view->state = 3;
                }
            }
            break;
        case 3:
            view->fade -= 0.25f;
            if (view->fade <= 0.05f)
                view->fade = 0.0f;
            if (!view->motionStarted) {
                switch (view->mode) {
                case 0:
                case 1:
                case 2:
                    Layout_PlayMotion(&view->layout, 0, 1, 1);
                    break;
                case 3:
                case 4:
                    Layout_PlayMotion(&view->layout, 1, 1, 1);
                    break;
                case 5:
                case 6:
                    Layout_PlayMotion(&view->layout, 2, 1, 1);
                    break;
                }
                view->motionStarted = true;
            } else if (Layout_IsMotionStop(&view->layout) == 1) {
                view->motionStarted = false;
                if (view->noPause == 0)
                    g_GameState.pauseMode = 0;
                for (int i = 5; i >= 0; i--)
                    view->messages[i] = 0;
                view->state = 0;
                MenuIndicator_Release(&view->indicator);
                Layout_Release(&view->layout);
            }
            break;
        }
        PopupDialog_PositionIcons(view);
        Layout_Update(&view->layout);
        MenuIndicator_Update(&view->indicator);
    }
}
