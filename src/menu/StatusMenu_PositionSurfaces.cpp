#include "game/vec.h"
#include "game/layout.h"
#include "game/selection_parts.h"
#include "game/layout_globals.h"
#include "game/status_menu_globals.h"
#include "game/surface_globals.h"

extern "C" {
struct __attribute__((aligned(16))) V : Vec2WA {
    V()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

struct Surf {
    Vec2WA pos;
    char p[0x10];
    int color;
    char p2[0x10];
    int flags;
    char q[0x18];
};

struct Ind : Layout {
    void Tint(LayoutColor c);
};

struct StatusMenu {
    char p[0x50];
    char lay[0xAC0];
    Surf a[10];
    Surf b, c;
    char pad[0x50];
    Ind ind;
    char q[0x30];
    int column, row;
};

extern const char *g_StatusMenuPositionSurfacesShar32x3200Part, *g_StatusMenuPositionSurfacesStBg01Part,
    *g_StatusMenuPositionSurfacesShar32x3201Part, *g_StatusMenuPositionSurfacesShar32x3202Part;
void Layout_GetPartPos(Layout *, int, V *);
LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
void Layout_ShowPartNamed(Layout *, const char *, int);
void Layout_SetPartAlpha(Layout *, int, LayoutColor);
void Vfpu_Vec2Add(Vec2WA *, Vec2WA *, Vec2WA *);
void Layout_SetAllPartOffsets(Layout *, V *);
void MenuIndicator_Update(void *);

inline void Ind::Tint(LayoutColor c)
{
    for (int i = 0; i < partCount; i++)
        Layout_SetPartAlpha(this, i, c);
}

inline Vec2WA Add(Vec2WA &a, Vec2WA &b)
{
    Vec2WA r;
    Vfpu_Vec2Add(&r, &a, &b);
    return r;
}

inline void Alpha(Surf *surf, int c)
{
    int k = surf->color;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF);
    surf->flags |= g_SurfaceHidden;
}

inline void Alpha3(Surf *surf, int c)
{
    surf->flags |= g_SurfaceHidden;
    surf->color = (((c >> 24) & 0xFF) << 24) | (((surf->color >> 16) & 0xFF) << 16) |
                  (((surf->color >> 8) & 0xFF) << 8) | (surf->color & 0xFF);
}

void StatusMenu_PositionSurfaces(StatusMenu *statusMenu)
{
    Layout *layout = (Layout *)statusMenu->lay;
    V a;
    Layout_GetPartPos(layout, Layout_FindPart(layout, (int)g_StatusMenuPositionSurfacesShar32x3200Part), &a);
    LayoutColor c = Layout_GetPartColorNamed(layout, g_StatusMenuPositionSurfacesShar32x3200Part);
    for (int i = 0; i < 10; i++)
        Alpha(&statusMenu->a[i], c.word);
    Alpha3(&statusMenu->b, c.word);
    Alpha3(&statusMenu->c, c.word);
    Vec2WA p;
    p.x = a.x + 36.0f + g_LayoutTextOffsetY;
    p.y = a.y + 129.0f;
    V q;
    Layout_GetPartPos(layout, Layout_FindPart(layout, (int)g_StatusMenuPositionSurfacesStBg01Part), &q);
    bool last = statusMenu->row == 5;
    V r;
    Layout_GetPartPos(layout, Layout_FindPart(layout, (int)g_StatusMenuPositionSurfacesSharCsr00Part), &r);
    if (!last) {
        Vec2WA off;
        float x = statusMenu->column, y = statusMenu->row;
        off.x = x * 217.0f;
        off.y = y * 21.0f;
        (Vec2WA &)r = Add(r, off);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3201Part, 1);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3202Part, 0);
    } else {
        r.y = p.y;
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3201Part, 0);
        Layout_ShowPartNamed(layout, g_StatusMenuPositionSurfacesShar32x3202Part, 1);
    }
    Layout_SetAllPartOffsets(&statusMenu->ind, &r);
    MenuIndicator_Update(&statusMenu->ind);
    statusMenu->ind.Tint(c);
}
}
