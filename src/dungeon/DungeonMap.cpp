#include "game/dungeon_map.h"
#include "game/collision.h"
#include "game/dungeon_map_funcs.h"
#include "game/file_buffer_funcs.h"
#include "game/file_funcs.h"
#include "game/game_flags.h"
#include "game/save.h"
#include "game/vec.h"

struct H {
    char p[0xC];
    int flags;
    char q[4];
    int entries;
    char r[8];
    int cells;
};

void DungeonMap_Relocate(void *hArg)
{
    H *h = (H *)hArg;
    if (!h || (h->flags & 1))
        return;
    h->entries = h->entries ? h->entries + (int)&h->entries : 0;
    h->cells = h->cells ? h->cells + (int)&h->cells : 0;
    h->flags |= 1;
}

void *DungeonMap_Load(char *param_1)
{
    void *pvVar1;
    unsigned char auStack_30[28];

    FileBuffer_Ctor((FileBuffer *)auStack_30);
    pvVar1 = File_Load(param_1, 0, (int)((unsigned int *)0x0), -1, (int)((unsigned char *)0x0), 0);
    DungeonMap_Relocate(pvVar1);
    FileBuffer_Dtor((FileBuffer *)auStack_30, 2);
    return pvVar1;
}

typedef struct Cell {
    int n;
    int v[6];
} Cell;

typedef struct Grid {
    int f0;
    CollisionMesh *map;
    int pad8[3];
    int count;
    int pad18[2];
    Cell *cells;
} Grid;

#define CELL(p)                                                                                                        \
    x = (int)((p->x - ox) * 0.25f);                                                                                    \
    z = (int)((p->z - oz) * 0.25f);                                                                                    \
    if (x < 0 || x >= w || z < 0 || z >= h)                                                                            \
        return 0;
#define LAST(r)                                                                                                        \
    {                                                                                                                  \
        Cell *c = &cells[z * w + x];                                                                                   \
        int n = c->n;                                                                                                  \
        for (int i = 0; i < n; i++)                                                                                    \
            r = c->v[i];                                                                                               \
    }

int DungeonMap_IsBetween(void *o, Vec3 *position, Vec3 *from, Vec3 *to)
{
    if (!(((int)g_GameState.flags) & GAME_DUNGEON))
        return 0;
    Grid *grid = (Grid *)(((DungeonMap *)o)->flags);
    if (!grid)
        return 0;
    CollisionMesh *map = grid->map;
    if (!map)
        return 0;
    float ox = map->originX, oz = map->originZ;
    int w = map->width, h = map->depth;
    int x, z;
    CELL(position)
    Cell *cells = grid->cells;
    int r0 = -1, r1 = -1, r2 = -1;
    if (!grid->count)
        return 0;
    LAST(r0)
    {
        int x, z;
        CELL(from) LAST(r1)
    }
    {
        int x, z;
        CELL(to) LAST(r2)
    }
    if (r2 < r1) {
        int t = r1;
        r1 = r2;
        r2 = t;
    }
    if (r0 < r1 || r2 < r0)
        return 0;
    return 1;
}
