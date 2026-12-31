#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/skill_icon.h"
#include "game/field_funcs.h"
#include "game/field_scene.h"
#include "game/game_ui_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/screen_state.h"
#include "game/skill_icon_funcs.h"
#include "game/skill_icon_globals.h"
#include "game/skill_icon_state_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/ui_funcs.h"

extern "C" {
extern const ScreenStateFunc g_SkillIconStateNone;
void SkillIconState_Ctor(void *);
extern char s_interface_cmn_i_con_ski_dat[UNSIZED];
}

bool SkillIcon_Create(void)
{
    if (!g_SkillIcon) {
        SkillIcon *icon = 0;
        SkillIcon *created = (SkillIcon *)Mem_New(0xD0);
        if (created) {
            SkillIcon_Ctor(created);
            icon = created;
        }
        g_SkillIcon = icon;
        g_SkillIconText.data = 0;
        g_SkillIconText.size = 0;
    }
    return g_SkillIcon != 0;
}

Addr SkillIcon_Get(void)
{
    return (Addr)g_SkillIcon;
}

void SkillIcon_ScriptShow(SkillIcon *icon)
{
    icon->flags |= SKILL_ICON_SCRIPT_SHOWS;
}

void SkillIcon_ScriptHide(SkillIcon *icon)
{
    icon->flags = (icon->flags & ~SKILL_ICON_SCRIPT_SHOWS) | SKILL_ICON_SCRIPT_HIDES;
}

void SkillIcon_FieldShow(SkillIcon *icon)
{
    icon->flags |= SKILL_ICON_FIELD_SHOWS;
}

void SkillIcon_FieldHide(SkillIcon *icon)
{
    icon->flags |= SKILL_ICON_FIELD_HIDES;
}

void SkillIcon_RequestFromNamePlate(SkillIcon *icon)
{
    icon->flags |= SKILL_ICON_WITH_NAME_PLATE;
}

void SkillIcon_RequestFromFrame(SkillIcon *icon)
{
    icon->flags |= SKILL_ICON_WITH_FRAME;
}

void SkillIcon_RequestFromDialog(SkillIcon *icon)
{
    icon->flags |= SKILL_ICON_WITH_DIALOG;
}

void SkillIcon_Update(SkillIcon *icon)
{
    SkillIcon_CallState(&icon->state, icon);
    Layout *layout = &icon->layout;
    if (Layout_IsMotionStopAt(layout, 9))
        Layout_TryPlayMotion(layout, 0xB, 0, 0);
    FieldScene *field = (FieldScene *)Field_Get();
    if (field) {
        if (field->padToggle)
            SkillIcon_FieldShow(icon);
        else
            SkillIcon_FieldHide(icon);
    }
    unsigned int flags = icon->flags;
    if ((flags & SKILL_ICON_FIELD_SHOWS) || (flags & SKILL_ICON_SCRIPT_SHOWS))
        SkillIcon_PlayIn(icon);
    else if ((flags & SKILL_ICON_SCRIPT_HIDES) || (flags & SKILL_ICON_FIELD_HIDES))
        SkillIcon_PlayOut(icon);
    Layout_Update(layout);
}

void SkillIcon_Draw(SkillIcon *icon)
{
    int update = 0;
    if (icon->flags & SKILL_ICON_REQUESTED)
        update = 1;
    if (!Ui_AreAllDone())
        update = 0;
    if (update) {
        int first = GameUi_GetNamePlateLayer();
        int second = GameUi_GetDialogFrameLayer();
        Layout *layout = &icon->layout;
        if ((first & second) < 0) {
            Layout_SetLayer(layout, 0);
        } else {
            if (second >= first)
                first = second;
            Layout_SetLayer(layout, first);
        }
        Layout_Draw(layout);
    }
    icon->flags &= SKILL_ICON_SCRIPT_SHOWS;
}

void SkillIcon_PlayIn(SkillIcon *icon)
{
    if (icon->layout.motion != 9 && icon->layout.motion != 0xB) {
        Layout_ClearFlags(&icon->layout, g_LayoutHidden);
        Layout_PlayMotion(&icon->layout, 9, 1, 0);
    }
}

void SkillIcon_PlayOut(SkillIcon *icon)
{
    if (icon->layout.motion == 9 || icon->layout.motion == 0xB)
        Layout_PlayMotion(&icon->layout, 0xA, 1, 0);
}

SkillIcon *SkillIcon_Ctor(SkillIcon *icon)
{
    float offset[4];
    Task_Ctor((Task *)icon, 0);
    icon->vtable = SkillIcon_vtable;
    Layout_Init(&icon->layout);
    SkillIconState_Ctor(&icon->state);
    icon->flags = 0;
    Task_AddChild(g_RootTask, (Task *)icon);
    Task_SetPriority((Task *)icon, 7);
    LayoutRes_Load(s_interface_cmn_i_con_ski_dat, 0x22, (int)1);
    Layout_Setup(&icon->layout, 0x22, 0, 0x10, 1, 1);
    Layout_SetFlags(&icon->layout, g_LayoutHidden);
    offset[0] = 0.0f;
    offset[1] = -168.0f;
    Layout_SetPartOffset(&icon->layout, 0, (const Vec2 *)offset);
    Layout_SetPriority(&icon->layout, 7);
    SkillIcon_SetState(&icon->state, g_SkillIconStateNone, 0);
    return icon;
}

void SkillIcon_Dtor(SkillIcon *icon, int flags)
{
    if (icon) {
        icon->vtable = SkillIcon_vtable;
        Layout_Release(&icon->layout);
        LayoutRes_Unload(0x22);
        SkillIconState_Dtor(&icon->state, 2);
        Layout_Delete((Layout *)(Addr)(&icon->layout), 2);
        Task_Dtor((Task *)icon, 0);
        if (flags & 1)
            Mem_Free(icon);
    }
}

void SkillIcon_StateNone(void)
{
}

void SkillIcon_StaticInit(void)
{
    g_SkillIconText.data = 0;
    g_SkillIconText.size = 0;
}

struct O;
typedef void (O::*Fn)();

void SkillIcon_CallState(const void *state, void *icon)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)icon), state);
}

void SkillIcon_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void SkillIcon_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    SkillIcon_SetStateRef(state, &copy, force);
}
