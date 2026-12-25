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

inline Ent *Use(Ent *entry, int i, char v)
{
    entry[i].on = v;
    return &entry[i];
}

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

void BgField_CollectParts(BgField *bgField, Vec3WA *pos, float size)
{
    Vec3WA d;
    Vec3WA t;
    Vec3WA *pt = &t;
    if ((((int)g_GameState.flags) & GAME_DUNGEON) && !(((int)bgField->flags) & 2) && ((DungeonMap *)bgField->map)) {
        DungeonMapGrid *grid = ((DungeonMapGrid *)((DungeonMap *)bgField->map)->grid);
        if (!grid)
            return;
        float ox = grid->originX, oz = grid->originZ;
        int cx = (int)((pos->x - ox) / size);
        int cz = (int)((pos->z - oz) / size);
        int w = grid->width;
        int h = grid->height;
        int r = 8;
        int x0, x1, z0, z1;
        int big = Field_HasFlag(0x80000);
        void *res = ((DungeonMap *)bgField->map)->design;
        if (big)
            r = 16;
        if (DesignData_GetPartCount((DesignData *)res) >= 11) {
            x0 = cx - r;
            if (x0 < 0)
                x0 = 0;
            x1 = cx + r;
            if (x1 >= w)
                x1 = w;
            z0 = cz - r;
            if (z0 < 0)
                z0 = 0;
            z1 = cz + r;
            if (z1 >= h)
                z1 = h;
        } else {
            x0 = 0;
            w = 1;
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
            void *res = map->design;
            if (far1)
                dist = 30.0f;
            FieldModel **objs = ((FieldModel **)map->models);
            int n = DesignData_GetPartCount((DesignData *)res);
            BgField_ClearParts((BgFieldView *)bgField);
            if (n < 11) {
                for (int i = 0; i < n; i++)
                    ents[i].alpha = 0.9f;
            } else {
                for (int z = z0; z < z1; z++) {
                    for (int x = x0; x < x1; x++) {
                        int at = z * w + x;
                        Cell *cell = cells + at;
                        int num = cell->n;
                        for (int k = 0; k < num; k++) {
                            int id = cell->idx[k];
                            unsigned char one = 1;
                            Ent *entry = &ents[id];
                            entry->on = one;
                            Ref *ref = entry->ref;
                            if (ref) {
                                FieldModel **p = &objs[ref->modelIndex];
                                Sub(t, ref->pos, *pos);
                                d = t;
                                d.y = zero;
                                float len = Vfpu_Fabsf(Length(d));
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
                                    E1 a;
                                    if ((*p)->models) {
                                        a.model = *p;
                                        a.index = id;
                                        a.flags = ref->flags;
                                        a.alpha = entry->alpha;
                                        a.yaw = ref->yaw;
                                        a.pos = ref->pos;
                                        if (!((*p)->flags & 1)) {
                                            if (entry->alpha != 0.0f)
                                                BgField_AddPart(bgField, a);
                                        } else {
                                            if (entry->alpha != 0.0f) {
                                                E2 b;
                                                (E1 &)b = a;
                                                BgField_AddAnimPart(bgField, b);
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
