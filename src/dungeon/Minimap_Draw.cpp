#include "game/ref.h"
#include "game/addr.h"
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
    REF(struct Part) part;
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
    REF(MinimapMark) e;
    REF(struct Arr) ofs;
};

extern const int g_MinimapKind0Images[2], g_MinimapKind1Images[2], g_MinimapKind4Images[2], g_MinimapDoorImages[2],
    g_MinimapKind6Images[2], g_MinimapKind7Images[2], g_MinimapKind8Images[2], g_MinimapReliefImages[2],
    g_MinimapRoadblockImages[2], g_MinimapGateImages[2], g_MinimapPlayerImages[2], g_MinimapEdgePlayerImages[2];
}

static inline void Sub(Vec3WA &out, const Vec3 &a, const Vec3WA &b)
{
    Vec3WA diff;
    Vfpu_Vec3Sub(&diff, &a, &b);
    out.x = diff.x;
    out.y = diff.y;
    out.z = diff.z;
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
    SetPos(&q[1], tileSizeF, 0.0f, 0.0f);                                                                              \
    SetPos(&q[2], 0.0f, tileSizeF, 0.0f);                                                                              \
    SetPos(&q[3], tileSizeF, tileSizeF, 0.0f);                                                                         \
    SetUv(&q[0], 0.0f, 0.0f);                                                                                          \
    SetUv(&q[1], tileSizeF, 0.0f);                                                                                     \
    SetUv(&q[2], 0.0f, tileSizeF);                                                                                     \
    SetUv(&q[3], tileSizeF, tileSizeF)
#define PUSH(a, b, c, d, l, p, x, y, sx, sy, r) GfxCmd_PushSprite(x, y, sx, sy, r, a, b, c, d, l, p)
#define POLY(v, a, b, c, l, p, x, y) Gfx_DrawPoly(PO(v, a, b, c, l, p, x, y))
#define SX(v) ((v) - centerPixelX + screenX - shiftX)
#define SY(v) ((v) - centerPixelZ + screenY - shiftZ)
#define MARK(tbl, x, y, ang) PUSH(color, 0, 0, tbl[mode], 0, priority, x, y, 1.0f, 1.0f, ang)

static inline void DrawTile(int field, int priority, int area, TexColorVertex (&seenQuad)[4],
    TexColorVertex (&unseenQuad)[4], int showsAll, int x, int y, float dx, float dy)
{
    int seen;
    if (field == 0x6F)
        seen = SaveBit_Get(area, x, y - 1);
    else
        seen = SaveBit_Get(area, x, y);
    if (seen || showsAll) {
        if (seen)
            POLY(seenQuad, 0, 0, -1, 0, priority, dx, dy);
        else
            POLY(unseenQuad, 0, 0, -1, 0, priority, dx, dy);
    }
}

static inline void DrawActorMark(int priority, int markedId, Actor *actor, int color, int kind, float dx, float dy)
{
    if (kind == 2) {
        GfxCmd_PushCallback((Addr)Gfx_SetLinearFilter, 0, priority);
        PUSH(color, 0, 0, 0x1160006, 0, priority, dx, dy, 1.0f, 1.0f, 3.1415927f - Actor_GetYaw(actor));
        GfxCmd_PushCallback((Addr)Gfx_SetNearestFilter, 0, priority);
    } else if (markedId == actor->id) {
        PUSH(color, 0, 0, 0x1160008, 0, priority, dx, dy, 2.0f, 2.0f, 0.0f);
    } else {
        PUSH(color, 0, 0, 0x1160008, 0, priority, dx, dy, 1.0f, 1.0f, 0.0f);
    }
}

static inline void DrawTilePart(
    int priority, int seenColor, int unseenColor, REF(File) * files, float dx, float dy, Part *part, int seen)
{
    File *file = files[part->file];
    float angle = -part->angle;
    int texture = -1;
    if (file->tex != -1)
        texture = file->tex | 0x1160000;
    if (seen)
        PUSH(seenColor, 0, 0, texture, 0, priority, dx, dy, 1.0f, 1.0f, angle);
    else
        PUSH(unseenColor, 0, 0, texture, 0, priority, dx, dy, 1.0f, 1.0f, angle);
}

void Minimap_Draw(Minimap *map, Marks *marks, float screenX, float screenY, Vec3 *center, int field, float scale,
    int radius, int alpha, int priority, int mode)
{
    if (!map)
        return;
    DungeonMapGrid *grid = ((DungeonMapGrid *)map->grid);
    Cell *cells = ((Cell *)map->cells);
    float originX = grid->originX, originZ = grid->originZ;
    int width = grid->width, height = grid->height;
    int centerX = (int)((center->x - originX) / scale);
    int centerZ = (int)((center->z - originZ) / scale);
    int area = Area_GetSaveIndex(field);
    if (area == -1)
        return;
    DesignData_GetPartCount((DesignData *)map->resources);
    int seenColor = alpha << 24 | 0xFFFFFF;
    int unseenColor = (alpha >> 1) << 24 | 0xFFFFFF;
    int firstX = centerX - radius;
    if (firstX < 0)
        firstX = 0;
    int endX = centerX + radius;
    if (endX >= width)
        endX = width;
    int firstY = centerZ - radius;
    if (firstY < 0)
        firstY = 0;
    int endY = centerZ + radius;
    if (endY >= height)
        endY = height;
    int tileSize = 3;
    if (mode == 0)
        tileSize = 8;
    Tile *tiles = ((Tile *)map->tiles);
    REF(File) *files = ((REF(File) *)map->files);
    int flags = FieldStatus_GetFlags();
    TexColorVertex seenQuad[4], unseenQuad[4];
    memset(seenQuad, 0, sizeof(seenQuad));
    float tileSizeF = (float)tileSize;
    QUAD(seenQuad);
    int k = 0;
    int showsAll = flags & 0x10;
    for (; k < 4; k++)
        seenQuad[k].color = seenColor;
    memset(unseenQuad, 0, sizeof(unseenQuad));
    QUAD(unseenQuad);
    SetColor(unseenQuad, unseenColor);
    float pixelsPerUnit = tileSizeF * 0.25f;
    int offsetX, offsetZ;
    if (mode == 0) {
        offsetX = (int)((center->x - originX) * pixelsPerUnit) % tileSize;
        offsetZ = (int)((center->z - originZ) * pixelsPerUnit) % tileSize;
    } else {
        centerX = 0;
        centerZ = 0;
        offsetX = 0;
        offsetZ = 0;
    }
    float shiftX = (float)offsetX;
    float shiftZ = (float)offsetZ;
    float centerPixelX = (float)(centerX * tileSize);
    float centerPixelZ = (float)(centerZ * tileSize);
    signed char *areaOffset = (signed char *)Table_GetRow(marks->ofs, field);
    float areaOffsetX = (float)areaOffset[0];
    float areaOffsetY = (float)areaOffset[1] + 2.0f;
    int x, y;
    if (tileSize == 3) {
        for (y = firstY; y < endY; y++) {
            for (x = firstX; x < endX; x++) {
                int cellIndex = y * width + x;
                float dx = (float)((x - centerX) * tileSize) + screenX - shiftX + (float)(tileSize >> 1) + areaOffsetX;
                float dy = (float)((y - centerZ) * tileSize) + screenY - shiftZ + (float)(tileSize >> 1) + areaOffsetY;
                Cell *tileCell = &cells[cellIndex];
                int n = tileCell->n;
                for (int k = 0; k < n; k++) {
                    if (tiles[tileCell->idx[k]].part) {
                        DrawTile(field, priority, area, seenQuad, unseenQuad, showsAll, x, y, dx, dy);
                    }
                }
            }
        }
    } else {
        for (y = firstY; y < endY; y++) {
            for (x = firstX; x < endX; x++) {
                int cellIndex = y * width + x;
                float dx = (float)((x - centerX) * tileSize) + screenX - shiftX + (float)(tileSize >> 1) + areaOffsetX;
                float dy = (float)((y - centerZ) * tileSize) + screenY - shiftZ + (float)(tileSize >> 1) + areaOffsetY;
                Cell *tileCell = &cells[cellIndex];
                int n = tileCell->n;
                for (int k = 0; k < n; k++) {
                    Part *part = tiles[tileCell->idx[k]].part;
                    if (part) {
                        int seen;
                        if (field == 0x6F)
                            seen = SaveBit_Get(area, x, y - 1);
                        else
                            seen = SaveBit_Get(area, x, y);
                        if ((seen || showsAll) && files[part->file]) {
                            if (strstr(files[part->file]->name, "flor_05_a")) {
                                int id = 0x1160001;
                                TexRef *image = (TexRef *)Gfx_UseTexture(id);
                                if (image) {
                                    TexColorVertex q[4];
                                    float size = 1.0f;
                                    float halfWidth = (float)image->halfWidth * size;
                                    float halfHeight = (float)image->halfHeight * size;
                                    memset(q, 0, sizeof(q));
                                    SetPos(&q[0], 7.0f - halfWidth, -halfHeight, 0.0f);
                                    SetPos(&q[1], halfWidth, -halfHeight, 0.0f);
                                    SetPos(&q[2], 7.0f - halfWidth, halfHeight, 0.0f);
                                    SetPos(&q[3], halfWidth, halfHeight, 0.0f);
                                    float angle = -part->angle;
                                    Gfx_RotatePoint(&q[0].x, &q[0].y, angle);
                                    Gfx_RotatePoint(&q[1].x, &q[1].y, angle);
                                    Gfx_RotatePoint(&q[2].x, &q[2].y, angle);
                                    Gfx_RotatePoint(&q[3].x, &q[3].y, angle);
                                    SetUv(&q[0], 7.0f, 0.0f);
                                    q[1].u = (float)image->width;
                                    q[1].v = 0.0f;
                                    q[2].u = 7.0f;
                                    q[2].v = (float)image->height;
                                    q[3].u = (float)image->width;
                                    q[3].v = (float)image->height;
                                    if (seen)
                                        SetColor(q, seenColor);
                                    else
                                        SetColor(q, unseenColor);
                                    POLY(q, 0, 0, id, 0, priority, dx, dy);
                                }
                            } else {
                                DrawTilePart(priority, seenColor, unseenColor, files, dx, dy, part, seen);
                            }
                        }
                    }
                }
            }
        }
    }
    int i;
    int markedId = -1;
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
            int color = seenColor;
            Vec3WA toCenter, actorPos, distanceVec;
            Vec3WA *toCenterPtr = &toCenter;
            Vec3WA *actorPosPtr = &actorPos;
            Actor_GetPos(actor, actorPosPtr);
            Sub(toCenter, *center, *actorPosPtr);
            distanceVec = toCenter;
            float dist = Length(distanceVec);
            int kind = actor->kind;
            if (dist > 23.0f && !showsAll && markedId != actor->id)
                continue;
            float dx = (actorPos.x - originX) * pixelsPerUnit;
            float dy = (actorPos.z - originZ) * pixelsPerUnit;
            if (dist > 23.0f && markedId != actor->id)
                color = unseenColor;
            if (kind == 2 && mode == 1) {
                int textures[2] = {0x1160006, 0x1160006};
                PUSH(color, 0, 0, textures[mode], 0, priority, SX(dx), SY(dy), 1.0f, 1.0f, 0.0f);
            } else if (mode == 0 && CharaId_IsEnemy(actor->id)) {
                kind = actor->kind;
                dx = SX(dx);
                dy = SY(dy);
                DrawActorMark(priority, markedId, actor, color, kind, dx, dy);
            }
        }
    }
    if (marks) {
        for (i = 0; i < marks->n; i++) {
            if (!FieldObj_IsEnabledId(marks->e[i].objId))
                continue;
            MinimapMark *mark = &marks->e[i];
            float dx = (mark->x - originX) * pixelsPerUnit;
            float dy = (mark->z - originZ) * pixelsPerUnit;
            int color = seenColor;
            switch (mark->kind) {
            case 0: {
                int state = Flag_GetTreasure(mark->id);
                if (showsAll || state) {
                    FieldObj *obj = FieldObj_FindByFlags(0x1000, marks->e[i].objId);
                    if (obj && !(obj->flags & FIELD_OBJ_DISABLED)) {
                        dx = SX(dx);
                        dy = SY(dy);
                        if (!state)
                            color = unseenColor;
                        MARK(g_MinimapKind0Images, dx, dy, 0.0f);
                    }
                }
                break;
            }
            case 1: {
                int state = Flag_GetRareTreasure(mark->id);
                if (showsAll || state) {
                    FieldObj *obj = FieldObj_FindByFlags(0x1000, marks->e[i].objId);
                    if (obj && !(obj->flags & FIELD_OBJ_DISABLED)) {
                        float sx = SX(dx);
                        float sy = SY(dy);
                        if (!state)
                            color = unseenColor;
                        MARK(g_MinimapKind1Images, sx, sy, 0.0f);
                    }
                }
                break;
            }
            case 2:
            case 3:
                break;
            case 4: {
                int cellX = (int)((mark->x - originX) / scale), cellZ = (int)((mark->z - originZ) / scale);
                if (showsAll || SaveBit_Get(area, cellX, cellZ))
                    MARK(g_MinimapKind4Images, SX(dx), SY(dy), 0.0f);
                break;
            }
            case 5: {
                int cellX = (int)((mark->x - originX) / scale), cellZ = (int)((mark->z - originZ) / scale);
                if (!Flag_GetDoor(mark->id) && (showsAll || SaveBit_Get(area, cellX, cellZ)))
                    MARK(g_MinimapDoorImages, SX(dx), SY(dy), marks->e[i].angle);
                break;
            }
            case 6:
                MARK(g_MinimapKind6Images, SX(dx), SY(dy), 0.0f);
                break;
            case 7: {
                int cellX = (int)((mark->x - originX) / scale), cellZ = (int)((mark->z - originZ) / scale);
                if (showsAll || SaveBit_Get(area, cellX, cellZ))
                    MARK(g_MinimapKind7Images, SX(dx), SY(dy), 0.0f);
                break;
            }
            case 8:
                if (mark->on)
                    MARK(g_MinimapKind8Images, SX(dx), SY(dy), 0.0f);
                break;
            case 9: {
                int cellX = (int)((mark->x - originX) / scale), cellZ = (int)((mark->z - originZ) / scale);
                if (SaveBit_Get(area, cellX, cellZ) && !Flag_GetDoor(marks->e[i].id)) {
                    dx = SX(dx);
                    dy = SY(dy);
                    if (FieldObj_IsReliefId(marks->e[i].objId)) {
                        int angle = (int)(marks->e[i].angle * RAD_TO_DEG);
                        for (int k = -2; k < 3; k++) {
                            if (angle == 0 || angle == 180)
                                MARK(g_MinimapReliefImages, dx + (float)(k * tileSize), dy, marks->e[i].angle);
                            if (angle == 90 || angle == 270)
                                MARK(g_MinimapReliefImages, dx, dy + (float)(k * tileSize), marks->e[i].angle);
                        }
                    } else if (FieldObj_IsShinjiWallOrRoadblock(marks->e[i].objId)) {
                        int angle = (int)(marks->e[i].angle * RAD_TO_DEG);
                        for (int k = -1; k < 2; k++) {
                            if (angle == 0 || angle == 180)
                                MARK(g_MinimapRoadblockImages, dx + (float)(k * tileSize), dy, marks->e[i].angle);
                            if (angle == 90 || angle == 270)
                                MARK(g_MinimapRoadblockImages, dx, dy + (float)(k * tileSize), marks->e[i].angle);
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
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (player) {
        GfxCmd_PushCallback((Addr)Gfx_SetLinearFilter, 0, priority);
        if (mode == 0) {
            float angle = 3.1415927f - Actor_GetYaw(player);
            PUSH(seenColor, 0, 0, g_MinimapPlayerImages[mode], 0, priority, screenX, screenY, 1.0f, 1.0f, angle);
        } else {
            float dx = (center->x - originX) * pixelsPerUnit;
            float dy = (center->z - originZ) * pixelsPerUnit;
            dx = SX(dx);
            dy = SY(dy);
            float angle = 3.1415927f - Actor_GetYaw(player);
            PUSH(seenColor, 0, 0, g_MinimapEdgePlayerImages[mode], 0, priority, dx, dy, 1.0f, 1.0f, angle);
        }
        GfxCmd_PushCallback((Addr)Gfx_SetNearestFilter, 0, priority);
    }
}
