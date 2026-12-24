#include "game/nav_grid.h"

extern "C" {
int NavGrid_GetDirection(NavGrid *g, float *a, float *b)
{
    int x0, z0, x1, z1, c0, c1;
    if (g) {
        x0 = (int)((a[0] - g->originX) * 0.25f);
        z0 = (int)((a[2] - g->originZ) * 0.25f);
        x1 = (int)((b[0] - g->originX) * 0.25f);
        z1 = (int)((b[2] - g->originZ) * 0.25f);
        if (x0 >= 0 && x0 < g->width && z0 >= 0 && z0 < g->height && x1 >= 0 && x1 < g->width && z1 >= 0 &&
            z1 < g->height) {
            c0 = g->cells[z0 * g->width + x0];
            if (c0 != -1) {
                c1 = g->cells[z1 * g->width + x1];
                if (c1 != -1)
                    return g->routes[c0][c1] & 0xF;
            }
        }
    }
    return 0;
}
}
