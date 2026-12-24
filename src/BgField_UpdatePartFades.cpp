#include "game/dungeon_map.h"
#include "game/save.h"
#include "game/block_cell.h"
#include "game/vec.h"
#include "game/bg_field.h"
#include "game/game_flags.h"
extern "C" {
void Vfpu_Vec3Sub(Vec3A *, const Vec3WA *, const Vec3WA *);
float Vfpu_Sqrtf(float);
float Vfpu_Fabsf(float);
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

struct Ent {
    int f0;
    unsigned char on;
    char p[3];
    float a;
    char q[0xC];
    Vec3WA *pos;
};

extern "C" {
extern GameState g_GameState;
int Field_HasFlag(int);
int DesignData_GetPartCount(void *);
void BgField_ClearPartFades(BgField *);
}

extern "C" void BgField_UpdatePartFades(BgField *bgField, Vec3WA *pos, float size)
{
    Vec3WA d;
    Vec3WA t;
    Vec3WA *pt = &t;
    if ((((int)g_GameState.flags) & GAME_DUNGEON) && pos && ((DungeonMap *)bgField->map) && ((DungeonMap *)bgField->map)->design) {
        DungeonMapGrid *g = ((DungeonMapGrid *)((DungeonMap *)bgField->map)->grid);
        int cx = (int)((pos->x - g->originX) / size);
        float oz = g->originZ;
        int cz = (int)((pos->z - oz) / size);
        int w = g->width;
        int h = g->height;
        int r = 8;
        int x0, x1, z0, z1;
        if (Field_HasFlag(0x80000))
            r = 16;
        int cnt = DesignData_GetPartCount(((DungeonMap *)bgField->map)->design);
        BgField_ClearPartFades(bgField);
        if (cnt >= 11) {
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
        BlockCell *cells = ((BlockCell *)((DungeonMap *)bgField->map)->cells);
        Ent *ents = ((Ent *)((DungeonMap *)bgField->map)->entries);
        if (cells && ents) {
            int n = DesignData_GetPartCount(((DungeonMap *)bgField->map)->design);
            float zero = 0.0f;
            float dist = 15.0f;
            if (Field_HasFlag(0x80000))
                dist = 30.0f;
            if (n < 11) {
                for (int i = 0; i < n; i++)
                    ents[i].a = 1.0f;
            } else {
                for (int z = z0; z < z1; z++) {
                    for (int x = x0; x < x1; x++) {
                        int at = z * w + x;
                        BlockCell *c = cells + at;
                        int num = c->count;
                        for (int k = 0; k < num; k++) {
                            Ent *e = &ents[c->indices[k]];
                            e->on = 1;
                            if (e->pos) {
                                Sub(t, *e->pos, *pos);
                                d = t;
                                d.y = zero;
                                float len = Vfpu_Fabsf(Len(d));
                                if (dist <= len) {
                                    len -= dist;
                                    if (!(len < 5.0f)) {
                                        len = 1.0f - (len - 5.0f) / 5.0f;
                                        e->a = len;
                                        if (len < zero)
                                            e->a = zero;
                                    } else {
                                        e->a = 1.0f;
                                    }
                                } else {
                                    e->a = 1.0f;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
