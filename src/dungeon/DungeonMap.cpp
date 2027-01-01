#include "game/ref.h"
#include "game/addr.h"
#include "game/file_buffer.h"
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

void DungeonMap_Relocate(void *mapArg)
{
    H *map = (H *)mapArg;
    if (!map || (map->flags & 1))
        return;
    map->entries = map->entries ? map->entries + (Addr)&map->entries : 0;
    map->cells = map->cells ? map->cells + (Addr)&map->cells : 0;
    map->flags |= 1;
}

void *DungeonMap_Load(const char *path)
{
    FileBuffer unused;
    FileBuffer_Ctor(&unused);
    void *map = File_Load(path, 0, 0, -1, 0, 0);
    DungeonMap_Relocate(map);
    FileBuffer_Dtor(&unused, 2);
    return map;
}

typedef struct Cell {
    int n;
    int v[6];
} Cell;

typedef struct Grid {
    int f0;
    REF(CollisionMesh) map;
    int pad8[3];
    int count;
    int pad18[2];
    REF(Cell) cells;
} Grid;

#define CELL(p)                                                                                                        \
    x = (int)((p->x - originX) * 0.25f);                                                                               \
    z = (int)((p->z - originZ) * 0.25f);                                                                               \
    if (x < 0 || x >= width || z < 0 || z >= depth)                                                                    \
        return 0;
#define LAST(r)                                                                                                        \
    {                                                                                                                  \
        Cell *c = &cells[z * width + x];                                                                               \
        int n = c->n;                                                                                                  \
        for (int i = 0; i < n; i++)                                                                                    \
            r = c->v[i];                                                                                               \
    }

int DungeonMap_IsBetween(DungeonMap *dungeonMap, Vec3 *position, Vec3 *from, Vec3 *to)
{
    if (!(((int)g_GameState.flags) & GAME_DUNGEON))
        return 0;
    Grid *grid = (Grid *)AS_POINTER(dungeonMap->flags);
    if (!grid)
        return 0;
    CollisionMesh *map = grid->map;
    if (!map)
        return 0;
    float originX = map->originX, originZ = map->originZ;
    int width = map->width, depth = map->depth;
    int x, z;
    CELL(position)
    Cell *cells = grid->cells;
    int room = -1, firstRoom = -1, lastRoom = -1;
    if (!grid->count)
        return 0;
    LAST(room)
    {
        int x, z;
        CELL(from) LAST(firstRoom)
    }
    {
        int x, z;
        CELL(to) LAST(lastRoom)
    }
    if (lastRoom < firstRoom) {
        int swapped = firstRoom;
        firstRoom = lastRoom;
        lastRoom = swapped;
    }
    if (room < firstRoom || lastRoom < room)
        return 0;
    return 1;
}
