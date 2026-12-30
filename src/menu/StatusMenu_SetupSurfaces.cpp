extern "C" {
#include "game/surface_setup.h"
#include "game/vec.h"
#include "game/gauge_funcs.h"
#include "game/status_menu_funcs.h"

typedef struct StatusMenu {
    Surface surfaces[7];

    struct Control {
        char data[0x40];
    } first;
    struct Control second;
} StatusMenu;

void StatusMenu_SetupSurfaces(StatusMenu *panel)
{
    int i;
    for (i = 0; i < 2; ++i)
        SetupSurface(&panel->surfaces[i], 0x134002E, 13);
    SetupSurface(&panel->surfaces[2], 0x1340020, 13);
    for (int j = 0; j < 2; ++j)
        SetupSurface(&panel->surfaces[j + 3], 0x1340005, 13);
    for (int j = 0; j < 2; ++j)
        SetupSurface(&panel->surfaces[j + 5], 0x1340004, 13);

    StatusMenu::Control *hpGauge = &panel->first;
    Vec2A start, end;
    start.x = 86.0f;
    start.y = 5.0f;
    end.x = 0.0f;
    end.y = 0.0f;
    Gauge_Setup((Gauge *)hpGauge, (const Vec2W *)&start, &end, 0x1360028, 1, 8, 1.0f);
    StatusMenu::Control *mpGauge = &panel->second;
    end.x = 86.0f;
    end.y = 5.0f;
    start.x = 0.0f;
    start.y = 0.0f;
    Gauge_Setup((Gauge *)mpGauge, (const Vec2W *)&end, &start, 0x1360048, 1, 8, 1.0f);
}
}
