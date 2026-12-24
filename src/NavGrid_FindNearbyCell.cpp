#include "game/vec.h"
#include "game/nav_grid.h"
extern "C" {

int rand(void);

static inline unsigned short Next(unsigned int *a)
{
    int p = 0;
    p = 0x269EC3;
    *a = *a * 0x343FD + p;
    return (*a >> 16) & 0x7FFF;
}

int NavGrid_FindNearbyCell(NavGrid *g, Vec3 *pos, int r, Vec3 *out)
{
    int list[25];
    unsigned int seed;
    unsigned int *ps = &seed;
    int best;
    int n, i, j, x, z, c, d, lo, e, hi;
    if (!g)
        return 0;
    x = (int)((pos->x - g->originX) * 0.25f);
    z = (int)((pos->z - g->originZ) * 0.25f);
    if (x < 0 || x >= g->width || z < 0 || z >= g->height)
        return 0;
    lo = -r;
    hi = r;
    e = r;
    n = 0;
    for (i = -r; i < e; i++) {
        int k = i + z;
        if (k < 0 || k >= g->height)
            continue;
        for (j = lo; j < hi; j++) {
            int s = j + x, at;
            if (s < 0 || s >= g->width)
                continue;
            at = s + k * g->width;
            if ((i || j) && i != 1 && j != 1 && ((int *)g->cells)[at] != -1) {
                list[n] = at;
                n++;
            }
        }
    }
    {
        int at = z * g->width + x;
        c = ((int *)g->cells)[at];
    }
    if (c == -1)
        return 0;
    best = -1;
    d = 9999999;
    for (i = 0; i < n; i++) {
        int k = ((int *)g->cells)[list[i]], take;
        if (k == -1)
            continue;
        take = 0;
#define DIST ((int)((unsigned int)(((short **)g->routes)[c][k] & 0xFFF0) >> 4))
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
    out->x = (best % g->width) * 4 + g->originX + 2.0f;
    out->y = 0.0f;
    out->z = (best / g->width) * 4 + g->originZ + 2.0f;
    return 1;
}
}
