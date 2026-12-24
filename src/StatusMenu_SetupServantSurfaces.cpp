extern "C" {
#include "game/surface_setup.h"
#include "game/vec.h"
#include "game/status_menu.h"
#include "game/gauge_funcs.h"
#include "game/status_menu_funcs.h"
#include "game/surface_funcs.h"

static inline void ShowSurface(Surface *surface, int layer)
{
    surface->enabled = 1;
    surface->priority = layer;
    int color = surface->color;
    int red = (color >> 16) & 255;
    int green = (color >> 8) & 255;
    surface->color = (red << 16) | (green << 8) | (color & 255);
}

void StatusMenu_SetupServantSurfaces(StatusServantPanel *panel)
{
    for (int i = 0; i < 5; ++i) {
        Surface_SetResource(&panel->frames[i], 0x1360039);
        ShowSurface(&panel->frames[i], 13);
        Surface_SetResource(&panel->statIcons[i], 0x136000D + i);
        ShowSurface(&panel->statIcons[i], 13);
        Surface_SetResource(&panel->ranks[i], 0x134004C);
        ShowSurface(&panel->ranks[i], 14);
        Surface_SetResource(&panel->bars[i], 0x136003B);
        ShowSurface(&panel->bars[i], 13);
    }
    for (int i = 0; i < 2; ++i) {
        Surface_SetResource(&panel->slashes[i], 0x1340020);
        ShowSurface(&panel->slashes[i], 13);
    }
    Surface_SetResource(&panel->skillIcon, 0x1340007);
    ShowSurface(&panel->skillIcon, 13);
    Gauge *first = &panel->hpGauge;
    Vec2A start, end;
    start.x = 86.0f;
    start.y = 5.0f;
    end.x = 0.0f;
    end.y = 0.0f;
    Gauge_Setup(first, (const Vec2W *)&start, &end, 0x1360027, 1, 8, 1.0f);
    Gauge *second = &panel->mpGauge;
    end.x = 86.0f;
    end.y = 5.0f;
    start.x = 0.0f;
    start.y = 0.0f;
    Gauge_Setup(second, (const Vec2W *)&end, &start, 0x136002E, 1, 8, 1.0f);
}
}
