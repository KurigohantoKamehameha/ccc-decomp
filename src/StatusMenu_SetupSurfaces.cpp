extern "C" {

#include "game/panel_surface.h"

typedef struct __attribute__((aligned(16))) {
    float x, y;
} Point;

typedef struct {
    Surface surfaces[7];
    struct Control { char data[0x40]; } first;
    struct Control second;
} Panel;

extern void func_08878D84(void *, Point *, Point *, int, int, int, float);

void StatusMenu_SetupSurfaces(Panel *panel)
{
    int i;
    for (i = 0; i < 2; ++i)
        SetupSurface(&panel->surfaces[i], 0x134002E, 13);
    SetupSurface(&panel->surfaces[2], 0x1340020, 13);
    for (int j = 0; j < 2; ++j)
        SetupSurface(&panel->surfaces[j + 3], 0x1340005, 13);
    for (int j = 0; j < 2; ++j)
        SetupSurface(&panel->surfaces[j + 5], 0x1340004, 13);

    Panel::Control *first = &panel->first;
    Point start, end;
    start.x = 86.0f;
    start.y = 5.0f;
    end.x = 0.0f;
    end.y = 0.0f;
    func_08878D84(first, &start, &end, 0x1360028, 1, 8, 1.0f);
    Panel::Control *second = &panel->second;
    end.x = 86.0f;
    end.y = 5.0f;
    start.x = 0.0f;
    start.y = 0.0f;
    func_08878D84(second, &end, &start, 0x1360048, 1, 8, 1.0f);
}

}
