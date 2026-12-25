#include "game/skill_icon.h"
#include "game/field_funcs.h"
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
extern char s_interface_cmn_i_con_ski_dat[1];
}

int SkillIcon_Get(void)
{
    return (int)g_SkillIcon;
}

void SkillIcon_ScriptShow(SkillIcon *icon)
{
    icon->flags |= 8;
}

void SkillIcon_ScriptHide(SkillIcon *icon)
{
    icon->flags = ((icon->flags & -9) | 0x10);
}

void SkillIcon_FieldShow(SkillIcon *icon)
{
    icon->flags |= 0x20;
}

void SkillIcon_FieldHide(SkillIcon *icon)
{
    icon->flags |= 0x40;
}

void SkillIcon_RequestFromNamePlate(SkillIcon *icon)
{
    icon->flags |= 1;
}

void SkillIcon_RequestFromFrame(SkillIcon *icon)
{
    icon->flags |= 2;
}

void SkillIcon_RequestFromDialog(SkillIcon *icon)
{
    icon->flags |= 4;
}

void SkillIcon_Update(SkillIcon *icon)
{
    unsigned int temp_a0;
    int temp_v0;
    Layout *temp_s1;
    SkillIcon_CallState((void *)((char *)&icon->state), icon);
    temp_s1 = (Layout *)((char *)&icon->layout);
    if (Layout_IsMotionStopAt(temp_s1, 9) != 0) {
        Layout_TryPlayMotion(temp_s1, 0xB, 0, 0);
    }
    temp_v0 = Field_Get();
    if (temp_v0 != 0) {
        if ((*((unsigned char *)(((signed char *)temp_v0) + 0x1F1))) != 0) {
            SkillIcon_FieldShow(icon);
        } else {
            SkillIcon_FieldHide(icon);
        }
    }
    temp_a0 = icon->flags;
    if ((temp_a0 & 0x20) || (temp_a0 & 8)) {
        SkillIcon_PlayIn(icon);
    } else if ((temp_a0 & 0x10) || (temp_a0 & 0x40)) {
        SkillIcon_PlayOut(icon);
    }
    Layout_Update(temp_s1);
}

void SkillIcon_Draw(SkillIcon *icon)
{
    int update = 0;
    if (icon->flags & 7)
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
    icon->flags &= 8;
}

void SkillIcon_PlayIn(void *arg0)
{
    int temp_a1;
    signed char *new_var2;
    int new_var;
    void *temp_s0;
    temp_a1 = *((int *)(((signed char *)arg0) - -0x58));
    new_var = temp_a1;
    if (new_var != 9) {
        new_var2 = (signed char *)arg0;
        ;
        if (new_var != 0xB) {
            Layout_ClearFlags((Layout *)(void *)(new_var2 + 0x50), g_LayoutHidden);
            Layout_PlayMotion((Layout *)(void *)(new_var2 + 0x50), 9, 1, 0);
        }
    }
}

void SkillIcon_PlayOut(SkillIcon *icon)
{
    int temp_a1;

    temp_a1 = icon->layout.motion;
    if ((temp_a1 == 9) || (temp_a1 == 0xB)) {
        Layout_PlayMotion((Layout *)(void *)((char *)&icon->layout), 0xA, 1, 0);
    }
}

SkillIcon *SkillIcon_Ctor(SkillIcon *icon)
{
    float v[4];
    Task_Ctor((Task *)icon, 0);
    icon->vtable = SkillIcon_vtable;
    Layout_Init(&icon->layout);
    SkillIconState_Ctor(((char *)&icon->state));
    icon->flags = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)icon);
    Task_SetPriority((Task *)icon, 7);
    LayoutRes_Load(s_interface_cmn_i_con_ski_dat, 0x22, (void *)1);
    Layout_Setup(&icon->layout, 0x22, 0, 0x10, 1, 1);
    Layout_SetFlags(&icon->layout, g_LayoutHidden);
    v[0] = 0.0f;
    v[1] = -168.0f;
    Layout_SetPartOffset(&icon->layout, 0, (const Vec2 *)v);
    Layout_SetPriority(&icon->layout, 7);
    SkillIcon_SetState(&icon->state, g_SkillIconStateNone, 0);
    return icon;
}

void SkillIcon_Dtor(SkillIcon *icon, int f)
{
    if (icon) {
        icon->vtable = (void *)SkillIcon_vtable;
        Layout_Release(&icon->layout);
        LayoutRes_Unload(0x22);
        SkillIconState_Dtor(((char *)&icon->state), 2);
        Layout_Delete((Layout *)(int)(((char *)&icon->layout)), 2);
        Task_Dtor((Task *)icon, 0);
        if (f & 1)
            Mem_Free(icon);
    }
}

void SkillIcon_StateNone(void)
{
}

void SkillIcon_StaticInit(void)
{
    int *new_var;
    new_var = (int *)(((signed char *)(&g_SkillIconText)) + 0);
    *((int *)(((signed char *)(&g_SkillIconText)) + 0)) = 0;
    *((int *)(((signed char *)(&g_SkillIconText)) + 4)) = 0;
}

struct O;
typedef void (O::*Fn)();

void SkillIcon_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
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

extern void SkillIcon_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    SkillIcon_SetStateRef(state, &copy, force);
}
