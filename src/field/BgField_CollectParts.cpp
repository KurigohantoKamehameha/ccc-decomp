#include "game/block_cell.h"
#include "game/design_parts.h"
#include "game/save.h"
#include "game/bg_field.h"
#include "game/vec.h"
#include "game/dungeon_map.h"
#include "game/field_model.h"
#include "game/game_flags.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"
#include "game/field_funcs.h"
#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/vec_ops.h"

using namespace vec_ops;

struct PartEntryInit {
    FieldModel *model;
    int index, flags;
    float alpha, rotationY;
    int p14[3];
    Vec3WA position;

    PartEntryInit()
    {
        model = 0;
        index = -1;
        flags = 0;
        alpha = 0.0f;
        rotationY = 0.0f;
        Vec3WA z;
        z.z = z.y = z.x = 0.0f;
        position.x = z.x;
        position.y = z.y;
        position.z = z.z;
    }
};

struct AnimPartEntryInit : PartEntryInit {
    Model animModel;

    AnimPartEntryInit() { Model_Ctor(&animModel); }

    ~AnimPartEntryInit()
    {
        Model_Unload(&animModel);
        Model_Dtor(&animModel, 2);
    }
};

extern "C" {
void BgField_AddPart(BgField *, const PartEntryInit &);
void BgField_AddAnimPart(BgField *, const AnimPartEntryInit &);
}

void BgField_CollectParts(BgField *bgField, Vec3WA *pos, float cellSize)
{
    Vec3WA delta;
    Vec3WA t;
    Vec3WA *pt = &t;
    if ((((int)g_GameState.flags) & GAME_DUNGEON) && !(((int)bgField->flags) & 2) && bgField->map) {
        DungeonMapGrid *grid = ((DungeonMapGrid *)bgField->map->grid);
        if (!grid)
            return;
        float originX = grid->originX, originZ = grid->originZ;
        int cellX = (int)((pos->x - originX) / cellSize);
        int cellZ = (int)((pos->z - originZ) / cellSize);
        int width = grid->width;
        int height = grid->height;
        int radius = 8;
        int x0, x1, z0, z1;
        int big = Field_HasFlag(0x80000);
        void *design = bgField->map->design;
        if (big)
            radius = 16;
        if (DesignData_GetPartCount((DesignData *)design) >= 11) {
            x0 = cellX - radius;
            if (x0 < 0)
                x0 = 0;
            x1 = cellX + radius;
            if (x1 >= width)
                x1 = width;
            z0 = cellZ - radius;
            if (z0 < 0)
                z0 = 0;
            z1 = cellZ + radius;
            if (z1 >= height)
                z1 = height;
        } else {
            x0 = 0;
            width = 1;
            x1 = 1;
            z0 = 0;
            z1 = 1;
        }
        BlockCell *cells = ((BlockCell *)bgField->map->cells);
        DungeonPartEntry *ents = ((DungeonPartEntry *)bgField->map->entries);
        if (cells && ents) {
            float zero = 0.0f;
            float dist = 15.0f;
            int far1 = Field_HasFlag(0x80000);
            DungeonMap *map = bgField->map;
            void *design = map->design;
            if (far1)
                dist = 30.0f;
            FieldModel **models = ((FieldModel **)map->models);
            int partCount = DesignData_GetPartCount((DesignData *)design);
            BgField_ClearParts((BgFieldView *)bgField);
            if (partCount < 11) {
                for (int i = 0; i < partCount; i++)
                    ents[i].alpha = 0.9f;
            } else {
                for (int z = z0; z < z1; z++) {
                    for (int x = x0; x < x1; x++) {
                        int at = z * width + x;
                        BlockCell *cell = cells + at;
                        int num = cell->count;
                        for (int k = 0; k < num; k++) {
                            int id = cell->indices[k];
                            unsigned char one = 1;
                            DungeonPartEntry *entry = &ents[id];
                            entry->on = one;
                            DesignPart *partRef = entry->part;
                            if (partRef) {
                                FieldModel **p = &models[partRef->modelIndex];
                                Sub(t, partRef->pos, *pos);
                                delta = t;
                                delta.y = zero;
                                float len = Vfpu_Fabsf(Length(delta));
                                if (!(len < dist)) {
                                    len -= dist;
                                    if (!ents[k].instant) {
                                        len = 1.0f - (len - 5.0f) / 5.0f;
                                        entry->alpha = len;
                                        if (len < zero)
                                            entry->alpha = zero;
                                        else if (len > 1.0f)
                                            entry->alpha = 1.0f;
                                    } else {
                                        entry->alpha = 1.0f;
                                    }
                                } else {
                                    entry->alpha = 1.0f;
                                }
                                if (*p) {
                                    PartEntryInit part;
                                    if ((*p)->models) {
                                        part.model = *p;
                                        part.index = id;
                                        part.flags = partRef->flags;
                                        part.alpha = entry->alpha;
                                        part.rotationY = partRef->yaw;
                                        part.position = partRef->pos;
                                        if (!((*p)->flags & 1)) {
                                            if (entry->alpha != 0.0f)
                                                BgField_AddPart(bgField, part);
                                        } else {
                                            if (entry->alpha != 0.0f) {
                                                AnimPartEntryInit animPart;
                                                (PartEntryInit &)animPart = part;
                                                BgField_AddAnimPart(bgField, animPart);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
