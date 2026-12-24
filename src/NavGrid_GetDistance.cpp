#include "game/nav_grid.h"
#include "game/nav_grid_funcs.h"

extern "C" {
short NavGrid_GetDistance(NavGrid *navGrid, const void *a, const void *b)
{
    int x0, z0, x1, z1, c0, c1;
    short r = -1;
    if (navGrid) {
        x0 = (int)((((float *)a)[0] - navGrid->originX) * 0.25f);
        z0 = (int)((((float *)a)[2] - navGrid->originZ) * 0.25f);
        x1 = (int)((((float *)b)[0] - navGrid->originX) * 0.25f);
        z1 = (int)((((float *)b)[2] - navGrid->originZ) * 0.25f);
        if (x0 >= 0 && x0 < navGrid->width && z0 >= 0 && z0 < navGrid->height && x1 >= 0 && x1 < navGrid->width && z1 >= 0 &&
            z1 < navGrid->height) {
            c0 = navGrid->cells[z0 * navGrid->width + x0];
            if (c0 != r) {
                c1 = navGrid->cells[z1 * navGrid->width + x1];
                if (c1 != r)
                    return (unsigned)(navGrid->routes[c0][c1] & 0xFFF0) >> 4;
            }
        }
    }
    return r;
}
}
