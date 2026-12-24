#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/vec.h"

extern "C" {

typedef struct {
    char pad00[0x14];
    void *collision;
} Sub4C;
typedef struct {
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
typedef struct {
    Actor *owner;
    void *data;
    void *collision;
} Slot;
typedef struct {
    char pad00[0x10];
    Slot *partCollisions;
    char pad14[0x6C];
    void *design;
    char pad84[0x11C];
    int modelCount;
} Mgr;

extern const char *D_08A2B584[0x1A];
extern char D_08A1FFC8[1];
extern char D_08A1FFD8[1];
extern void *memcpy(void *, const void *, unsigned int);
extern const char *DesignData_GetModel(void *, int);
extern char *strstr(const char *, const char *);
extern int sprintf(char *, const char *, ...);
extern void *CollisionData_Load(const char *, int);
extern void sceVfpuMatrix4RotY(Mat44A *, Mat44A *, float);
extern void func_08998CAC(Mat44A *, Mat44A *, Vec4A *);
extern void *FieldAsset_AddCollision(void *, int, Mat44A *);
void Field_LoadFld(Mgr *s, Actor *a, int id) {
    const char *tbl[0x1A];
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    Mat44A m;
    Vec4A pos;
    const char *name;
    char *hit;
    int idx;
    if (!a) {
        return;
    }
    memcpy(tbl, D_08A2B584, sizeof(tbl));
    name = DesignData_GetModel(s->design, id);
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
    for (int i = 0; i < s->modelCount; i++) {
        if (!s->partCollisions[i].data) {
            s->partCollisions[i].data = CollisionData_Load(buf0, 0);
            a->collisionData = s->partCollisions[i].data;
            s->partCollisions[i].owner = a;
            idx = i;
            break;
        }
    }
    if (idx < 0 || idx >= s->modelCount) {
        return;
    }
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, a->yaw);
    pos.x = a->x;
    pos.y = a->y;
    pos.z = a->z;
    pos.w = 1.0f;
    func_08998CAC(&m, &m, &pos);
    if (a->collisionData) {
        a->collision = FieldAsset_AddCollision(a->collisionData, 0, &m);
        s->partCollisions[idx].collision = FieldAsset_AddCollision(a->collisionData, 0, &m);
        a->shapeLink->collision = s->partCollisions[idx].collision;
    }
}

}
