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
extern const char s_0[1], s_day_no[1], s_interface_cmn_i_con_tim_dat[1];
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

int TimeIcon_Get(void)
{
    return (int)g_TimeIcon;
}

void TimeIcon_Hide(TimeIcon *icon)
{
    int result = Layout_HasFlags((Layout *)((char *)&icon->layout), g_LayoutHidden);
    if (result != 0) {
        return;
    }
    Layout_PlayMotion((Layout *)((char *)&icon->layout), 0xD, 1, 0);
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
    virtual void v0();
    virtual void v1();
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

void TimeIcon_Draw(void *sArg)
{
    S *s = (S *)sArg;
    Info st;
    *(AssetSelection *)&st = SgList_GetCurrent();
    if (!st.ok)
        return;
    if (st.busy)
        return;
    Layout *lay = (Layout *)s->lay;
    int res = 0x1340038;
    int n = st.n;
    Layout_SetPartNamed(lay, s_0, res);
    Layout_SetPartNamed(lay, s_day_no, n + res);
    Layout_Draw(lay);
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (int)(void *)Layout_FindPart((Layout *)lay, g_TimeIconPart), (Vec2 *)&pos);
    LayoutColor c = Layout_GetPartColorNamed(lay, g_TimeIconPart);
    int v = c.word;
    for (unsigned int i = 0; i < 3; i++) {
        if ((int)i < n)
            Surface_SetResource((Surface *)&s->surf[i], 0x100015);
        else
            Surface_SetResource((Surface *)&s->surf[i], 0x100014);
        Surf *surf = &s->surf[i];
        surf->pos = pos;
        surf->color = v;
        s->surf[i].v1();
        pos.x += 13.0f;
    }
}

void TimeIcon_Dtor(TimeIcon *icon, int f)
{
    if (icon) {
        icon->vtable = (void *)TimeIcon_vtable;
        Layout_Release(&icon->layout);
        LayoutRes_Unload(0x21);
        __vec_delete(((char *)&icon->digits), 3, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&icon->layout, 2);
        Task_Dtor((Task *)icon, 0);
        if (f & 1)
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

TimeIcon *TimeIcon_Ctor(TimeIcon *menu)
{
    Task_Ctor((Task *)((TimeIcon *)menu), 0);
    ((TimeIcon *)menu)->vtable = TimeIcon_vtable;
    Layout *layout = &((TimeIcon *)menu)->layout;
    Layout_Init(layout);
    __vec_new(((TimeIcon *)menu)->digits, 3, sizeof(Surface), Surface_Ctor);
    if (!LayoutRes_Load(s_interface_cmn_i_con_tim_dat, 33, 1))
        return ((TimeIcon *)menu);
    Layout_Setup(layout, 33, 0, 16, 1, 1);
    Layout_ShowPartNamed(layout, g_TimeIconPart, 0);
    Layout_SetFlags(layout, g_LayoutHidden);
    unsigned i;
    for (i = 0; i < 3; ++i) {
        Surface *icon = &((TimeIcon *)menu)->digits[i];
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        (*(Vec2A *)&icon->pos) = origin;
        icon->priority = 7;
        icon->flags |= g_SurfaceHidden;
        Surface_SetResource((Surface *)icon, 0x100014);
        icon->enabled = 1;
    }
    Task_AddChild((Task *)g_RootTask, (Task *)((TimeIcon *)menu));
    Task_SetPriority((Task *)((TimeIcon *)menu), 7);
    return ((TimeIcon *)menu);
}
