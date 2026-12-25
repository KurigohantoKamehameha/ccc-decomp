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

struct Cell {
    int n;
    int idx[6];
};

struct Ref {
    Vec3WA pos;
    int f10;
    float yaw;
    int f18, f1C, modelIndex, flags;
};

struct Ent {
    int state;
    char on, instant;
    char p[2];
    float alpha;
    char q[0xC];
    Ref *ref;

    void Set(char v) { on = v; }
};

struct __attribute__((aligned(16))) A {
    int v[140];

    A() { Model_Ctor(this); }

    ~A()
    {
        Model_Unload((Model *)this);
        Model_Dtor((Model *)this, 2);
    }
};

struct E1 {
    FieldModel *model;
    int index, flags;
    float alpha, yaw;
    int p14[3];
    Vec3WA pos;

    E1()
    {
        model = 0;
        index = -1;
        flags = 0;
        alpha = 0.0f;
        yaw = 0.0f;
        Vec3WA z;
        z.z = z.y = z.x = 0.0f;
        pos.x = z.x;
        pos.y = z.y;
        pos.z = z.z;
    }
};

struct E2 : E1 {
    A q;
};

extern "C" {
void BgField_AddPart(BgField *, const E1 &);
void BgField_AddAnimPart(BgField *, const E2 &);
}

void BgField_CollectParts(BgField *bgField, Vec3WA *pos, float cellSize)
{
    Vec3WA delta;
    Vec3WA t;
    Vec3WA *pt = &t;
    if ((((int)g_GameState.flags) & GAME_DUNGEON) && !(((int)bgField->flags) & 2) && ((DungeonMap *)bgField->map)) {
        DungeonMapGrid *grid = ((DungeonMapGrid *)((DungeonMap *)bgField->map)->grid);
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
        void *design = ((DungeonMap *)bgField->map)->design;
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
        Cell *cells = ((Cell *)((DungeonMap *)bgField->map)->cells);
        Ent *ents = ((Ent *)((DungeonMap *)bgField->map)->entries);
        if (cells && ents) {
            float zero = 0.0f;
            float dist = 15.0f;
            int far1 = Field_HasFlag(0x80000);
            DungeonMap *map = ((DungeonMap *)bgField->map);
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
                        Cell *cell = cells + at;
                        int num = cell->n;
                        for (int k = 0; k < num; k++) {
                            int id = cell->idx[k];
                            unsigned char one = 1;
                            Ent *entry = &ents[id];
                            entry->on = one;
                            Ref *ref = entry->ref;
                            if (ref) {
                                FieldModel **p = &models[ref->modelIndex];
                                Sub(t, ref->pos, *pos);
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
                                    E1 part;
                                    if ((*p)->models) {
                                        part.model = *p;
                                        part.index = id;
                                        part.flags = ref->flags;
                                        part.alpha = entry->alpha;
                                        part.yaw = ref->yaw;
                                        part.pos = ref->pos;
                                        if (!((*p)->flags & 1)) {
                                            if (entry->alpha != 0.0f)
                                                BgField_AddPart(bgField, part);
                                        } else {
                                            if (entry->alpha != 0.0f) {
                                                E2 animPart;
                                                (E1 &)animPart = part;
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
