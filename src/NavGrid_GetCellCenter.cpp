#include "game/vec.h"
#include "game/nav_grid.h"
#include "game/nav_grid_funcs.h"

extern "C" {
void NavGrid_GetCellCenter(NavGrid *navGrid, Vec3 *in, Vec3 *out)
{
    int ix, iz;
    if (navGrid == 0) {
        return;
    }
    ix = (int)((in->x - navGrid->originX) * 0.25f);
    iz = (int)((in->z - navGrid->originZ) * 0.25f);
    out->x = (ix << 2) + navGrid->originX + 2.0f;
    out->y = 0.0f;
    out->z = (iz << 2) + navGrid->originZ + 2.0f;
}
}
