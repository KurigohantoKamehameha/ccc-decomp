#include "game/ref.h"
#include "game/addr.h"
#include "game/dispatch.h"
#include "game/nav_grid.h"
#include "game/file_buffer_funcs.h"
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
    REF(void) vt;
    ORIGINAL_CTOR(Hp, (), (void *), (self), FileBuffer_Ctor);
    ORIGINAL_DTOR(Hp, FileBuffer_Dtor, 2);
};

void *NavGrid_Load(char *name)
{
    Hp hp;
    NavGrid *grid = (NavGrid *)File_Load(name, 0, 0, -1, 0, 0);
    if (!grid)
        return 0;
    if (!(grid->flags & NAV_GRID_RELOCATED)) {
        int i;
        grid->cells = grid->cells ? (int *)((char *)grid->cells + (Addr)&grid->cells) : 0;
        grid->routes = grid->routes ? (REF(short) *)((char *)grid->routes + (Addr)&grid->routes) : 0;
        for (i = 0; i < grid->cellCount; i++) {
            grid->routes[i] = grid->routes[i] ? (short *)((char *)grid->routes[i] + (Addr)&grid->routes[i]) : 0;
        }
        grid->flags |= NAV_GRID_RELOCATED;
    }
    return grid;
}

void NavGrid_Free(Addr navGrid)
{
    File_Free((void *)navGrid);
}

short NavGrid_GetDirection(NavGrid *navGrid, const void *from, const void *to)
{
    int x0, z0, x1, z1, c0, c1;
    if (navGrid) {
        x0 = (int)((((float *)from)[0] - navGrid->originX) * 0.25f);
        z0 = (int)((((float *)from)[2] - navGrid->originZ) * 0.25f);
        x1 = (int)((((float *)to)[0] - navGrid->originX) * 0.25f);
        z1 = (int)((((float *)to)[2] - navGrid->originZ) * 0.25f);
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

short NavGrid_GetDistance(NavGrid *navGrid, const void *from, const void *to)
{
    int x0, z0, x1, z1, c0, c1;
    short result = -1;
    if (navGrid) {
        x0 = (int)((((float *)from)[0] - navGrid->originX) * 0.25f);
        z0 = (int)((((float *)from)[2] - navGrid->originZ) * 0.25f);
        x1 = (int)((((float *)to)[0] - navGrid->originX) * 0.25f);
        z1 = (int)((((float *)to)[2] - navGrid->originZ) * 0.25f);
        if (x0 >= 0 && x0 < navGrid->width && z0 >= 0 && z0 < navGrid->height && x1 >= 0 && x1 < navGrid->width &&
            z1 >= 0 && z1 < navGrid->height) {
            c0 = navGrid->cells[z0 * navGrid->width + x0];
            if (c0 != result) {
                c1 = navGrid->cells[z1 * navGrid->width + x1];
                if (c1 != result)
                    return (unsigned)(navGrid->routes[c0][c1] & 0xFFF0) >> 4;
            }
        }
    }
    return result;
}

void NavGrid_DirToVec(Vec3 *out, short dir)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (dir & 1)
        out->z = -1.0f;
    else if (dir & 2)
        out->z = 1.0f;
    else if (dir & 4)
        out->x = -1.0f;
    else if (dir & 8)
        out->x = 1.0f;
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

static inline unsigned short Next(unsigned int *seed)
{
    int p = 0;
    p = 0x269EC3;
    *seed = *seed * 0x343FD + p;
    return (*seed >> 16) & 0x7FFF;
}

int NavGrid_FindNearbyCell(NavGrid *navGrid, Vec3 *pos, int radius, Vec3 *out)
{
    // Holds the cells for a radius up to 2; nobody asks for more.
    int list[25];
    unsigned int seed;
    unsigned int *ps = &seed;
    int best;
    int count, i, j, x, z, c, bestDist, lo, e, hi;
    if (!navGrid)
        return 0;
    x = (int)((pos->x - navGrid->originX) * 0.25f);
    z = (int)((pos->z - navGrid->originZ) * 0.25f);
    if (x < 0 || x >= navGrid->width || z < 0 || z >= navGrid->height)
        return 0;
    lo = -radius;
    hi = radius;
    e = radius;
    count = 0;
    for (i = -radius; i < e; i++) {
        int k = i + z;
        if (k < 0 || k >= navGrid->height)
            continue;
        for (j = lo; j < hi; j++) {
            int s = j + x, at;
            if (s < 0 || s >= navGrid->width)
                continue;
            at = s + k * navGrid->width;
            // Skips the whole row and column at 1, but not those at -1.
            if ((i || j) && i != 1 && j != 1 && ((int *)navGrid->cells)[at] != -1) {
                list[count] = at;
                count++;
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
    bestDist = 9999999;
    for (i = 0; i < count; i++) {
        int k = ((int *)navGrid->cells)[list[i]], take;
        if (k == -1)
            continue;
        take = 0;
#define DIST ((int)((unsigned int)(((REF(short) *)navGrid->routes)[c][k] & 0xFFF0) >> 4))
        if (DIST >= bestDist && DIST < 4) {
            seed = rand();
            if (Next(&seed) % 10 < 5)
                take = 1;
        }
        if (DIST < bestDist)
            take = 1;
        if (take) {
            best = list[i];
            bestDist = DIST;
        }
    }
    if (best == -1)
        return 0;
    out->x = (best % navGrid->width) * 4 + navGrid->originX + 2.0f;
    out->y = 0.0f;
    out->z = (best / navGrid->width) * 4 + navGrid->originZ + 2.0f;
    return 1;
}
