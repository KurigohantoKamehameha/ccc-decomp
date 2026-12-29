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

extern "C" {
extern Pos2 *Vfpu_Vec2Add(Pos2 *, const Pos2 *, const Pos2 *);
extern const char s_shar_32x32_00_2[1], s_shar_32x32_01_2[1], s_shar_32x32_02_2[1], s_shar_32x32_03[1],
    s_shar_32x32_04[1], s_shar_32x32_05[1], s_shar_csr_00[1];
}

PopupDialog *PopupDialog_Ctor(PopupDialog *self)
{
    int i;
    PopupDialog *popupDialog;
    FileBuf_Ctor((FileRef *)self);
    Layout_Init(&self->layout);
    Layout_Ctor(&self->indicator);
    self->offset.x = 0;
    self->offset.y = 0;
    self->noPause = 0;
    self->mode = -1;
    self->state = 0;
    self->choice = -1;
    self->yesSound = 3;
    self->noSound = -1;
    self->fade = 0;
    self->layer = 1;
    self->icon1 = -1;
    self->icon2 = -1;
    self->hideDim = 0;
    self->motionStarted = 0;
    i = 0;
    popupDialog = self;
    do {
        popupDialog->messages[0] = 0;
        ++i;
        popupDialog = (PopupDialog *)((char *)popupDialog + 4);
    } while (i < 6);
    FileRef_Set(self, (*(int *)g_DialogText), (*(int *)g_DialogTextSize));
    return self;
}

PopupDialog *PopupDialog_CtorEx(PopupDialog *self, int mode, int arg)
{
    int i;
    PopupDialog *popupDialog;
    FileBuf_Ctor((FileRef *)self);
    Layout_Init(&self->layout);
    Layout_Ctor(&self->indicator);
    self->offset.x = 0;
    self->offset.y = 0;
    self->noPause = 0;
    self->mode = -1;
    self->state = 0;
    self->choice = -1;
    self->yesSound = 3;
    self->noSound = -1;
    self->fade = 0;
    self->layer = 1;
    self->icon1 = -1;
    self->icon2 = -1;
    self->hideDim = 0;
    self->motionStarted = 0;
    i = 0;
    popupDialog = self;
    do {
        popupDialog->messages[0] = 0;
        ++i;
        popupDialog = (PopupDialog *)((char *)popupDialog + 4);
    } while (i < 6);
    FileRef_Set(self, (*(int *)g_DialogText), (*(int *)g_DialogTextSize));
    PopupDialog_SetNoPause(self, arg);
    PopupDialog_SetMode(self, mode);
    return self;
}

void PopupDialog_Dtor(PopupDialog *dialog, int flags)
{
    if (!dialog)
        return;
    Layout_Dtor(&dialog->indicator, 2);
    Layout_Delete(&dialog->layout, 2);
    FileBuf_Dtor((int)dialog, 2);
    if (flags & 1)
        Mem_Free(dialog);
}

void PopupDialog_SetText(PopupDialog *dialog, const char *item, int index)
{
    if (item && index >= 0 && index < 6) {
        dialog->messages[index] = (char *)item;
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

void PopupDialog_SetMode(PopupDialog *menu, int mode)
{
    if (menu->mode == mode)
        return;
    menu->mode = mode;
    switch (menu->mode) {
    case 0:
        menu->choice = -1;
        break;
    case 1:
        menu->choice = -1;
        break;
    case 2:
        menu->choice = -1;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        menu->choice = menu->mode != 3;
        FileRef_Set(menu, (*(int *)g_DialogText), (*(int *)g_DialogTextSize));
        break;
    }
}

void PopupDialog_SetLayer(PopupDialog *dialog, int arg1)
{
    int var_a1;

    var_a1 = arg1;
    if (var_a1 < 0) {
        var_a1 = 0;
    }
    dialog->layer = var_a1;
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

inline Pos2 operator+(const Pos2 &a, const Pos2 &b)
{
    Pos2 r;
    Vfpu_Vec2Add(&r, &a, &b);
    return r;
}

inline Pos2 &operator+=(Pos2 &pos, const Pos2 &offset)
{
    pos = pos + offset;
    return pos;
}

inline LayoutColor GetPartColor(Layout *layout, const char *part)
{
    return Layout_GetPartColorNamed(layout, part);
}

void PopupDialog_PositionIcons(PopupDialog *panel)
{
    if (panel->mode == 3 || panel->mode == 4 || panel->mode == 5 || panel->mode == 6) {
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(
            &panel->layout, Layout_FindPart(&panel->layout, (int)(g_PopupDialogSharCsr00Part)), (Vec2 *)&pos);
        Pos2 shift(0.0f, 0.0f);
        if (panel->choice == 1)
            shift.y = 20.0f;
        Layout_SetPartOffsetNamed(&panel->layout, s_shar_32x32_02_2, (const Vec2 *)&shift);
        GetPartColor(&panel->layout, g_PopupDialogSharCsr00Part);
        Layout_SetPriority(&panel->indicator, 14);
        Layout_SetLayer(&panel->indicator, panel->layer);
        pos += shift;
        pos += (*(Pos2 *)&panel->offset);
        *(Pos2 *)&panel->indicator.pos = pos;
    }
}

struct PopupDialogView : PopupDialog {
    int Se() const { return choice == 0 ? (yesSound >= 0 ? yesSound : 3) : (noSound >= 0 ? noSound : 3); }
};

inline int Pressed(int n)
{
    int r = MenuInput_IsCirclePressed(n);
    return r;
}

void PopupDialog_Update(SvtSelect *svtSelect)
{
    PopupDialogView *view = (PopupDialogView *)svtSelect;
    if (view->mode != -1) {
        switch (view->state) {
        case 1:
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
            break;
        case 2:
            if (view->mode == 3 || view->mode == 4 || view->mode == 5 || view->mode == 6) {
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
