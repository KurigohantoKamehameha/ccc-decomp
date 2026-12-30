#include "game/layout_parts.h"
#include "game/status_menu.h"
#include "game/panel_surface.h"
#include "game/vfpu_funcs.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/selection_parts.h"
#include "game/layout_globals.h"
#include "game/status_menu_globals.h"
#include "game/surface_globals.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"

extern "C" {
struct __attribute__((aligned(16))) V : Pos2W {
    V()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

extern const char *g_StatusMenuPositionSurfacesShar32x3200Part, *g_StatusMenuPositionSurfacesStBg01Part,
    *g_StatusMenuPositionSurfacesShar32x3201Part, *g_StatusMenuPositionSurfacesShar32x3202Part;

inline Pos2W Add(Pos2W &a, Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

inline void Alpha(Surface *surf, int c)
{
    int k = surf->color;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
    surf->flags |= g_SurfaceHidden;
}

inline void Alpha3(Surface *surf, int c)
{
    surf->flags |= g_SurfaceHidden;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((surf->color >> 16) & 0xFF) << 16) |
                  (((surf->color >> 8) & 0xFF) << 8) | (surf->color & 0xFF);
}

void StatusMenu_PositionSurfaces(StatusMenu *statusMenu)
{
    Layout *layout = (Layout *)&statusMenu->layout;
    V a;
    Layout_GetPartPos(
        layout, Layout_FindPart((Layout *)layout, g_StatusMenuPositionSurfacesShar32x3200Part), (Vec2 *)&a);
    LayoutColor c = Layout_GetPartColorNamed(layout, g_StatusMenuPositionSurfacesShar32x3200Part);
    for (int i = 0; i < 10; i++)
        Alpha(&statusMenu->extra.rows[i], c.word);
    Alpha3(&statusMenu->extra.icon, c.word);
    Alpha3(&statusMenu->extra.surface370, c.word);
    Pos2W p;
    p.x = a.x + 36.0f + g_LayoutTextOffsetY;
    p.y = a.y + 129.0f;
    V q;
    Layout_GetPartPos(layout, Layout_FindPart((Layout *)layout, g_StatusMenuPositionSurfacesStBg01Part), (Vec2 *)&q);
    bool last = statusMenu->row == 5;
    V r;
    Layout_GetPartPos(layout, Layout_FindPart((Layout *)layout, g_StatusMenuPositionSurfacesSharCsr00Part), (Vec2 *)&r);
    if (!last) {
        Pos2W off;
        float x = statusMenu->column, y = statusMenu->row;
        off.x = x * 217.0f;
        off.y = y * 21.0f;
        (Pos2W &)r = Add(r, off);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3201Part, 1);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3202Part, 0);
    } else {
        r.y = p.y;
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3201Part, 0);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3202Part, 1);
    }
    Layout_SetAllPartOffsets(&statusMenu->indicator, (const Vec2 *)&r);
    MenuIndicator_Update(&statusMenu->indicator);
    SetAllPartAlpha(&statusMenu->indicator, c);
}
}
