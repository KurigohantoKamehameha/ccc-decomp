#include "game/vec.h"
#include "game/actor.h"
#include "game/save.h"
#include "game/chara_pack_entry.h"
extern "C" {
struct AVec { float x, y, z; int w; AVec() {} AVec &operator=(const Vec3 &o) { x = o.x; y = o.y; z = o.z; return *this; } AVec(float a, float b, float c) { x = a; y = b; z = c; } } __attribute__((aligned(16)));


struct Pt { float x, y, z; int w; int f10; float yaw; };
void *BgField_GetDesign(void);
Pt *DesignData_FindStartMarker(void *, int);
void Actor_SetPosVec(Actor *, const void *);
void Actor_SetRotY(Actor *, float);
void Actor_SetRotationVec(Actor *, const void *);
void *Chara_GetSlot(int);
void *memcpy(void *, const void *, unsigned int);
Actor *Actor_FindByKind(int);
void Actor_SyncLookAt(Actor *);
void Actor_GetPos(Actor *, AVec *);
void BgField_UpdateCurrentVisibility(AVec *);
void Actor_ResetAi(Actor *);
inline void *Slot(CharaPackInfo *s) { return Chara_GetSlot(s->secondaryId); }
inline void Set(AVec *p, float x, float y, float z) { p->x = x; p->y = y; p->z = z; }
inline void Set2(AVec &p, const float &x, const float &y, const float &z) { p.x = x; p.y = y; p.z = z; }
inline void Copy(AVec *p, const float *f) { p->x = f[0]; p->y = f[1]; p->z = f[2]; }
inline void CopySlot(CharaPackInfo *s, void *d) { void *q = Chara_GetSlot(s->secondaryId); memcpy(d, q, 0x20); }
void CharaPackEntry_SetupMaster(CharaPackInfo *info)
{
    void *m = BgField_GetDesign();
    ((Actor *)info->obj)->flags |= 0x5000;
    if (info->role == 2)
        ((Actor *)info->obj)->flags |= 0x800000;
    if (info->role == 0 && ((*(int *)&g_GameState.flags) & 0x800)) {
        AVec p;
        float x = g_Save.resumeX, y = g_Save.resumeY;
        AVec *pPtr = &p;
        pPtr->x = x;
        float z = g_Save.resumeZ;
        pPtr->y = y;
        p.z = z;
        Actor_SetPosVec(((Actor *)info->obj), pPtr);
        Actor_SetRotY(((Actor *)info->obj), g_Save.resumeYaw);
    } else if (m) {
        int id = g_GameState.entryPoint;
        if (info->spawn != -1)
            id = info->spawn;
        Pt *q = DesignData_FindStartMarker(m, id);
        if (q) {
            Actor_SetPosVec(((Actor *)info->obj), q);
            Actor_SetRotY(((Actor *)info->obj), q->yaw);
        } else {
            AVec z(0, 0, 0);
            Actor_SetPosVec(((Actor *)info->obj), &z);
            Actor_SetRotY(((Actor *)info->obj), 0);
        }
    }
    void *src = Slot(info);
    memcpy(info->name, src, 0x20);
    if (info->positionDirty)
        Actor_SetPosVec(((Actor *)info->obj), ((Vec3W *)&info->position));
    if (info->rotationDirty)
        Actor_SetRotationVec(((Actor *)info->obj), ((Vec3W *)&info->rotation));
    if (info->role == 0) {
        Actor *o = Actor_FindByKind(1);
        if (o) {
            o->leader = ((Actor *)info->obj);
            ((Actor *)info->obj)->partner = o;
            o->flags |= 0x10000;
        }
    } else if (info->role == 2) {
        Actor *o = Actor_FindByKind(3);
        if (o) {
            o->leader = ((Actor *)info->obj);
            ((Actor *)info->obj)->partner = o;
            o->flags |= 0x10000;
        }
    }
    Actor_SyncLookAt(((Actor *)info->obj));
    ((Actor *)info->obj)->footprintDelay = 4;
    if ((*(int *)&g_GameState.flags) & 0x40) {
        AVec p;
        Actor_GetPos(((Actor *)info->obj), &p);
        BgField_UpdateCurrentVisibility(&p);
    }
    Actor_ResetAi(((Actor *)info->obj));
}
}
