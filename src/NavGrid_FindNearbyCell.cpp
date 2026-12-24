#include "game/vec.h"
#include "game/nav_grid.h"
#include "game/libc_funcs.h"
#include "game/nav_grid_funcs.h"
extern "C" {
static inline unsigned short Next(unsigned int *a)
{
    int p = 0;
    p = 0x269EC3;
    *a = *a * 0x343FD + p;
    return (*a >> 16) & 0x7FFF;
}

int NavGrid_FindNearbyCell(NavGrid *navGrid, Vec3 *pos, int r, Vec3 *out)
{
    int list[25];
    unsigned int seed;
    unsigned int *ps = &seed;
    int best;
    int n, i, j, x, z, c, d, lo, e, hi;
    if (!navGrid)
        return 0;
    x = (int)((pos->x - navGrid->originX) * 0.25f);
    z = (int)((pos->z - navGrid->originZ) * 0.25f);
    if (x < 0 || x >= navGrid->width || z < 0 || z >= navGrid->height)
        return 0;
    lo = -r;
    hi = r;
    e = r;
    n = 0;
    for (i = -r; i < e; i++) {
        int k = i + z;
        if (k < 0 || k >= navGrid->height)
            continue;
        for (j = lo; j < hi; j++) {
            int s = j + x, at;
            if (s < 0 || s >= navGrid->width)
                continue;
            at = s + k * navGrid->width;
            if ((i || j) && i != 1 && j != 1 && ((int *)navGrid->cells)[at] != -1) {
                list[n] = at;
                n++;
            }
        }
    }
    {
        int at = z * navGrid->width + x;
        c = ((int *)navGrid->cells)[at];
    }
    if (c == -1)
        return 0;
    best = -1;
    d = 9999999;
    for (i = 0; i < n; i++) {
        int k = ((int *)navGrid->cells)[list[i]], take;
        if (k == -1)
            continue;
        take = 0;
#define DIST ((int)((unsigned int)(((short **)navGrid->routes)[c][k] & 0xFFF0) >> 4))
        if (DIST >= d && DIST < 4) {
            seed = rand();
            if (Next(&seed) % 10 < 5)
                take = 1;
        }
        if (DIST < d)
            take = 1;
        if (take) {
            best = list[i];
            d = DIST;
        }
    }
    if (best == -1)
        return 0;
    out->x = (best % navGrid->width) * 4 + navGrid->originX + 2.0f;
    out->y = 0.0f;
    out->z = (best / navGrid->width) * 4 + navGrid->originZ + 2.0f;
    return 1;
}
}
