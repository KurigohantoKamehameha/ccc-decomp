#include "game/vec.h"
#include "game/nav_grid.h"

extern "C" {
void NavGrid_GetCellCenter(NavGrid *g, Vec3 *in, Vec3 *out)
{
    int ix, iz;
    if (g == 0) {
        return;
    }
    ix = (int)((in->x - g->originX) * 0.25f);
    iz = (int)((in->z - g->originZ) * 0.25f);
    out->x = (ix << 2) + g->originX + 2.0f;
    out->y = 0.0f;
    out->z = (iz << 2) + g->originZ + 2.0f;
}
}
