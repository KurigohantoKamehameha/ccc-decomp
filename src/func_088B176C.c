#include "game/panel_surface.h"

void func_088B176C(Surface *surfaces)
{
    SetupSurface(&surfaces[10], 0x134004A, 14);
    SetupSurface(&surfaces[11], 0x134000A, 14);
    SetupSurface(&surfaces[12], 0x1360047, 14);
    int i = 0;
    for (; i < 10; ++i) {
        SetupSurface(&surfaces[i], 0x1340045, 13);
    }
}
