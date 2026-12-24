#include "game/dungeon_map.h"
#include "game/vec.h"
#include "game/minimap.h"
#include "game/area_funcs.h"
#include "game/libc_funcs.h"
#include "game/minimap_funcs.h"
#include "game/save_bit_funcs.h"

extern "C" {
typedef struct Off {
    int dx;
    int dy;
} Off;

typedef struct RoomObj {
    char pad0[0x24];
    unsigned int flags;
} RoomObj;

typedef struct Room {
    char pad0[0x18];
    RoomObj *obj;
} Room;

typedef struct Cell {
    int used;
    int room;
    char pad8[0x14];
} Cell;

extern Off D_08A29454[9];

void Minimap_RevealAround(Minimap *m, Vec3 *pos, int area)
{
    Off offs[9];
    int bits;
    memcpy(offs, D_08A29454, 0x48);
    bits = Area_GetSaveIndex(area);
    if (bits != -1 && m != 0) {
        int cx = (pos->x - ((DungeonMapGrid *)m->grid)->originX) * 0.25f;
        int cy = (pos->z - ((DungeonMapGrid *)m->grid)->originZ) * 0.25f;
        int i;
        for (i = 0; i < 9; i++) {
            int x = cx + offs[i].dx;
            int y;
            Cell *c;
            RoomObj *obj;
            if (x < 0 || x >= ((DungeonMapGrid *)m->grid)->width)
                continue;
            y = cy + offs[i].dy;
            if (y < 0 || y >= ((DungeonMapGrid *)m->grid)->height)
                continue;
            c = &((Cell *)m->cells)[y * ((DungeonMapGrid *)m->grid)->width + x];
            if (c->used == 0)
                continue;
            obj = ((Room *)m->tiles)[c->room].obj;
            if (obj != 0 && i != 0 && (obj->flags & 0x10000))
                continue;
            if (area == 0x6F)
                SaveBit_Set(bits, x, y - 1);
            else
                SaveBit_Set(bits, x, y);
        }
    }
}
}
