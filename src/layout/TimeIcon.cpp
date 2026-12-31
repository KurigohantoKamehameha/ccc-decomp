#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/time_icon.h"
#include "game/array_funcs.h"
#include "game/asset_selection.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/panel_surface.h"
#include "game/selection_parts.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_list_funcs.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/time_icon_funcs.h"
#include "game/time_icon_globals.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern const char s_0[UNSIZED], s_day_no[UNSIZED], s_interface_cmn_i_con_tim_dat[UNSIZED];
}

bool TimeIcon_Create(void)
{
    if (!g_TimeIcon) {
        struct TimeIcon *timeIcon = 0;
        struct TimeIcon *created = (struct TimeIcon *)Mem_New(0x1A0);
        if (created) {
            TimeIcon_Ctor(created);
            timeIcon = created;
        }
        g_TimeIcon = timeIcon;
    }
    return g_TimeIcon != 0;
}

Addr TimeIcon_Get(void)
{
    return (Addr)g_TimeIcon;
}

void TimeIcon_Hide(TimeIcon *icon)
{
    int result = Layout_HasFlags(&icon->layout, g_LayoutHidden);
    if (result != 0) {
        return;
    }
    Layout_PlayMotion(&icon->layout, 0xD, 1, 0);
}

void TimeIcon_Update(TimeIcon *icon)
{
    Layout *layout = &icon->layout;
    if (!Layout_HasFlags(layout, g_LayoutHidden)) {
        if (icon->layout.motion == 0xD && Layout_IsMotionStop(layout)) {
            Layout_SetFlags(layout, g_LayoutHidden);
            unsigned int i = 0;
            icon = (TimeIcon *)icon->digits;
            for (; i < 3; icon = (TimeIcon *)((Surface *)icon + 1)) {
                i++;
                ((Surface *)icon)->flags |= g_SurfaceHidden;
            }
        }
        Layout_Update(layout);
    }
}

struct Surf0 {
    Pos2W pos;
    char p[0x10];
    int color;
    char q[0x20];
    VTABLE
    VIRTUAL(1, void, v0, (), (void *), (self));
    VIRTUAL(2, void, v1, (), (void *), (self));
};

struct Surf : Surf0 {};

struct S {
    char p[0x50];
    char lay[0x60];
    Surf surf[3];
};

struct Info;

struct Info {
    int a, n, c;
    unsigned char ok, busy, x, y;

    Info() {}

    ~Info() { SgEntry_Dtor((AssetSelection *)this, 2); }
};

void TimeIcon_Draw(void *iconArg)
{
    S *icon = (S *)iconArg;
    Info current;
    *(AssetSelection *)&current = SgList_GetCurrent();
    if (!current.ok)
        return;
    if (current.busy)
        return;
    Layout *layout = (Layout *)icon->lay;
    int firstDigit = 0x1340038;
    int daysLeft = current.n;
    Layout_SetPartNamed(layout, s_0, firstDigit);
    Layout_SetPartNamed(layout, s_day_no, daysLeft + firstDigit);
    Layout_Draw(layout);
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(layout, (Addr)(void *)Layout_FindPart((Layout *)layout, g_TimeIconPart), (Vec2 *)&pos);
    LayoutColor partColor = Layout_GetPartColorNamed(layout, g_TimeIconPart);
    int color = partColor.word;
    for (unsigned int i = 0; i < 3; i++) {
        if ((int)i < daysLeft)
            Surface_SetResource((Surface *)&icon->surf[i], 0x100015);
        else
            Surface_SetResource((Surface *)&icon->surf[i], 0x100014);
        Surf *surface = &icon->surf[i];
        surface->pos = pos;
        surface->color = color;
        icon->surf[i].v1();
        pos.x += 13.0f;
    }
}

void TimeIcon_Dtor(TimeIcon *icon, int flags)
{
    if (icon) {
        icon->vtable = TimeIcon_vtable;
        Layout_Release(&icon->layout);
        LayoutRes_Unload(0x21);
        __vec_delete(&icon->digits, 3, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&icon->layout, 2);
        Task_Dtor((Task *)icon, 0);
        if (flags & 1)
            Mem_Free(icon);
    }
}

void TimeIcon_Show(TimeIcon *icon)
{
    unsigned int i;
    Surface *digit;
    Layout_ClearFlags(&icon->layout, g_LayoutHidden);
    Layout_PlayMotion(&icon->layout, 0xC, 1, 0);
    for (i = 0, digit = icon->digits; i < 3; i++) {
        digit->flags &= ~g_SurfaceHidden;
        digit++;
    }
}

void TimeIcon_HideNow(TimeIcon *icon)
{
    unsigned int i;
    Surface *digit;
    Layout_SetFlags(&icon->layout, g_LayoutHidden);
    for (i = 0, digit = icon->digits; i < 3; i++, digit++)
        digit->flags |= g_SurfaceHidden;
}

TimeIcon *TimeIcon_Ctor(TimeIcon *timeIcon)
{
    Task_Ctor((Task *)((TimeIcon *)timeIcon), 0);
    timeIcon->vtable = TimeIcon_vtable;
    Layout *layout = &timeIcon->layout;
    Layout_Init(layout);
    __vec_new(timeIcon->digits, 3, sizeof(Surface), Surface_Ctor);
    if (!LayoutRes_Load(s_interface_cmn_i_con_tim_dat, 33, 1))
        return timeIcon;
    Layout_Setup(layout, 33, 0, 16, 1, 1);
    Layout_ShowPartNamed(layout, g_TimeIconPart, 0);
    Layout_SetFlags(layout, g_LayoutHidden);
    unsigned i;
    for (i = 0; i < 3; ++i) {
        Surface *icon = &timeIcon->digits[i];
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        (*(Vec2A *)&icon->pos) = origin;
        icon->priority = 7;
        icon->flags |= g_SurfaceHidden;
        Surface_SetResource(icon, 0x100014);
        icon->enabled = 1;
    }
    Task_AddChild((Task *)g_RootTask, (Task *)((TimeIcon *)timeIcon));
    Task_SetPriority((Task *)((TimeIcon *)timeIcon), 7);
    return timeIcon;
}
