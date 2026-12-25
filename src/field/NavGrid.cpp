#include "game/nav_grid.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/vec.h"

struct Hp {
    int f0, f4, f8;
    unsigned char bC, bD;
    char p[2];
    int f10;
    int f14;
    void *vt;
    Hp();
    ~Hp();
};

struct H {
    unsigned int flags;
    int n;
    int a[4];
    char *cells;
    int *routes;
};

void *NavGrid_Load(char *name)
{
    Hp hp;
    H *h = (H *)File_Load(name, 0, 0, -1, 0, 0);
    if (!h)
        return 0;
    if (!(h->flags & 1)) {
        int i;
        h->cells = h->cells ? h->cells + (int)&h->cells : 0;
        h->routes = h->routes ? (int *)((char *)h->routes + (int)&h->routes) : 0;
        for (i = 0; i < h->n; i++) {
            h->routes[i] = h->routes[i] ? h->routes[i] + (int)&h->routes[i] : 0;
        }
        h->flags |= 1;
    }
    return h;
}

void NavGrid_Free(int a)
{
    File_Free((void *)a);
}

int NavGrid_GetDirection(NavGrid *navGrid, const void *a, const void *b)
{
    int x0, z0, x1, z1, c0, c1;
    if (navGrid) {
        x0 = (int)((((float *)a)[0] - navGrid->originX) * 0.25f);
        z0 = (int)((((float *)a)[2] - navGrid->originZ) * 0.25f);
        x1 = (int)((((float *)b)[0] - navGrid->originX) * 0.25f);
        z1 = (int)((((float *)b)[2] - navGrid->originZ) * 0.25f);
        if (x0 >= 0 && x0 < navGrid->width && z0 >= 0 && z0 < navGrid->height && x1 >= 0 && x1 < navGrid->width &&
            z1 >= 0 && z1 < navGrid->height) {
            c0 = navGrid->cells[z0 * navGrid->width + x0];
            if (c0 != -1) {
                c1 = navGrid->cells[z1 * navGrid->width + x1];
                if (c1 != -1)
                    return navGrid->routes[c0][c1] & 0xF;
            }
        }
    }
    return 0;
}

short NavGrid_GetDistance(NavGrid *navGrid, const void *a, const void *b)
{
    int x0, z0, x1, z1, c0, c1;
    short r = -1;
    if (navGrid) {
        x0 = (int)((((float *)a)[0] - navGrid->originX) * 0.25f);
        z0 = (int)((((float *)a)[2] - navGrid->originZ) * 0.25f);
        x1 = (int)((((float *)b)[0] - navGrid->originX) * 0.25f);
        z1 = (int)((((float *)b)[2] - navGrid->originZ) * 0.25f);
        if (x0 >= 0 && x0 < navGrid->width && z0 >= 0 && z0 < navGrid->height && x1 >= 0 && x1 < navGrid->width &&
            z1 >= 0 && z1 < navGrid->height) {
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

void NavGrid_DirToVec(Vec3 *v, short d)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    if (d & 1)
        v->z = -1.0f;
    else if (d & 2)
        v->z = 1.0f;
    else if (d & 4)
        v->x = -1.0f;
    else if (d & 8)
        v->x = 1.0f;
}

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
