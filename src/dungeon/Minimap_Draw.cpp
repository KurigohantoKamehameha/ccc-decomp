#include "game/gfx_cmd_funcs.h"
#include "game/actor_flags.h"
#include "game/angle.h"
#include "game/actor_kinds.h"
#include "game/dungeon_map.h"
#include "game/tex_ref.h"
#include "game/field_obj.h"
#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/minimap.h"
#include "game/actor_funcs.h"
#include "game/save_bit_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/flag_funcs.h"
#include "game/table_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/area_funcs.h"
#include "game/design_data_funcs.h"
#include "game/field_status_funcs.h"
#include "game/minimap_funcs.h"
#include "game/libc_funcs.h"
#include "game/actor_flag_groups.h"
#include "game/vec_ops.h"
#include "game/gfx_funcs.h"

using namespace vec_ops;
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

extern const int g_MinimapKind0Images[2], g_MinimapKind1Images[2], g_MinimapKind4Images[2], g_MinimapDoorImages[2],
    g_MinimapKind6Images[2], g_MinimapKind7Images[2], g_MinimapKind8Images[2], g_MinimapReliefImages[2],
    g_MinimapRoadblockImages[2], g_MinimapGateImages[2], g_MinimapPlayerImages[2], g_MinimapEdgePlayerImages[2];
}

static inline void Sub(Vec3WA &r, const Vec3 &a, const Vec3WA &b)
{
    Vec3WA t;
    Vfpu_Vec3Sub(&t, &a, &b);
    r.x = t.x;
    r.y = t.y;
    r.z = t.z;
}

static inline void SetPos(TexColorVertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
}

static inline void SetUv(TexColorVertex *vertex, float u, float v)
{
    vertex->u = u;
    vertex->v = v;
}

static inline void SetColor(TexColorVertex *vertex, int color)
{
    for (int i = 0; i < 4; i++)
        vertex[i].color = color;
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

static inline void DrawTile(int field, int pri, int area, TexColorVertex (&qa)[4], TexColorVertex (&qb)[4], int show,
    int x, int y, float dx, float dy)
{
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

static inline void DrawActorMark(int pri, int none, Actor *actor, int col, int kind, float dx, float dy)
{
    if (kind == 2) {
        GfxCmd_PushCallback((int)Gfx_SetLinearFilter, 0, pri);
        PUSH(col, 0, 0, 0x1160006, 0, pri, dx, dy, 1.0f, 1.0f, 3.1415927f - Actor_GetYaw(actor));
        GfxCmd_PushCallback((int)Gfx_SetNearestFilter, 0, pri);
    } else if (none == actor->id) {
        PUSH(col, 0, 0, 0x1160008, 0, pri, dx, dy, 2.0f, 2.0f, 0.0f);
    } else {
        PUSH(col, 0, 0, 0x1160008, 0, pri, dx, dy, 1.0f, 1.0f, 0.0f);
    }
}

static inline void DrawTilePart(int pri, int colA, int colB, File **files, float dx, float dy, Part *part, int seen)
{
    File *file = files[part->file];
    float ang = -part->angle;
    int tex = -1;
    if (file->tex != -1)
        tex = file->tex | 0x1160000;
    if (seen)
        PUSH(colA, 0, 0, tex, 0, pri, dx, dy, 1.0f, 1.0f, ang);
    else
        PUSH(colB, 0, 0, tex, 0, pri, dx, dy, 1.0f, 1.0f, ang);
}

void Minimap_Draw(Minimap *map, Marks *marks, float X, float Y, Vec3 *center, int field, float scale, int radius,
    int alpha, int pri, int mode)
{
    if (!map)
        return;
    DungeonMapGrid *grid = ((DungeonMapGrid *)map->grid);
    Cell *cells = ((Cell *)map->cells);
    float originX = grid->originX, oz = grid->originZ;
    int w = grid->width, h = grid->height;
    int cx = (int)((center->x - originX) / scale);
    int cz = (int)((center->z - oz) / scale);
    int area = Area_GetSaveIndex(field);
    if (area == -1)
        return;
    DesignData_GetPartCount((DesignData *)map->resources);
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
        ix = (int)((center->x - originX) * cell) % tile;
        iz = (int)((center->z - oz) * cell) % tile;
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
    signed char *ofs = (signed char *)Table_GetRow(marks->ofs, field);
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
                        DrawTile(field, pri, area, qa, qb, show, x, y, dx, dy);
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
                            if (strstr(files[part->file]->name, "flor_05_a")) {
                                int id = 0x1160001;
                                TexRef *im = (TexRef *)Gfx_UseTexture(id);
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
                                DrawTilePart(pri, colA, colB, files, dx, dy, part, seen);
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
        for (ActorLink *link = head->next; link != head; link = link->next) {
            Actor *actor = link->actor;
            if (actor->kind == ACTOR_KIND_RIVAL_SERVANT)
                continue;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (actor->stateFlags & ACTOR_STATE_INVISIBLE)
                continue;
            int col = colA;
            Vec3WA u, p, d;
            Vec3WA *pu = &u;
            Vec3WA *pp = &p;
            Actor_GetPos(actor, pp);
            Sub(u, *center, *pp);
            d = u;
            float dist = Length(d);
            int kind = actor->kind;
            if (dist > 23.0f && !show && none != actor->id)
                continue;
            float dx = (p.x - originX) * cell;
            float dy = (p.z - oz) * cell;
            if (dist > 23.0f && none != actor->id)
                col = colB;
            if (kind == 2 && mode == 1) {
                int tex[2] = {0x1160006, 0x1160006};
                PUSH(col, 0, 0, tex[mode], 0, pri, SX(dx), SY(dy), 1.0f, 1.0f, 0.0f);
            } else if (mode == 0 && CharaId_IsEnemy(actor->id)) {
                kind = actor->kind;
                dx = SX(dx);
                dy = SY(dy);
                DrawActorMark(pri, none, actor, col, kind, dx, dy);
            }
        }
    }
    if (marks) {
        for (i = 0; i < marks->n; i++) {
            if (!FieldObj_IsEnabledId(marks->e[i].objId))
                continue;
            MinimapMark *mark = &marks->e[i];
            float dx = (mark->x - originX) * cell;
            float dy = (mark->z - oz) * cell;
            int col = colA;
            switch (mark->kind) {
            case 0: {
                int state = Flag_GetTreasure(mark->id);
                if (show || state) {
                    FieldObj *obj = FieldObj_FindByFlags(0x1000, marks->e[i].objId);
                    if (obj && !(obj->flags & FIELD_OBJ_DISABLED)) {
                        dx = SX(dx);
                        dy = SY(dy);
                        if (!state)
                            col = colB;
                        MARK(g_MinimapKind0Images, dx, dy, 0.0f);
                    }
                }
                break;
            }
            case 1: {
                int state = Flag_GetRareTreasure(mark->id);
                if (show || state) {
                    FieldObj *obj = FieldObj_FindByFlags(0x1000, marks->e[i].objId);
                    if (obj && !(obj->flags & FIELD_OBJ_DISABLED)) {
                        float sx = SX(dx);
                        float sy = SY(dy);
                        if (!state)
                            col = colB;
                        MARK(g_MinimapKind1Images, sx, sy, 0.0f);
                    }
                }
                break;
            }
            case 2:
            case 3:
                break;
            case 4: {
                int gx = (int)((mark->x - originX) / scale), gz = (int)((mark->z - oz) / scale);
                if (show || SaveBit_Get(area, gx, gz))
                    MARK(g_MinimapKind4Images, SX(dx), SY(dy), 0.0f);
                break;
            }
            case 5: {
                int gx = (int)((mark->x - originX) / scale), gz = (int)((mark->z - oz) / scale);
                if (!Flag_GetDoor(mark->id) && (show || SaveBit_Get(area, gx, gz)))
                    MARK(g_MinimapDoorImages, SX(dx), SY(dy), marks->e[i].angle);
                break;
            }
            case 6:
                MARK(g_MinimapKind6Images, SX(dx), SY(dy), 0.0f);
                break;
            case 7: {
                int gx = (int)((mark->x - originX) / scale), gz = (int)((mark->z - oz) / scale);
                if (show || SaveBit_Get(area, gx, gz))
                    MARK(g_MinimapKind7Images, SX(dx), SY(dy), 0.0f);
                break;
            }
            case 8:
                if (mark->on)
                    MARK(g_MinimapKind8Images, SX(dx), SY(dy), 0.0f);
                break;
            case 9: {
                int gx = (int)((mark->x - originX) / scale), gz = (int)((mark->z - oz) / scale);
                if (SaveBit_Get(area, gx, gz) && !Flag_GetDoor(marks->e[i].id)) {
                    dx = SX(dx);
                    dy = SY(dy);
                    if (FieldObj_IsReliefId(marks->e[i].objId)) {
                        int ang = (int)(marks->e[i].angle * RAD_TO_DEG);
                        for (int k = -2; k < 3; k++) {
                            if (ang == 0 || ang == 180)
                                MARK(g_MinimapReliefImages, dx + (float)(k * tile), dy, marks->e[i].angle);
                            if (ang == 90 || ang == 270)
                                MARK(g_MinimapReliefImages, dx, dy + (float)(k * tile), marks->e[i].angle);
                        }
                    } else if (FieldObj_IsShinjiWallOrRoadblock(marks->e[i].objId)) {
                        int ang = (int)(marks->e[i].angle * RAD_TO_DEG);
                        for (int k = -1; k < 2; k++) {
                            if (ang == 0 || ang == 180)
                                MARK(g_MinimapRoadblockImages, dx + (float)(k * tile), dy, marks->e[i].angle);
                            if (ang == 90 || ang == 270)
                                MARK(g_MinimapRoadblockImages, dx, dy + (float)(k * tile), marks->e[i].angle);
                        }
                    } else {
                        MARK(g_MinimapGateImages, dx, dy, marks->e[i].angle);
                    }
                }
                break;
            }
            }
        }
    }
    Actor *byKind = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (byKind) {
        GfxCmd_PushCallback((int)Gfx_SetLinearFilter, 0, pri);
        if (mode == 0) {
            float ang = 3.1415927f - Actor_GetYaw(byKind);
            PUSH(colA, 0, 0, g_MinimapPlayerImages[mode], 0, pri, X, Y, 1.0f, 1.0f, ang);
        } else {
            float dx = (center->x - originX) * cell;
            float dy = (center->z - oz) * cell;
            dx = SX(dx);
            dy = SY(dy);
            float ang = 3.1415927f - Actor_GetYaw(byKind);
            PUSH(colA, 0, 0, g_MinimapEdgePlayerImages[mode], 0, pri, dx, dy, 1.0f, 1.0f, ang);
        }
        GfxCmd_PushCallback((int)Gfx_SetNearestFilter, 0, pri);
    }
}
