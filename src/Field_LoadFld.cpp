#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/vec.h"
#include "game/bg_field.h"
extern "C" {

typedef struct Sub4C
{
    char pad00[0x14];
    void *collision;
} Sub4C;

typedef struct Actor
{
    char pad00[0x4C];
    Sub4C *shapeLink;
    char pad50[0x120];
    float x;
    float y;
    float z;
    char pad17C[0x18];
    float yaw;
    char pad198[0x44];
    void *collisionData;
    void *collision;
} Actor;

typedef struct Slot
{
    Actor *owner;
    void *data;
    void *collision;
} Slot;

extern const char *D_08A2B584[0x1A];
extern char D_08A1FFC8[1];
extern char D_08A1FFD8[1];
extern void *memcpy(void *, const void *, unsigned int);
extern const char *DesignData_GetModel(void *, int);
extern char *strstr(const char *, const char *);
extern int sprintf(char *, const char *, ...);
extern void *CollisionData_Load(const char *, int);
extern void sceVfpuMatrix4RotY(Mat44A *, Mat44A *, float);
extern void Vfpu_Mat4Translate(Mat44A *, Mat44A *, Vec4A *);
extern void *FieldAsset_AddCollision(void *, int, Mat44A *);

void Field_LoadFld(BgField *bgField, Actor *actor, int id)
{
    const char *tbl[0x1A];
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    Mat44A m;
    Vec4A pos;
    const char *name;
    char *hit;
    int idx;
    if (!actor) {
        return;
    }
    memcpy(tbl, D_08A2B584, sizeof(tbl));
    name = DesignData_GetModel(bgField->design, id);
    for (int i = 0; i < 0x1A; i++) {
        hit = strstr(name, tbl[i]);
        if (hit) {
            goto found;
        }
    }
    return;
found:
    idx = -1;
    sprintf(buf1, D_08A1FFC8, g_GameState.area);
    Path_StripExt(hit, buf2);
    sprintf(buf0, D_08A1FFD8, buf1, buf2);
    for (int i = 0; i < bgField->modelCount; i++) {
        if (!((Slot *)bgField->partCollisions)[i].data) {
            ((Slot *)bgField->partCollisions)[i].data = CollisionData_Load(buf0, 0);
            actor->collisionData = ((Slot *)bgField->partCollisions)[i].data;
            ((Slot *)bgField->partCollisions)[i].owner = actor;
            idx = i;
            break;
        }
    }
    if (idx < 0 || idx >= bgField->modelCount) {
        return;
    }
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, actor->yaw);
    pos.x = actor->x;
    pos.y = actor->y;
    pos.z = actor->z;
    pos.w = 1.0f;
    Vfpu_Mat4Translate(&m, &m, &pos);
    if (actor->collisionData) {
        actor->collision = FieldAsset_AddCollision(actor->collisionData, 0, &m);
        ((Slot *)bgField->partCollisions)[idx].collision = FieldAsset_AddCollision(actor->collisionData, 0, &m);
        actor->shapeLink->collision = ((Slot *)bgField->partCollisions)[idx].collision;
    }
}
}
