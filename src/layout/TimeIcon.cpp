#include "game/time_icon.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/selection_parts.h"
#include "game/sg_entry_funcs.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/task_funcs.h"
#include "game/time_icon_funcs.h"
#include "game/time_icon_globals.h"
#include "game/vec_copy.h"

extern "C" {
extern void __vec_delete(void *, int, int, void *, int, int);
extern const char s_0[1], s_day_no[1];
}

bool TimeIcon_Create(void)
{
    if (!g_TimeIcon) {
        struct TimeIcon *timeIcon = 0;
        struct TimeIcon *p = (struct TimeIcon *)Mem_New(0x1A0);
        if (p) {
            TimeIcon_Ctor(p);
            timeIcon = p;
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

void TimeIcon_Update(void *arg0)
{
    unsigned int var_a0;
    void *temp_s2;
    temp_s2 = (void *)(((signed char *)arg0) + 0x50);
    if (Layout_HasFlags((Layout *)temp_s2, g_LayoutHidden) == 0) {
        if (((((Layout *)(((signed char *)arg0) + 0x50))->motion) == 0xD) &&
            (Layout_IsMotionStop((Layout *)temp_s2) != 0)) {
            Layout_SetFlags((Layout *)temp_s2, g_LayoutHidden);
            var_a0 = 0;
            arg0 = (void *)(((signed char *)arg0) + 0xB0);
            do {
                var_a0 += 1;
                *((int *)(((signed char *)arg0) + 0x34)) =
                    (int)((*((int *)(((signed char *)arg0) + 0x34))) | g_SurfaceHidden);
                arg0 = (void *)(((signed char *)arg0) + 0x50);
            } while (var_a0 < 3U);
        }
        Layout_Update((Layout *)temp_s2);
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

struct R {
    int a, b, c, d;
};

extern "C" {
extern R SgList_GetCurrent(void);
}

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
    *(R *)&st = SgList_GetCurrent();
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
    Layout_GetPartPos(lay, (int)(void *)Layout_FindPart(lay, (int)g_TimeIconPart), (Vec2 *)&pos);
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
