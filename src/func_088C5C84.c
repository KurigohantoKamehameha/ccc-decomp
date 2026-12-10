typedef struct Off { int dx; int dy; } Off;
typedef struct Vec { float x; float y; float z; } Vec;
typedef struct Info { char pad0[0x24]; short w; short h; float ox; float oz; } Info;
typedef struct RoomObj { char pad0[0x24]; unsigned int flags; } RoomObj;
typedef struct Room { char pad0[0x18]; RoomObj *obj; } Room;
typedef struct Cell { int used; int room; char pad8[0x1C - 8]; } Cell;
typedef struct Map { int f0; Info *info; char pad8[0x14 - 8]; Room *rooms; char pad18[0x20 - 0x18]; Cell *cells; } Map;
extern Off D_08A29454[9];
void *memcpy(void *d, const void *s, unsigned int n);
int func_0896ACBC(int area);
void SaveBit_Set(int bits, int x, int y);
void func_088C5C84(Map *m, Vec *pos, int area)
{
    Off offs[9];
    int bits;
    memcpy(offs, D_08A29454, 0x48);
    bits = func_0896ACBC(area);
    if (bits != -1 && m != 0) {
        int cx = (pos->x - m->info->ox) * 0.25f;
        int cy = (pos->z - m->info->oz) * 0.25f;
        int i;
        for (i = 0; i < 9; i++) {
            int x = cx + offs[i].dx;
            int y;
            Cell *c;
            RoomObj *obj;
            if (x < 0 || x >= m->info->w)
                continue;
            y = cy + offs[i].dy;
            if (y < 0 || y >= m->info->h)
                continue;
            c = &m->cells[y * m->info->w + x];
            if (c->used == 0)
                continue;
            obj = m->rooms[c->room].obj;
            if (obj != 0 && i != 0 && (obj->flags & 0x10000))
                continue;
            if (area == 0x6F)
                SaveBit_Set(bits, x, y - 1);
            else
                SaveBit_Set(bits, x, y);
        }
    }
}
