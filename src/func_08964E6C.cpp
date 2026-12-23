extern "C" {
typedef struct Cell { int n; int v[6]; } Cell;
typedef struct Map { int pad0[9]; short w, h; float ox, oz; } Map;
typedef struct Grid { int f0; Map *map; int pad8[3]; int count; int pad18[2]; Cell *cells; } Grid;
typedef struct Own { int pad[3]; Grid *grid; } Own;
typedef struct V3 { float x, y, z; } V3;
typedef struct GS { int f0; int flags; } GS;
extern GS g_GameState;
#define CELL(p) x = (int)((p->x - ox) * 0.25f); z = (int)((p->z - oz) * 0.25f); if (x < 0 || x >= w || z < 0 || z >= h) return 0;
#define LAST(r) { Cell *c = &cells[z * w + x]; int n = c->n; for (int i = 0; i < n; i++) r = c->v[i]; }
int func_08964E6C(Own *o, V3 *p, V3 *a, V3 *b)
{
    if (!(g_GameState.flags & 0x40)) return 0;
    Grid *grid = o->grid;
    if (!grid) return 0;
    Map *map = grid->map;
    if (!map) return 0;
    float ox = map->ox, oz = map->oz;
    int w = map->w, h = map->h;
    int x, z;
    CELL(p)
    Cell *cells = grid->cells;
    int r0 = -1, r1 = -1, r2 = -1;
    if (!grid->count) return 0;
    LAST(r0)
    { int x, z; CELL(a) LAST(r1) }
    { int x, z; CELL(b) LAST(r2) }
    if (r2 < r1) { int t = r1; r1 = r2; r2 = t; }
    if (r0 < r1 || r2 < r0) return 0;
    return 1;
}
}
