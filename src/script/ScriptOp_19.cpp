#include "game/dlist.h"
#include "game/actor.h"
#include "game/script_context.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/collision_data_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/design_data_funcs.h"
#include "game/actor_funcs.h"
#include "game/libc_funcs.h"
#include "game/camera_globals.h"
#include "game/script_context_globals.h"
#include "game/actor_flag_groups.h"

struct AI {
    float facingArc, pathRange, facingArc2, pathRange2;
    int pad10;
    int alertTime;
    float pathRange3;
    char p1C[0xC];
    int pauseRate;
    int pauseMin;
    int pauseMax;
    char p34[0x8];
    float pathRange4;
};

struct Act {
    char p0[0x18];
    int side;
    unsigned int flags;
    char p20[0x30];
    float speed;
    char p54[0x84];
    int firstLock;
    int secondLock;
    char pE0[0x174];
    float stickX;
    float stickY;
    char p25C[0xE8];
    unsigned int aiFlags;
    char p348[0x8];
    Vec3WA home;
    float range;
    char p364[0xC];
    Vec3WA mv;
    Vec3WA tgt;
    Vec3WA save;
    char p3A0[0xC];
    int patrolPoint;
    float arriveDistance;
    char p3B4[0x8];
    int pauseTime;
    char p3C0[4];
    int aiCycleActive;
    char p3C8[0x564];
    Act *nearestTarget;
    Act *leader;
    Act *partner;
    char p938[0x10];
    ActorSettings *settings;
    AI *ai;
    char p950[0x40];
    char name[0x90];
    Vec3WA pos;
};

struct Obj {
    char p[0x170];
    Vec3WA pos;
};

struct AMgr {
    char pad[0x2520];
    DListNode list;
};

extern "C" float Camera_GetYaw(void *);
extern "C" void *BgField_GetCollisionList(void);
extern "C" int CollisionGroup_SphereCast(void *, Vec3WA *, float, int, int, Vec3WA *, Vec3WA *, int);
extern "C" int CollisionGroup_RayCast(void *, Vec3WA *, Vec3WA *, int, Vec3WA *, Vec3WA *, int);
extern "C" void *BgField_GetCollision(void);
extern "C" void *BgField_GetDesign(void);
extern "C" void *BgField_GetNavigation(void);
extern "C" int NavGrid_GetDistance(void *, Vec3WA *, Vec3WA *);
extern "C" int NavGrid_GetDirection(void *, Vec3WA *, Vec3WA *);
extern "C" void NavGrid_GetCellCenter(void *, Vec3WA *, Vec3WA *);
extern "C" void NavGrid_DirToVec(Vec3WA *, unsigned char);

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void NormTo(Vec3WA &o, const Vec3WA &v)
{
    Vec3A r;
    Vfpu_Vec3Normalize(&r, &v);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void ScaleTo(Vec3WA &o, const Vec3WA &v, float f)
{
    const Vec3WA *pv = &v;
    Vec3A r;
    Vfpu_Vec3Scale(&r, pv, f);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Add(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    const Vec3WA *pb = &b;
    Vec3A r;
    Vfpu_Vec3Add(&r, &a, pb);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline Vec4A Transform(Mat4A &m, const Vec3WA &v)
{
    Vec4A o;
    Vec4A q;
    q.x = v.x;
    q.y = v.y;
    q.z = v.z;
    q.w = 1.0f;
    Vfpu_Mat4TransformVec4(&o, &m, &q);
    return o;
}

inline void Proj2(Mat4A &m, const Vec3WA &v, float &x, float &z)
{
    Vec4A o;
    Vec4A q;
    q.x = v.x;
    q.y = v.y;
    q.z = v.z;
    q.w = 1.0f;
    Vfpu_Mat4TransformVec4(&o, &m, &q);
    if (o.w == 0.0f) {
        x = o.x;
        z = o.z;
    } else {
        x = o.x / o.w;
        z = o.z / o.w;
    }
}

inline void Proj3(Mat4A &m, const Vec3WA &v, float &x, float &y, float &z)
{
    Vec4A o;
    Vec4A q;
    q.x = v.x;
    q.y = v.y;
    q.z = v.z;
    q.w = 1.0f;
    Vfpu_Mat4TransformVec4(&o, &m, &q);
    if (o.w == 0.0f) {
        x = o.x;
        y = o.y;
        z = o.z;
    } else {
        y = o.y / o.w;
        x = o.x / o.w;
        z = o.z / o.w;
    }
}

inline void ProjP(Mat4A &m, const Vec3WA &v, Vec3WA &r)
{
    Vec4A o;
    Vec4A q;
    q.x = v.x;
    q.y = v.y;
    q.z = v.z;
    q.w = 1.0f;
    Vfpu_Mat4TransformVec4(&o, &m, &q);
    if (o.w != 0.0f) {
        r.x = o.x / o.w;
        r.y = o.y / o.w;
        r.z = o.z / o.w;
    } else {
        r.x = o.x;
        r.y = o.y;
        r.z = o.z;
    }
}

inline void ScaleP(Vec3WA &out, const Vec3WA &v, float f)
{
    Vec3WA o;
    Vec3A r;
    Vfpu_Vec3Scale(&r, &v, f);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
    out = o;
}

inline bool Eq(const Vec3WA &a, const Vec3WA &b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

inline float MaxF(float a, float b)
{
    float r = b;
    if (!(a < b))
        r = a;
    return r;
}

inline float MinF(float a, float b)
{
    float r = b;
    if (a <= b)
        r = a;
    return r;
}

inline float ClampR(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v <= hi ? v : hi);
}

inline float Clamp3(const float &v)
{
    return ClampR(v, 0.0f, 3.0f);
}

inline float Length(const Vec3WA &v)
{
    return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

#define A ((Act *)g_ScriptContext.actor)
#define FAR 99999.0f
#define SETFAR(dst)                                                                                                    \
    do {                                                                                                               \
        Vec3WA f_;                                                                                                     \
        Vec3WA *pf_ = &f_;                                                                                             \
        f_.x = FAR;                                                                                                    \
        f_.y = FAR;                                                                                                    \
        f_.z = FAR;                                                                                                    \
        dst = f_;                                                                                                      \
    } while (0)
#define SKIPSTR()                                                                                                      \
    do {                                                                                                               \
        int *q_ = s->pc;                                                                                               \
        int n_ = strlen((const char *)q_) + 1;                                                                         \
        s->pc = q_ + ((n_ + 3) & ~3) / 4;                                                                              \
    } while (0)

inline void ScaleE(Vec3WA &o, const Vec3WA &v, float *&f)
{
    const Vec3WA *pv = &v;
    Vec3A r;
    Vfpu_Vec3Scale(&r, pv, *f);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline DListNode *First(AMgr *m)
{
    return m->list.next;
}

inline DListNode *End(AMgr *m)
{
    return &m->list;
}

inline void Fin(Script *s, void *best, Vec3WA *dst)
{
    if (best) {
        Actor_GetPos((Actor *)best, dst);
        s->res2 = s->res = 1;
    } else {
        SETFAR(*dst);
    }
}

inline void FinR(Script *s, void *best, Vec3WA &dst)
{
    if (best) {
        Actor_GetPos((Actor *)best, &dst);
        s->res2 = s->res = 1;
    } else {
        SETFAR(dst);
    }
}

inline DListNode *Head(AMgr *m)
{
    return &m->list;
}

int *ScriptOp_19(Script *s)
{
    int zr;
    int *a;
    float *fa;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        float *distance;
        float zr;
        s->pc = Script_ReadOpOperand(s, s->pc, (int **)&distance);
        zr = Actor_GetPathDistance((Actor *)A, *distance);
        s->res2 = s->res = (int)(100.0f * zr);
        break;
    }
    case 1:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res2 = s->res = 0;
        if (A->leader != 0) {
            unsigned int v = A->leader->aiFlags & *a;
            s->res = v;
            s->res2 = v;
        }
        break;
    case 2:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (A->partner != 0) {
            unsigned int v = A->partner->aiFlags & *a;
            s->res = v;
            s->res2 = v;
        }
        break;
    case 3: {
        Act *o;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = (Act *)Actor_FindByKind((A->side ^ 1) * 2);
        s->res = 0;
        s->res2 = 0;
        if (0 != o) {
            unsigned int v;
            v = o->flags & *a;
            s->res = v;
            s->res2 = v;
        }
        break;
    }
    case 4: {
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Act *o;
        o = (Act *)Actor_FindByKind((A->side ^ 1) * 2);
        s->res = 0;
        s->res2 = 0;
        if (o && o->partner) {
            unsigned int v = o->partner->flags & *a;
            s->res = v;
            s->res2 = v;
        }
        break;
    }
    case 5:
        Actor_GetPos((Actor *)A, &A->home);
        s->pc += 1;
        break;
    case 6:
        s->pc = Script_ReadOpOperand(s, s->pc, (int **)&fa);
        A->arriveDistance = *fa;
        break;
    case 7:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Actor_SetAiState((Actor *)A, *a);
        break;
    case 8:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Actor_SetAiSubState((Actor *)A, *a);
        break;
    case 9: {
        Act *o = (Act *)Actor_FindByKind((A->side ^ 1) * 2);
        float zr;
        float *distance;
        s->pc = Script_ReadOpOperand(s, s->pc, (int **)&distance);
        zr = Actor_GetPathDistance((Actor *)o, *distance);
        s->res = (int)(zr * 100.0f);
        s->res2 = (int)(zr * 100.0f);
        break;
    }
    case 10: {
        Vec3WA ad;
        Vec3WA n;
        Vec3WA e;
        Vec3WA p;
        Vec3WA t;
        Mat4A m;
        Vec3WA *pk_ad = &ad;
        void *cv = ((char *)g_Camera) + 0x50;
        float *f;
        s->pc = Script_ReadOpOperand(s, s->pc, (int **)&f);
        Actor_GetPos((Actor *)A, &p);
        t = A->mv;
        Sub(ad, t, p);
        e = ad;
        e.y = 0.0f;
        NormTo(n, e);
        ScaleE(ad, n, f);
        e = ad;
        float ang = Camera_GetYaw(cv);
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotY(&m, &m, ang);
        ProjP(m, e, e);
        A->stickX = e.x;
        A->stickY = -e.z;
        break;
    }
    case 11: {
        float nearest;
        float reach;
        Act *pl;
        pl = A;
        Vec3WA p;
        s->res2 = s->res = 0;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        switch (*a) {
        case 0:
            if (pl->leader != 0) {
                Actor_GetPos((Actor *)pl->leader, &p);
                pl->tgt = p;
                s->res2 = s->res = 1;
            }
            break;
        case 1:
            if (pl->partner != 0) {
                Actor_GetPos((Actor *)pl->partner, &p);
                pl->tgt = p;
                s->res2 = s->res = 1;
            }
            break;
        case 2: {
            void *o;
            o = Actor_FindByKind((pl->side ^ 1) * 2);
            if (o) {
                Actor_GetPos((Actor *)o, &p);
                pl->tgt = p;
                s->res2 = s->res = 1;
            } else {
                SETFAR(pl->tgt);
            }
            break;
        }
        case 3: {
            Act *o;
            o = (Act *)Actor_FindByKind((pl->side ^ 1) * 2);
            if (o && o->partner) {
                Actor_GetPos((Actor *)o->partner, &p);
                pl->tgt = p;
                s->res2 = s->res = 1;
            }
            break;
        }
        case 4: {
            float aang;
            Actor_GetPos((Actor *)pl, &p);
            aang = (float)(rand() % 360) * 0.017453292f;
            pl->tgt.x = p.x + sinf(aang) * pl->range;
            pl->tgt.z = p.z + cosf(aang) * pl->range;
            break;
        }
        case 5: {
            Vec3WA z;
            float aang;
            Mat4A m;
            Vec3WA ad;
            Vec3WA hit;
            Vec3WA *pk_t3;
            Vec3WA t1;
            Vec3WA *pk_t1;
            pk_t1 = &t1;
            Vec3WA t2;
            Vec3WA *pk_t2;
            pk_t2 = &t2;
            Vec3WA t3;
            Vec3WA v;
            pk_t3 = &t3;
            void *w;
            Vec3WA u;
            float reach;
            Vec3WA nrm;
            Vec3WA *pt2;
            bool same;
            pt2 = &t2;
            Actor_GetPos((Actor *)pl, &p);
            Vec3WA *pt3;
            pt3 = &t3;
            same = Eq(pl->home, p);
            if (same) {
                t1.x = 1.0f;
                t1.y = 0.0f;
                t1.z = 0.0f;
                ad = t1;
            } else {
                Sub(t2, pl->home, p);
                ad = t2;
                NormTo(t2, ad);
                ad = t2;
            }
            {
                aang = (float)(rand() % 360) * 0.017453292f;
                Vfpu_Mat4Identity(&m);
                sceVfpuMatrix4RotY(&m, &m, aang);
            }
            ProjP(m, ad, ad);
            ad.x = ad.x * Clamp3(pl->range);
            ad.z = ad.z * Clamp3(pl->range);
            pl->tgt.x = pl->home.x + ad.x;
            pl->tgt.y = pl->pos.y;
            pl->tgt.z = pl->home.z + ad.z;
            w = BgField_GetCollisionList();
            p.x = pl->tgt.x;
            p.y = pl->tgt.y + 2.0f;
            p.z = pl->tgt.z;
            ad.x = pl->pos.x;
            ad.y = pl->pos.y + 2.0f;
            ad.z = pl->pos.z;
            Sub(t3, p, ad);
            p = t3;
            NormTo(u, p);
            ScaleTo(v, u, 3.0f);
            Add(t3, ad, v);
            p = t3;
            pl->tgt = p;
            reach = 0.1f + pl->settings->width;
            if (CollisionGroup_SphereCast(w, &ad, reach, 2, 1, &hit, &nrm, 0)) {
                pl->tgt.x = hit.x + nrm.x * reach;
                pl->tgt.z = hit.z + nrm.z * reach;
            } else if (CollisionGroup_RayCast(w, &ad, &p, 2, &hit, &nrm, 0)) {
                pl->tgt.x = ad.x = hit.x + nrm.x * reach;
                ad.z = pl->tgt.z = hit.z + nrm.z * reach;
            } else if (CollisionGroup_SphereCast(w, &p, reach, 2, 1, &hit, &nrm, 0)) {
                pl->tgt.x = hit.x + nrm.x * reach;
                pl->tgt.z = hit.z + nrm.z * reach;
            }
            pl->save = pl->tgt;
            p.x = pl->tgt.x;
            p.y = pl->tgt.y + 100.0f;
            p.z = pl->tgt.z;
            ad.x = pl->tgt.x;
            ad.y = pl->tgt.y - 100.0f;
            ad.z = pl->tgt.z;
            if (CollisionData_RayCast((CollisionMesh *)BgField_GetCollision(), &p, &ad, 1, 1, (Vec4A *)&hit, 0, 0, 0)) {
                pl->save.y = hit.y;
                pl->tgt.y = hit.y;
            }
            break;
        }
        case 6:
            if (pl->nearestTarget) {
                Actor_GetPos((Actor *)pl->nearestTarget, &p);
                pl->tgt = p;
                s->res2 = s->res = 1;
            } else {
                SETFAR(pl->tgt);
            }
            break;
        case 7:
            pl->tgt = pl->home;
            break;
        case 8:
            pl->tgt = pl->save;
            break;
        case 9: {
            Vec3WA q;
            Vec3WA t;
            void *best;
            DListNode *n;
            float bd;
            Vec3WA *dst;
            bd = 99999.9f;
            best = 0;
            Actor_GetPos((Actor *)pl, &p);
            DListNode *l = &((AMgr *)g_ActorMgr)->list;
            Act *self = pl;
            n = ((AMgr *)g_ActorMgr)->list.next;
            dst = &self->tgt;
            for (; n != l; n = n->next) {
                void *o = n->data;
                float d;
                if (*(int *)((char *)o + 0xC) == 2)
                    continue;
                if (*(int *)((char *)o + 0xC) == 3 || !Actor_IsTargetable((Actor *)o, 0))
                    continue;
                Actor_GetPos((Actor *)o, &q);
                int k = NavGrid_GetDistance(BgField_GetNavigation(), &p, &q);
                if (-1 == k || k < 4) {
                    Vec3WA u;
                    Vec3WA *pu = &u;
                    Sub(u, p, q);
                    t = u;
                    d = Length(t);
                } else
                    d = (float)(k << 2);
                if (d > bd)
                    continue;
                bd = d;
                best = o;
            }
            if (best) {
                Actor_GetPos((Actor *)best, dst);
                s->res2 = s->res = 1;
            } else {
                SETFAR(*dst);
            }
            break;
        }
        case 10: {
            Obj *o;
            o = (Obj *)FieldObj_FindNearest(&A->pos, 0x1000, 0x10020, 0);
            if (0 != o) {
                pl->tgt = o->pos;
                s->res2 = s->res = 1;
            } else {
                SETFAR(pl->tgt);
            }
            break;
        }
        case 11: {
            Obj *o;
            o = (Obj *)FieldObj_FindNearest(&A->pos, 0x8000000, 0, 0);
            if (o != 0) {
                pl->tgt = o->pos;
                s->res2 = s->res = 1;
            } else {
                SETFAR(pl->tgt);
            }
            break;
        }
        case 12: {
            Vec3WA *q;
            q = (Vec3WA *)DesignData_FindStartMarker((DesignData *)BgField_GetDesign(), A->patrolPoint);
            if (q != 0) {
                A->tgt = *q;
                s->res2 = s->res = 1;
            } else {
                SETFAR(A->tgt);
            }
            break;
        }
        case 13: {
            void *w;
            w = 0;
            w = BgField_GetDesign();
            float nearest;
            nearest = 99999.9f;
            Vec3WA *op;
            op = 0;
            int idx;
            Act *o;
            o = 0;
            o = (Act *)Actor_FindByKind((pl->side ^ 1) * 2);
            idx = 0;
            Vec3WA f;
            Vec3WA *pk_f;
            f.x = FAR;
            Vec3WA t;
            f.y = FAR;
            f.z = FAR;
            op = &o->pos;
            A->tgt = f;
            for (idx = 0; idx < 30; idx++) {
                Vec3WA *q;
                q = (Vec3WA *)DesignData_FindStartMarker((DesignData *)w, idx + 100);
                if (q) {
                    int cells;
                    cells = NavGrid_GetDistance(BgField_GetNavigation(), q, op);
                    float dist;
                    if (cells == -1 || cells < 4) {
                        Vec3WA u;
                        Vec3WA *pu;
                        pu = &u;
                        Sub(u, *q, *op);
                        t = u;
                        dist = Length(t);
                    } else {
                        dist = (float)(cells << 2);
                    }
                    if (dist < nearest) {
                        A->tgt = *q;
                        s->res2 = s->res = 1;
                        nearest = dist;
                    }
                }
            }
            break;
        }
        case 14: {
            void *w;
            w = BgField_GetDesign();
            nearest = -99999.9f;
            Act *o;
            o = (Act *)Actor_FindByKind((pl->side ^ 1) * 2);
            int idx;
            idx = 0;
            Vec3WA *op;
            Vec3WA f;
            f.x = FAR;
            Vec3WA t;
            f.y = FAR;
            f.z = FAR;
            A->tgt = f;
            op = &o->pos;
            for (idx = 0; idx < 30; idx++) {
                float dist;
                Vec3WA *q;
                q = (Vec3WA *)DesignData_FindStartMarker((DesignData *)w, idx + 100);
                if (q != 0) {
                    int cells;
                    Vec3WA u;
                    cells = NavGrid_GetDistance(BgField_GetNavigation(), q, op);
                    if (-1 == cells || cells < 4) {
                        Vec3WA *pk_u;
                        Vec3WA *pu;
                        pu = &u;
                        Sub(u, *q, *op);
                        t = u;
                        dist = Length(t);
                    } else {
                        dist = (float)(cells << 2);
                    }
                    if (nearest < dist) {
                        A->tgt = *q;
                        s->res2 = s->res = 1;
                        nearest = dist;
                    }
                }
            }
            break;
        }
        case 15: {
            Obj *o;
            o = 0;
            o = (Obj *)FieldObj_FindNearest(&A->pos, 0x10000000, 0, 0);
            if (o != 0) {
                pl->tgt = o->pos;
                s->res2 = s->res = 1;
            } else {
                SETFAR(pl->tgt);
            }
            break;
        }
        case 16: {
            Vec3WA *pk_t;
            Vec3WA t;
            pk_t = &t;
            Vec3WA b;
            Vec3WA t3;
            Vec3WA *pk_t3;
            pk_t3 = &t3;
            Vec3WA v;
            Vec3WA u;
            Vec3WA hit;
            Vec3WA nrm;
            void *w;
            w = 0;
            Act *o;
            o = (Act *)Actor_FindByKind(0);
            Sub(t, pl->pos, o->pos);
            p = t;
            NormTo(t, p);
            p = t;
            p.x = p.x * 3.0f;
            p.z = 3.0f * p.z;
            pl->tgt.x = pl->pos.x + p.x;
            pl->tgt.y = pl->pos.y;
            pl->tgt.z = pl->pos.z + p.z;
            w = BgField_GetCollisionList();
            p.x = pl->tgt.x;
            p.y = pl->tgt.y + 2.0f;
            p.z = pl->tgt.z;
            b.x = pl->pos.x;
            b.y = 2.0f + pl->pos.y;
            b.z = pl->pos.z;
            Sub(t3, p, b);
            p = t3;
            NormTo(u, p);
            ScaleTo(v, u, 3.0f);
            Add(t3, b, v);
            p = t3;
            pl->tgt = p;
            reach = 0.1f + pl->settings->width;
            if (CollisionGroup_SphereCast(w, &b, reach, 2, 1, &hit, &nrm, 0)) {
                pl->tgt.x = hit.x + nrm.x * reach;
                pl->tgt.z = hit.z + nrm.z * reach;
            } else if (CollisionGroup_RayCast(w, &b, &p, 2, &hit, &nrm, 0)) {
                b.x = pl->tgt.x = hit.x + nrm.x * reach;
                b.z = pl->tgt.z = hit.z + nrm.z * reach;
            } else if (CollisionGroup_SphereCast(w, &p, reach, 2, 1, &hit, &nrm, 0)) {
                pl->tgt.x = hit.x + nrm.x * reach;
                pl->tgt.z = hit.z + nrm.z * reach;
            }
            p.x = pl->tgt.x;
            p.y = 100.0f + pl->tgt.y;
            p.z = pl->tgt.z;
            b.x = pl->tgt.x;
            b.y = pl->tgt.y - 100.0f;
            b.z = pl->tgt.z;
            if (CollisionData_RayCast((CollisionMesh *)BgField_GetCollision(), &p, &b, 1, 1, (Vec4A *)&hit, 0, 0, 0)) {
                pl->tgt.y = hit.y;
            }
            break;
        }
        }
        break;
    }
    case 12: {
        unsigned char aak;
        Vec3WA p;
        Vec3WA t;
        Actor_GetPos((Actor *)A, &p);
        t = A->tgt;
        aak = NavGrid_GetDirection(BgField_GetNavigation(), &p, &t);
        if (0 != aak) {
            Vec3WA c;
            int zar;
            zar = 0;
            zar = 0;
            zar = 0;
            int okFlag;
            okFlag = 0;
            zar = 0;
            zar = 0;
            okFlag = 0;
            zar = 0;
            zar = NavGrid_GetDistance(BgField_GetNavigation(), &p, &t);
            if (zar < 2) {
                okFlag = 1;
            } else if (zar < 4) {
                void *w;
                w = BgField_GetCollisionList();
                Vec3WA a0;
                Vec3WA b0;
                a0 = p;
                b0 = t;
                a0.y = 0.6f + a0.y;
                b0.y += 0.6f;
                if (!CollisionGroup_RayCast(w, &a0, &b0, 2, 0, 0, 0)) {
                    okFlag = 1;
                }
            }
            if (okFlag != 0) {
                A->mv = t;
            } else {
                Vec3WA dir;
                NavGrid_GetCellCenter(BgField_GetNavigation(), &p, &c);
                NavGrid_DirToVec(&dir, aak);
                t = dir;
                ScaleP(t, t, 4.0f);
                Add(dir, t, c);
                A->mv = dir;
            }
        } else {
            A->mv = A->tgt;
        }
        s->pc += 1;
        break;
    }
    case 13: {
        int zr;
        s->pc = Script_ReadOpOperand(s, s->pc, (int **)&fa);
        zr = Actor_IsWithinFacingArc((Actor *)A, *fa);
        s->res = zr;
        s->res2 = zr;
        break;
    }
    case 14: {
        int zr;
        s->pc = Script_ReadOpOperand(s, s->pc, (int **)&fa);
        zr = Actor_IsTargetInView((Actor *)A, *fa);
        s->res2 = s->res = zr;
        break;
    }
    case 15: {
        Vec3WA t;
        Vec3WA p;
        Vec3WA ad;
        Actor_GetPos((Actor *)A, &p);
        Sub(t, A->home, p);
        ad = t;
        s->res2 = (Length(ad) > A->range) ? (s->res = 0) : (s->res = 1);
        s->pc += 1;
        break;
    }
    case 16:
        Actor_SetPath((Actor *)A, (const char *)(1 + s->pc));
        {
            int *str_;
            int azan;
            str_ = s->pc;
            azan = strlen((const char *)(1 + str_)) + 1;
            s->pc = (int *)((char *)str_ + ((((azan + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        break;
    case 17:
        Actor_FollowPath((Actor *)A);
        s->pc += 1;
        break;
    case 18: {
        Act *o;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = (Act *)Actor_FindByName((const char *)s->pc);
        SKIPSTR();
        if (o) {
            Actor_SetAiSubState((Actor *)o, *a);
        }
        break;
    }
    case 19: {
        Vec3WA p;
        Vec3WA t;
        int zr;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Actor_GetPos((Actor *)A, &p);
        t = A->tgt;
        zr = NavGrid_GetDistance(BgField_GetNavigation(), &p, &t) - *a;
        s->res2 = s->res = zr;
        break;
    }
    case 20: {
        Vec3WA t;
        Vec3WA p;
        Vec3WA ad;
        Actor_GetPos((Actor *)A, &p);
        Sub(t, A->home, p);
        ad = t;
        s->res2 = (Length(ad) > A->arriveDistance) ? (s->res = 0) : (s->res = 1);
        s->pc += 1;
        break;
    }
    case 21: {
        int zr = Actor_IsWithinFacingArc((Actor *)A, A->ai->facingArc);
        s->res = zr;
        s->res2 = zr;
        s->pc += 1;
        break;
    }
    case 22: {
        float zr = Actor_GetPathDistance((Actor *)A, A->ai->pathRange);
        s->pc += 1;
        s->res = (int)(100.0f * zr);
        s->res2 = (int)(zr * 100.0f);
        break;
    }
    case 23: {
        int zr = Actor_IsWithinFacingArc((Actor *)A, A->ai->facingArc2);
        s->res = zr;
        s->res2 = zr;
        s->pc += 1;
        break;
    }
    case 24: {
        float zr = Actor_GetPathDistance((Actor *)A, A->ai->pathRange2);
        s->pc = s->pc + 1;
        s->res = (int)(zr * 100.0f);
        s->res2 = (int)(100.0f * zr);
        break;
    }
    case 25:
        if (0 != s->wait) {
            s->timer = s->timer + s->owner->speed;
            if (s->timer < s->wait) {
                return 0;
            }
            s->timer = 0;
            s->wait = 0;
            Actor_StartTint((Actor *)A, 2, -0xDFDF01, -0x69696A, 0x3C);
            s->pc += 1;
        } else {
            s->timer = 0;
            s->wait = A->ai->alertTime << 8;
            Actor_StartTint((Actor *)A, 2, -0x69696A, -0xDFDF01, A->ai->alertTime + 1);
            if (s->wait) {
                return 0;
            }
            s->pc = s->pc + 1;
        }
        break;
    case 26: {
        float zr;
        zr = Actor_GetPathDistance((Actor *)A, A->ai->pathRange3);
        s->pc += 1;
        s->res2 = s->res = (int)(zr * 100.0f);
        break;
    }
    case 27:
        s->res2 = (Actor_GetPathDistance((Actor *)A, A->speed + 0.1f) < A->speed + 0.1f) ? (s->res = 1) : (s->res = 0);
        s->pc = s->pc + 1;
        break;
    case 28:
        Actor_ResetAiDash((Actor *)A);
        s->pc += 1;
        break;
    case 29: {
        int zr = rand() % 100 + 1;
        AI *ai = A->ai;
        if (zr <= ai->pauseRate) {
            int hi = ai->pauseMax;
            int lo = ai->pauseMin;
            int ad = hi - lo;
            A->pauseTime = (lo + rand() % ad) * 0x100;
        }
        s->pc += 1;
        break;
    }
    case 30: {
        Vec3WA t;
        Sub(t, A->home, A->tgt);
        s->res2 = (Length(t) < A->arriveDistance) ? (s->res = 1) : (s->res = 0);
        s->pc += 1;
        break;
    }
    case 31:
        s->res2 = (A->pauseTime != 0) ? (s->res = 1) : (s->res = 0);
        s->pc = s->pc + 1;
        break;
    case 32: {
        Act *o;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = (Act *)Actor_FindByName((const char *)s->pc);
        SKIPSTR();
        if (o) {
            Actor_SetAiState((Actor *)o, *a);
        }
        break;
    }
    case 33: {
        int *k;
        s->pc = Script_ReadOpOperand(s, s->pc, &k);
        Actor_TurnTowardPosition((Actor *)A, &A->tgt, *(float *)k);
        break;
    }
    case 34:
        Actor_HaltMove((Actor *)A);
        s->pc += 1;
        break;
    case 35: {
        int zr = Actor_IsMoveDone((Actor *)A);
        s->res2 = s->res = zr;
        s->pc += 1;
        break;
    }
    case 36:
        s->res2 = (A->firstLock != 0) ? (s->res = 0) : (s->res = 1);
        s->pc += 1;
        break;
    case 37: {
        zr = A->aiCycleActive;
        s->pc += 1;
        s->res2 = s->res = zr;
        break;
    }
    case 38:
        s->res2 = (A->secondLock != 0) ? (s->res = 0) : (s->res = 1);
        s->pc = s->pc + 1;
        break;
    case 39:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        A->patrolPoint = A->patrolPoint + 1;
        if (*a <= A->patrolPoint) {
            A->patrolPoint = 100;
        }
        break;
    case 40: {
        float v;
        v = A->ai->pathRange4;
        s->res2 = (v != 0.0f && Actor_GetPathDistance((Actor *)A, v) < A->ai->pathRange4) ? (s->res = 1) : (s->res = 0);
        s->pc += 1;
        break;
    }
    case 41: {
        Act *pl = A;
        Vec3WA p;
        Vec3WA q;
        Vec3WA t;
        DListNode *n;
        void *best = 0;
        float bd = 99999.9f;
        Actor_GetPos((Actor *)pl, &p);
        s->res2 = s->res = 0;
        for (n = ((AMgr *)g_ActorMgr)->list.next; n != &((AMgr *)g_ActorMgr)->list; n = n->next) {
            void *o = n->data;
            float d;
            if (strcmp((char *)o + 0x990, (char *)s->pc + 4) != 0 || !Actor_IsTargetable((Actor *)o, 0))
                continue;
            Actor_GetPos((Actor *)o, &q);
            int k = NavGrid_GetDistance(BgField_GetNavigation(), &p, &q);
            if (k == -1 || k < 4) {
                Vec3WA u;
                Vec3WA *pu = &u;
                Sub(u, p, q);
                t = u;
                d = Length(t);
            } else
                d = (float)(k << 2);
            if (d > bd)
                continue;
            bd = d;
            best = o;
        }
        if (best) {
            Actor_GetPos((Actor *)best, &pl->tgt);
            s->res2 = s->res = 1;
        } else {
            SETFAR(pl->tgt);
        }
        int n_;
        s->pc = (int *)((char *)s->pc +
                        (((((n_ = strlen((char *)s->pc + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 42: {
        Act *o = A;
        s->res = 0;
        s->res2 = 0;
        if (o != 0) {
            int zr;
            zr = Actor_IsOnPath((Actor *)o);
            if (zr) {
                s->res = 1;
                s->res2 = 1;
            }
        }
        s->pc += 1;
        break;
    }
    }
    return s->pc;
}
