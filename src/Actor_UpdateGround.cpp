#include "game/vec.h"
#include "game/actor.h"
#include "game/save.h"
#include "game/vec_copy.h"
extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
}
inline void Copy(Pos3W &o, const Pos3W &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(Pos3W &o, const Pos3W &a, const Pos3W &b) { Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline Pos3W operator-(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator+(const Pos3W &a, const Pos3W &b) { Pos3W o; Pos3W r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline Pos3W operator*(const Pos3W &a, float k) { Pos3W o; Pos3W r; const Pos3W *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void operator+=(Pos3W &a, const Pos3W &b) { Pos3W n; Pos3W *p = &n; Add(n, a, b); a = n; }
struct Mat { Vec4A r[4]; };
extern "C" { void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, Vec4A *); void func_08998BD4(Vec4A *, Mat *, Vec4A *); void *memcpy(void *, const void *, unsigned); double fabs(double); float sceVfpuScalarAtan2(float, float); }

extern "C" {
void *BgField_GetCollision(void); void *BgField_GetCollisionList(void); int Field_HasFlag(int); int Event_Get(void);
int CollisionData_RayCast(void *, Pos3W *, Pos3W *, int, int, Vec4A *, Pos3W *, int *, int);
int CollisionGroup_RayCast(void *, Pos3W *, Pos3W *, int, Vec4A *, Pos3W *, int);
int CollisionGroup_SphereCast(void *, Pos3W *, int, int, Vec4A *, Pos3W *, int *, float);
}
inline void Set(Pos3W &v, float x, float y, float z) { v.x = x; v.y = y; v.z = z; }
inline void operator*=(Pos3W &a, float k) { Pos3W n; Pos3W *p = &n; Pos3W r; Vfpu_Vec3Scale(&r, &a, k); Copy(n, r); a = n; }
extern "C" void Actor_UpdateGround(Actor *actor)
{
    void *map = BgField_GetCollision();
    void *grid = BgField_GetCollisionList();
    if (Field_HasFlag(0x10000000))
        return;
    if (actor->flags & 0x100)
        return;
    if (!map)
        return;
    if (!grid)
        return;
    Pos3W from, to, n;
    Vec4A hit;
    int count;
    float yaw = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    from.x = actor->pos.x;
    from.y = actor->pos.y + 100.0f;
    from.z = actor->pos.z;
    Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
    actor->onGround = CollisionData_RayCast(map, &from, &to, 1, 1, &hit, (Pos3W *)((Vec3WA *)&actor->groundNormal), &actor->groundAttr, 0);
    if (actor->onGround) {
        if (!Event_Get() && (g_GameState.area != 0x20 || g_GameState.area != 0x21))
            actor->pos.y = hit.y;
    }
    actor->stateFlags &= ~0x100;
    int moved = 0;
    if ((actor->options & 0x40) || (actor->stateFlags & 0x1000000)) {
        from.x = actor->pos.x;
        from.y = actor->prevPosition.y;
        from.z = actor->pos.z;
        to = *(Pos3W *)&actor->prevPosition;
        from.y += 0.5f;
        to.y += 0.5f;
        if (CollisionGroup_RayCast(grid, &from, &to, 2, &hit, &n, 0)) {
            actor->pos.x = hit.x + n.x * actor->settings->width;
            actor->pos.z = hit.z + n.z * actor->settings->width;
            from.x = actor->pos.x;
            from.y = actor->pos.y + 100.0f;
            from.z = actor->pos.z;
            Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
            actor->onGround = CollisionData_RayCast(map, &from, &to, 1, 1, &hit, (Pos3W *)((Vec3WA *)&actor->groundNormal), &actor->groundAttr, 0);
            if (actor->onGround)
                actor->pos.y = hit.y;
        }
    }
    from.x = actor->pos.x;
    from.y = actor->pos.y + 0.6f;
    from.z = actor->pos.z;
    for (int i = 0; i < 2; i++) {
        count = 0;
        hit.w = -99999.9f;
        if (CollisionGroup_SphereCast(grid, &from, 2, 1, &hit, &n, &count, actor->settings->width)) {
            n *= hit.w;
            from.x += n.x;
            from.z += n.z;
            moved = 1;
            actor->stateFlags |= 0x100;
        }
        if (count < 2)
            break;
    }
    if (moved) {
        Vec4A q;
        q.x = from.x;
        q.y = actor->pos.y;
        q.z = from.z;
        q.w = 1.0f;
        Mat m;
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotY(&m, &m, yaw);
        func_08998CAC(&m, &m, &q);
        memcpy(((Mat *)&actor->right), &m, 0x40);
        actor->position.x = actor->pos.x;
        actor->position.y = actor->pos.y;
        actor->position.z = actor->pos.z;
    }
}
