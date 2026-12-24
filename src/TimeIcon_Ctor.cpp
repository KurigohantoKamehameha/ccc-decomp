#include "game/layout.h"
#include "game/vec.h"
struct TimeIcon;

extern "C" {
Layout *Layout_Init(Layout *);
void Layout_SetFlags(Layout *, unsigned int);

typedef struct Icon
{
    Vec2A pos;
    char gap[0x18];
    int layer;
    char gap2[8];
    unsigned flags;
    int enabled;
    char pad[0x14];
} Icon;

typedef struct Menu
{
    char pad[0x44];
    const void *type;
    char gap[8];
    Layout layout;
    Icon icons[3];
} Menu;

extern const char TimeIcon_vtable[1], s_interface_cmn_i_con_tim_dat[1];
extern const char *g_TimeIconPart;
extern unsigned g_LayoutHidden, g_SurfaceHidden;
extern void *g_RootTask;
extern void Task_Ctor(void *, void *);
extern void Task_AddChild(void *, void *);
extern void Surface_Ctor(Icon *);
extern void __vec_new(Icon *, int, unsigned int, void (*)(Icon *));
extern int LayoutRes_Load(const char *, int, int);
extern void Layout_Setup(Layout *, int, int, int, int, int);
extern void Layout_ShowPartNamed(Layout *, const char *, int);
extern void Surface_SetResource(Icon *, int);
extern void Task_SetPriority(Menu *, int);

Menu *TimeIcon_Ctor(TimeIcon *menu)
{
    Task_Ctor((Menu *)menu, 0);
    ((Menu *)menu)->type = TimeIcon_vtable;
    Layout *layout = &((Menu *)menu)->layout;
    Layout_Init(layout);
    __vec_new(((Menu *)menu)->icons, 3, sizeof(Icon), Surface_Ctor);
    if (!LayoutRes_Load(s_interface_cmn_i_con_tim_dat, 33, 1))
        return ((Menu *)menu);
    Layout_Setup(layout, 33, 0, 16, 1, 1);
    Layout_ShowPartNamed(layout, g_TimeIconPart, 0);
    Layout_SetFlags(layout, g_LayoutHidden);
    unsigned i;
    for (i = 0; i < 3; ++i) {
        Icon *icon = &((Menu *)menu)->icons[i];
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        icon->pos = origin;
        icon->layer = 7;
        icon->flags |= g_SurfaceHidden;
        Surface_SetResource(icon, 0x100014);
        icon->enabled = 1;
    }
    Task_AddChild(g_RootTask, (Menu *)menu);
    Task_SetPriority((Menu *)menu, 7);
    return ((Menu *)menu);
}
}
