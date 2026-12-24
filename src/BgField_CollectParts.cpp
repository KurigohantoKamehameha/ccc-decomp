#include "game/save.h"
#include "game/bg_field.h"
#include "game/vec.h"
#include "game/dungeon_map.h"
#include "game/field_model.h"
#include "game/game_flags.h"

struct Cell {
    int n;
    int idx[6];
};

extern "C" {
extern GameState g_GameState;
}
extern "C" {
void Vfpu_Vec3Sub(Vec3A *, const Vec3WA *, const Vec3WA *);
float Vfpu_Sqrtf(float);
float Vfpu_Fabsf(float);
void *Model_Ctor(void *);
void Model_Unload(void *);
void Model_Dtor(void *, int);
}

inline void Copy(Vec3WA &o, const Vec3A &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline float Len(const Vec3WA &v)
{
    return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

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

inline Ent *Use(Ent *t, int i, char v)
{
    t[i].on = v;
    return &t[i];
}

struct __attribute__((aligned(16))) A {
    int v[140];

    A() { Model_Ctor(this); }

    ~A()
    {
        Model_Unload(this);
        Model_Dtor(this, 2);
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
int Field_HasFlag(int);
int DesignData_GetPartCount(void *);
void BgField_ClearParts(BgField *);
void BgField_AddPart(BgField *, const E1 &);
void BgField_AddAnimPart(BgField *, const E2 &);
}

extern "C" void BgField_CollectParts(BgField *bgField, Vec3WA *pos, float size)
{
    Vec3WA d;
    Vec3WA t;
    Vec3WA *pt = &t;
    if ((((int)g_GameState.flags) & GAME_DUNGEON) && !(((int)bgField->flags) & 2) && ((DungeonMap *)bgField->map)) {
        DungeonMapGrid *g = ((DungeonMapGrid *)((DungeonMap *)bgField->map)->grid);
        if (!g)
            return;
        float ox = g->originX, oz = g->originZ;
        int cx = (int)((pos->x - ox) / size);
        int cz = (int)((pos->z - oz) / size);
        int w = g->width;
        int h = g->height;
        int r = 8;
        int x0, x1, z0, z1;
        int big = Field_HasFlag(0x80000);
        void *res = ((DungeonMap *)bgField->map)->design;
        if (big)
            r = 16;
        if (DesignData_GetPartCount(res) >= 11) {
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
            DungeonMap *m = ((DungeonMap *)bgField->map);
            void *res = m->design;
            if (far1)
                dist = 30.0f;
            FieldModel **objs = ((FieldModel **)m->models);
            int n = DesignData_GetPartCount(res);
            BgField_ClearParts(bgField);
            if (n < 11) {
                for (int i = 0; i < n; i++)
                    ents[i].alpha = 0.9f;
            } else {
                for (int z = z0; z < z1; z++) {
                    for (int x = x0; x < x1; x++) {
                        int at = z * w + x;
                        Cell *c = cells + at;
                        int num = c->n;
                        for (int k = 0; k < num; k++) {
                            int id = c->idx[k];
                            unsigned char one = 1;
                            Ent *e = &ents[id];
                            e->on = one;
                            Ref *f = e->ref;
                            if (f) {
                                FieldModel **p = &objs[f->modelIndex];
                                Sub(t, f->pos, *pos);
                                d = t;
                                d.y = zero;
                                float len = Vfpu_Fabsf(Len(d));
                                if (!(len < dist)) {
                                    len -= dist;
                                    if (!ents[k].instant) {
                                        len = 1.0f - (len - 5.0f) / 5.0f;
                                        e->alpha = len;
                                        if (len < zero)
                                            e->alpha = zero;
                                        else if (len > 1.0f)
                                            e->alpha = 1.0f;
                                    } else {
                                        e->alpha = 1.0f;
                                    }
                                } else {
                                    e->alpha = 1.0f;
                                }
                                if (*p) {
                                    E1 a;
                                    if ((*p)->models) {
                                        a.model = *p;
                                        a.index = id;
                                        a.flags = f->flags;
                                        a.alpha = e->alpha;
                                        a.yaw = f->yaw;
                                        a.pos = f->pos;
                                        if (!((*p)->flags & 1)) {
                                            if (e->alpha != 0.0f)
                                                BgField_AddPart(bgField, a);
                                        } else {
                                            if (e->alpha != 0.0f) {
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
