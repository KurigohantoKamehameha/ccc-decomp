#include "game/save.h"
#include "game/vec.h"
#include "game/bg_field.h"
#include "game/field_model.h"
#include "game/game_flags.h"

typedef struct Prop {
    FieldModel *res;
    int f4;
    int flags;
    int fC;
    Vec3 rot;
    int f1C;
    Vec3 pos;
    int f2C;
} Prop;

typedef struct Door {
    FieldModel *res;
    int f4;
    int flags;
    int fC;
    float angle;
    int f14[3];
    Vec3 pos;
    char p2C[0x234];
} Door;

#ifdef __cplusplus
extern "C" {
#endif
extern GameState g_GameState;
extern char D_08A20174[1], D_08A20180[1];
Prop *BgField_PartsBegin(BgField *);
Prop *BgField_PartsEnd(BgField *);
Door *BgField_AnimPartsBegin(BgField *);
Door *BgField_AnimPartsEnd(BgField *);
char *strstr(const char *, const char *);

int BgField_CheckWalkable(BgField *self, Vec3 *pos, float radius)
{
    float minX, minZ, maxX, maxZ;
    if (!(((int)g_GameState.flags) & GAME_DUNGEON))
        return -1;
    if (!self->map)
        return -1;
    {
        Prop *p = BgField_PartsBegin(self);
        Prop *end = BgField_PartsEnd(self);
        if (p != end) {
            radius *= 0.5f;
            do {
                if (pos->x >= p->pos.x - radius && pos->x < p->pos.x + radius && pos->z >= p->pos.z - radius &&
                    pos->z < p->pos.z + radius) {
                    if (!strstr(p->res->name, D_08A20174)) {
                        int f = p->flags;
                        if ((f & 0x2000) && !(f & 0x10000) && !(f & 0x40000) && !(f & 0x80000) && !(f & 0x100000) &&
                            !(f & 0x200000) && !(f & 0x400000) && !(f & 0x800000))
                            return 0;
                    }
                }
                p++;
            } while (p != end);
        }
    }
    {
        Door *d = BgField_AnimPartsBegin(self);
        Door *end = BgField_AnimPartsEnd(self);
        maxZ = minZ = maxX = minX = 0.0f;
        for (; d != end; d++) {
            FieldModel *res = d->res;
            float a = d->angle * 57.29578f;
            if (a > 0.0f && a < 90.0f)
                a = 0.0f;
            else if (a > 90.0f && a < 180.0f)
                a = 90.0f;
            else if (a < 0.0f && a > -90.0f)
                a = 0.0f;
            else if (a < -90.0f && a > -180.0f)
                a = -90.0f;
            if (strstr(res->name, D_08A20180)) {
                if (a == 0.0f || a == -180.0f || a == 180.0f) {
                    minX = d->pos.x - 2.0f;
                    minZ = d->pos.z - 0.5f;
                    maxX = d->pos.x + 2.0f;
                    maxZ = d->pos.z + 0.5f;
                } else if (a == -90.0f || a == 90.0f) {
                    minX = d->pos.x - 0.5f;
                    minZ = d->pos.z - 2.0f;
                    maxX = d->pos.x + 0.5f;
                    maxZ = d->pos.z + 2.0f;
                }
            } else {
                if (a == 0.0f) {
                    minX = d->pos.x - 2.0f;
                    minZ = d->pos.z - 4.0f;
                    maxX = d->pos.x + 2.0f;
                    maxZ = d->pos.z;
                } else if (a == -180.0f || a == 180.0f) {
                    minX = d->pos.x - 2.0f;
                    minZ = d->pos.z;
                    maxX = d->pos.x + 2.0f;
                    maxZ = d->pos.z + 4.0f;
                } else if (a == 90.0f) {
                    minX = d->pos.x - 4.0f;
                    minZ = d->pos.z - 2.0f;
                    maxX = d->pos.x;
                    maxZ = d->pos.z + 2.0f;
                } else if (a == -90.0f) {
                    minX = d->pos.x;
                    minZ = d->pos.z - 2.0f;
                    maxX = d->pos.x + 4.0f;
                    maxZ = d->pos.z + 2.0f;
                }
            }
            if (pos->x >= minX && pos->x < maxX && pos->z >= minZ && pos->z < maxZ) {
                if (res && res->models && (res->flags & 1))
                    return 0;
                if ((d->flags & 0x2000) && !(d->flags & 0x10000))
                    return 0;
            }
        }
    }
    return 1;
}
#ifdef __cplusplus
}
#endif
