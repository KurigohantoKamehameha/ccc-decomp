#include "game/dungeon_map.h"
#include "game/tex_ref.h"
#include "game/field_obj.h"
#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/minimap.h"
#include "game/actor_funcs.h"
#define PO(v, a, b, c, l, p, x, y) v, x, y, a, b, c, l, p
extern "C" {
struct Cell {
    int n;
    int idx[6];
};

struct Tile {
    char p0[0x18];
    struct Part *part;
};

struct Part {
    char p0[0x14];
    float angle;
    char p18[8];
    int file;
};

struct File {
    int f0;
    char name[0x48C];
    int tex;
};

struct Marks {
    int n;
    MinimapMark *e;
    struct Arr *ofs;
};

extern Actor g_ActorMgr[4];
int Area_GetSaveIndex(int);
void DesignData_GetPartCount(void *);
int FieldStatus_GetFlags(void);
void *memset(void *, int, unsigned);
signed char *Table_GetRow(struct Arr *, int);
int SaveBit_Get(int, int, int);
int Gfx_DrawPoly(PO(TexColorVertex *, int, int, int, int, int, float, float));
char *strstr(const char *, const char *);
TexRef *Gfx_UseTexture(unsigned);
void Gfx_RotatePoint(float *, float *, float);
int GfxCmd_PushSprite(float, float, float, float, float, int, int, int, int, int, int);
void Vfpu_Vec3Sub(void *, const void *, const void *);
float Vfpu_Sqrtf(float);
int CharaId_IsEnemy(int);
int GfxCmd_PushCallback(void (*)(void), int, int);
void Gfx_SetLinearFilter(void);
void Gfx_SetNearestFilter(void);
int FieldObj_IsEnabledId(int);
int Flag_GetTreasure(int);
FieldObj *FieldObj_FindByFlags(unsigned, int);
int Flag_GetRareTreasure(int);
int Flag_GetDoor(int);
int FieldObj_IsReliefId(int);
int FieldObj_IsShinjiWallOrRoadblock(int);
extern const char D_089BC348[1];
extern const int D_089BC354[2], D_089BC35C[2], D_089BC364[2], D_089BC36C[2], D_089BC374[2], D_089BC37C[2],
    D_089BC384[2], D_089BC38C[2], D_089BC394[2], D_089BC39C[2], D_089BC3A4[2], D_089BC3AC[2];
}

static inline void Sub(Vec3WA &r, const Vec3 &a, const Vec3WA &b)
{
    Vec3WA t;
    Vfpu_Vec3Sub(&t, &a, &b);
    r.x = t.x;
    r.y = t.y;
    r.z = t.z;
}

static inline float Len(const Vec3WA &v)
{
    return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline void SetPos(TexColorVertex *q, float x, float y, float z)
{
    q->x = x;
    q->y = y;
    q->z = z;
}

static inline void SetUv(TexColorVertex *q, float u, float v)
{
    q->u = u;
    q->v = v;
}

static inline void SetColor(TexColorVertex *q, int color)
{
    for (int i = 0; i < 4; i++)
        q[i].color = color;
}

#define QUAD(q)                                                                                                        \
    SetPos(&q[0], 0.0f, 0.0f, 0.0f);                                                                                   \
    SetPos(&q[1], ftile, 0.0f, 0.0f);                                                                                  \
    SetPos(&q[2], 0.0f, ftile, 0.0f);                                                                                  \
    SetPos(&q[3], ftile, ftile, 0.0f);                                                                                 \
    SetUv(&q[0], 0.0f, 0.0f);                                                                                          \
    SetUv(&q[1], ftile, 0.0f);                                                                                         \
    SetUv(&q[2], 0.0f, ftile);                                                                                         \
    SetUv(&q[3], ftile, ftile)
#define PUSH(a, b, c, d, l, p, x, y, sx, sy, r) GfxCmd_PushSprite(x, y, sx, sy, r, a, b, c, d, l, p)
#define POLY(v, a, b, c, l, p, x, y) Gfx_DrawPoly(PO(v, a, b, c, l, p, x, y))
#define SX(v) ((v) - px + X - fx)
#define SY(v) ((v) - pz + Y - fz)
#define MARK(tbl, x, y, ang) PUSH(col, 0, 0, tbl[mode], 0, pri, x, y, 1.0f, 1.0f, ang)

extern "C" void Minimap_Draw(Minimap *map, Marks *marks, Vec3 *c, int field, int radius, int alpha, int pri, int mode,
    float X, float Y, float scale)
{
    if (!map)
        return;
    DungeonMapGrid *grid = ((DungeonMapGrid *)map->grid);
    Cell *cells = ((Cell *)map->cells);
    float ox = grid->originX, oz = grid->originZ;
    int w = grid->width, h = grid->height;
    int cx = (int)((c->x - ox) / scale);
    int cz = (int)((c->z - oz) / scale);
    int area = Area_GetSaveIndex(field);
    if (area == -1)
        return;
    DesignData_GetPartCount((void *)map->resources);
    int colA = alpha << 24 | 0xFFFFFF;
    int colB = (alpha >> 1) << 24 | 0xFFFFFF;
    int x0 = cx - radius;
    if (x0 < 0)
        x0 = 0;
    int x1 = cx + radius;
    if (x1 >= w)
        x1 = w;
    int y0 = cz - radius;
    if (y0 < 0)
        y0 = 0;
    int y1 = cz + radius;
    if (y1 >= h)
        y1 = h;
    int tile = 3;
    if (mode == 0)
        tile = 8;
    Tile *tiles = ((Tile *)map->tiles);
    File **files = ((File **)map->files);
    int flags = FieldStatus_GetFlags();
    TexColorVertex qa[4], qb[4];
    memset(qa, 0, sizeof(qa));
    float ftile = (float)tile;
    QUAD(qa);
    int k = 0;
    int show = flags & 0x10;
    for (; k < 4; k++)
        qa[k].color = colA;
    memset(qb, 0, sizeof(qb));
    QUAD(qb);
    SetColor(qb, colB);
    float cell = ftile * 0.25f;
    int ix, iz;
    if (mode == 0) {
        ix = (int)((c->x - ox) * cell) % tile;
        iz = (int)((c->z - oz) * cell) % tile;
    } else {
        cx = 0;
        cz = 0;
        ix = 0;
        iz = 0;
    }
    float fx = (float)ix;
    float fz = (float)iz;
    float px = (float)(cx * tile);
    float pz = (float)(cz * tile);
    signed char *ofs = Table_GetRow(marks->ofs, field);
    float ofsx = (float)ofs[0];
    float ofsy = (float)ofs[1] + 2.0f;
    int x, y;
    if (tile == 3) {
        for (y = y0; y < y1; y++) {
            for (x = x0; x < x1; x++) {
                int at = y * w + x;
                float dx = (float)((x - cx) * tile) + X - fx + (float)(tile >> 1) + ofsx;
                float dy = (float)((y - cz) * tile) + Y - fz + (float)(tile >> 1) + ofsy;
                Cell *cl = &cells[at];
                int n = cl->n;
                for (int k = 0; k < n; k++) {
                    if (tiles[cl->idx[k]].part) {
                        int seen;
                        if (field == 0x6F)
                            seen = SaveBit_Get(area, x, y - 1);
                        else
                            seen = SaveBit_Get(area, x, y);
                        if (seen || show) {
                            if (seen)
                                POLY(qa, 0, 0, -1, 0, pri, dx, dy);
                            else
                                POLY(qb, 0, 0, -1, 0, pri, dx, dy);
                        }
                    }
                }
            }
        }
    } else {
        for (y = y0; y < y1; y++) {
            for (x = x0; x < x1; x++) {
                int at = y * w + x;
                float dx = (float)((x - cx) * tile) + X - fx + (float)(tile >> 1) + ofsx;
                float dy = (float)((y - cz) * tile) + Y - fz + (float)(tile >> 1) + ofsy;
                Cell *cl = &cells[at];
                int n = cl->n;
                for (int k = 0; k < n; k++) {
                    Part *part = tiles[cl->idx[k]].part;
                    if (part) {
                        int seen;
                        if (field == 0x6F)
                            seen = SaveBit_Get(area, x, y - 1);
                        else
                            seen = SaveBit_Get(area, x, y);
                        if ((seen || show) && files[part->file]) {
                            if (strstr(files[part->file]->name, D_089BC348)) {
                                int id = 0x1160001;
                                TexRef *im = Gfx_UseTexture(id);
                                if (im) {
                                    TexColorVertex q[4];
                                    float size = 1.0f;
                                    float iw = (float)im->halfWidth * size;
                                    float ih = (float)im->halfHeight * size;
                                    memset(q, 0, sizeof(q));
                                    SetPos(&q[0], 7.0f - iw, -ih, 0.0f);
                                    SetPos(&q[1], iw, -ih, 0.0f);
                                    SetPos(&q[2], 7.0f - iw, ih, 0.0f);
                                    SetPos(&q[3], iw, ih, 0.0f);
                                    float ang = -part->angle;
                                    Gfx_RotatePoint(&q[0].x, &q[0].y, ang);
                                    Gfx_RotatePoint(&q[1].x, &q[1].y, ang);
                                    Gfx_RotatePoint(&q[2].x, &q[2].y, ang);
                                    Gfx_RotatePoint(&q[3].x, &q[3].y, ang);
                                    SetUv(&q[0], 7.0f, 0.0f);
                                    q[1].u = (float)im->width;
                                    q[1].v = 0.0f;
                                    q[2].u = 7.0f;
                                    q[2].v = (float)im->height;
                                    q[3].u = (float)im->width;
                                    q[3].v = (float)im->height;
                                    if (seen)
                                        SetColor(q, colA);
                                    else
                                        SetColor(q, colB);
                                    POLY(q, 0, 0, id, 0, pri, dx, dy);
                                }
                            } else {
                                File *f = files[part->file];
                                float ang = -part->angle;
                                int tex = -1;
                                if (f->tex != -1)
                                    tex = f->tex | 0x1160000;
                                if (seen)
                                    PUSH(colA, 0, 0, tex, 0, pri, dx, dy, 1.0f, 1.0f, ang);
                                else
                                    PUSH(colB, 0, 0, tex, 0, pri, dx, dy, 1.0f, 1.0f, ang);
                            }
                        }
                    }
                }
            }
        }
    }
    int i;
    int none = -1;
    for (i = 1; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        for (ActorLink *n = head->next; n != head; n = n->next) {
            Actor *a = n->actor;
            if (a->kind == 3)
                continue;
            if (a->stateFlags & 0x4000)
                continue;
            if (a->stateFlags & 0x10000)
                continue;
            int col = colA;
            Vec3WA u, p, d;
            Vec3WA *pu = &u;
            Vec3WA *pp = &p;
            Actor_GetPos(a, pp);
            Sub(u, *c, *pp);
            d = u;
            float dist = Len(d);
            int kind = a->kind;
            if (dist > 23.0f && !show && none != a->id)
                continue;
            float dx = (p.x - ox) * cell;
            float dy = (p.z - oz) * cell;
            if (dist > 23.0f && none != a->id)
                col = colB;
            if (kind == 2 && mode == 1) {
                int tex[2] = {0x1160006, 0x1160006};
                PUSH(col, 0, 0, tex[mode], 0, pri, SX(dx), SY(dy), 1.0f, 1.0f, 0.0f);
            } else if (mode == 0 && CharaId_IsEnemy(a->id)) {
                kind = a->kind;
                dx = SX(dx);
                dy = SY(dy);
                if (kind == 2) {
                    GfxCmd_PushCallback(Gfx_SetLinearFilter, 0, pri);
                    PUSH(col, 0, 0, 0x1160006, 0, pri, dx, dy, 1.0f, 1.0f, 3.1415927f - Actor_GetYaw(a));
                    GfxCmd_PushCallback(Gfx_SetNearestFilter, 0, pri);
                } else if (none == a->id) {
                    PUSH(col, 0, 0, 0x1160008, 0, pri, dx, dy, 2.0f, 2.0f, 0.0f);
                } else {
                    PUSH(col, 0, 0, 0x1160008, 0, pri, dx, dy, 1.0f, 1.0f, 0.0f);
                }
            }
        }
    }
    if (marks) {
        for (i = 0; i < marks->n; i++) {
            if (!FieldObj_IsEnabledId(marks->e[i].objId))
                continue;
            MinimapMark *e = &marks->e[i];
            float dx = (e->x - ox) * cell;
            float dy = (e->z - oz) * cell;
            int col = colA;
            switch (e->kind) {
            case 0: {
                int state = Flag_GetTreasure(e->id);
                if (show || state) {
                    FieldObj *obj = FieldObj_FindByFlags(0x1000, marks->e[i].objId);
                    if (obj && !(obj->flags & 0x10000)) {
                        dx = SX(dx);
                        dy = SY(dy);
                        if (!state)
                            col = colB;
                        MARK(D_089BC354, dx, dy, 0.0f);
                    }
                }
                break;
            }
            case 1: {
                int state = Flag_GetRareTreasure(e->id);
                if (show || state) {
                    FieldObj *obj = FieldObj_FindByFlags(0x1000, marks->e[i].objId);
                    if (obj && !(obj->flags & 0x10000)) {
                        float sx = SX(dx);
                        float sy = SY(dy);
                        if (!state)
                            col = colB;
                        MARK(D_089BC35C, sx, sy, 0.0f);
                    }
                }
                break;
            }
            case 2:
            case 3:
                break;
            case 4: {
                int gx = (int)((e->x - ox) / scale), gz = (int)((e->z - oz) / scale);
                if (show || SaveBit_Get(area, gx, gz))
                    MARK(D_089BC364, SX(dx), SY(dy), 0.0f);
                break;
            }
            case 5: {
                int gx = (int)((e->x - ox) / scale), gz = (int)((e->z - oz) / scale);
                if (!Flag_GetDoor(e->id) && (show || SaveBit_Get(area, gx, gz)))
                    MARK(D_089BC36C, SX(dx), SY(dy), marks->e[i].angle);
                break;
            }
            case 6:
                MARK(D_089BC374, SX(dx), SY(dy), 0.0f);
                break;
            case 7: {
                int gx = (int)((e->x - ox) / scale), gz = (int)((e->z - oz) / scale);
                if (show || SaveBit_Get(area, gx, gz))
                    MARK(D_089BC37C, SX(dx), SY(dy), 0.0f);
                break;
            }
            case 8:
                if (e->on)
                    MARK(D_089BC384, SX(dx), SY(dy), 0.0f);
                break;
            case 9: {
                int gx = (int)((e->x - ox) / scale), gz = (int)((e->z - oz) / scale);
                if (SaveBit_Get(area, gx, gz) && !Flag_GetDoor(marks->e[i].id)) {
                    dx = SX(dx);
                    dy = SY(dy);
                    if (FieldObj_IsReliefId(marks->e[i].objId)) {
                        int ang = (int)(marks->e[i].angle * 57.29578f);
                        for (int k = -2; k < 3; k++) {
                            if (ang == 0 || ang == 180)
                                MARK(D_089BC38C, dx + (float)(k * tile), dy, marks->e[i].angle);
                            if (ang == 90 || ang == 270)
                                MARK(D_089BC38C, dx, dy + (float)(k * tile), marks->e[i].angle);
                        }
                    } else if (FieldObj_IsShinjiWallOrRoadblock(marks->e[i].objId)) {
                        int ang = (int)(marks->e[i].angle * 57.29578f);
                        for (int k = -1; k < 2; k++) {
                            if (ang == 0 || ang == 180)
                                MARK(D_089BC394, dx + (float)(k * tile), dy, marks->e[i].angle);
                            if (ang == 90 || ang == 270)
                                MARK(D_089BC394, dx, dy + (float)(k * tile), marks->e[i].angle);
                        }
                    } else {
                        MARK(D_089BC39C, dx, dy, marks->e[i].angle);
                    }
                }
                break;
            }
            }
        }
    }
    Actor *pl = Actor_FindByKind(0);
    if (pl) {
        GfxCmd_PushCallback(Gfx_SetLinearFilter, 0, pri);
        if (mode == 0) {
            float ang = 3.1415927f - Actor_GetYaw(pl);
            PUSH(colA, 0, 0, D_089BC3A4[mode], 0, pri, X, Y, 1.0f, 1.0f, ang);
        } else {
            float dx = (c->x - ox) * cell;
            float dy = (c->z - oz) * cell;
            dx = SX(dx);
            dy = SY(dy);
            float ang = 3.1415927f - Actor_GetYaw(pl);
            PUSH(colA, 0, 0, D_089BC3AC[mode], 0, pri, dx, dy, 1.0f, 1.0f, ang);
        }
        GfxCmd_PushCallback(Gfx_SetNearestFilter, 0, pri);
    }
}
