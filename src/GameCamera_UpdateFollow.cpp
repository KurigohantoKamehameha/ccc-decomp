#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/game_flags.h"

struct Cam {
    char p00[0x48];
    int flags;
    char p4C[0x24];
    Pos3W viewEye, viewTarget;
    char p90[0x290];
    int mode;
    char p324[0xC];
    Pos3W target, eye;
    char p350[0x34];
    float smoothYaw;
    char p388[8];
    float distance, smoothDistance, eyeHeight, targetHeight, goalYaw, followRate;
    char p3A8[0x14];
    int actorKind;
    char p3C0[0x10];
    int pathId, approachFrames;

    const float &TargetHeight() const { return targetHeight; }

    float EyeHeight() const { return eyeHeight; }
};

struct Pd {
    char pad0[0x3C];
    int pressed6;
    char pad40[0x4];
    int pressed7;
};

struct Tm {
    char pad0[0xC];
    float fC;
};

extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
void Vfpu_Vec3Normalize(Pos3W *, const Pos3W *);
float Vfpu_Sqrtf(float);
float *Field_GetPoint(int, int *);
int Segment_ClosestPoint(Pos3W *, Pos3W *, Pos3W *, Pos3W *);
int Event_IsActive(void);
float Angle_AbsDiffRad(float, float);
float Vfpu_Sinf(float);
float Vfpu_Cosf(float);
void *BgField_GetCollision(void);
void *BgField_GetCollisionList(void);
int CollisionData_RayCast(void *, Pos3W *, Pos3W *, int, int, Pos3W *, int, int, int);
int CollisionGroup_RayCast(void *, Pos3W *, Pos3W *, int, Pos3W *, Pos3W *, int);
int FieldObj_RayCast(Pos3W *, Pos3W *, Pos3W *, Pos3W *);
void Model_GetWorldMatrixById(int *, int, Mat4A *);
double fabs(double);
extern Pd g_Pad;
extern Tm *g_CameraParams;
extern const double D_089B0360, D_089B0368;
}

inline void Copy(Pos3W &o, const Pos3W &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline Pos3W operator-(const Pos3W &a, const Pos3W &b)
{
    Pos3W o;
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
    return o;
}

inline Pos3W operator+(const Pos3W &a, const Pos3W &b)
{
    Pos3W o;
    Pos3W r;
    Vfpu_Vec3Add(&r, &a, &b);
    Copy(o, r);
    return o;
}

inline Pos3W operator*(const Pos3W &a, float k)
{
    Pos3W o;
    Pos3W r;
    {
        const Pos3W *q = &a;
        Vfpu_Vec3Scale(&r, q, k);
    }
    Copy(o, r);
    return o;
}

inline Pos3W MulP(const Pos3W &a, float k)
{
    Pos3W o;
    Pos3W r;
    Vfpu_Vec3Scale(&r, &a, k);
    Copy(o, r);
    return o;
}

inline Pos3W Nrm(const Pos3W &a)
{
    Pos3W o;
    Pos3W r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
    return o;
}

inline void Add(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Add(&r, &a, &b);
    Copy(o, r);
}

inline void Sub(Pos3W &o, const Pos3W &a, const Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline float Len(const Pos3W &d)
{
    return Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

inline void Set(Pos3W &o, float x, float y, float z)
{
    o.x = x;
    o.y = y;
    o.z = z;
}

inline void Set(Pos3W &o, const Pos3W &b, float y)
{
    o = b;
    o.y = y;
}

struct Fv {
    float v[4];
};

inline unsigned char Off(int v)
{
    int r = 0;
    if (v == 0 || v == 1)
        r = true;
    return r;
}

extern "C" void GameCamera_UpdateFollow(Cam *cam)
{
    float k = cam->followRate;
    Actor *a = Actor_FindByKind(cam->actorKind);
    Pos3W n;
    if (a) {
        Pos3W pos, best, from, pts[2], hit;
        int cnt;
        Pos3W eye, at;
        if (cam->mode != 0xD)
            Actor_GetPos(a, &pos);
        else {
            Actor_GetPos(a, &from);
            float *p = Field_GetPoint(cam->pathId, &cnt);
            if (p) {
                float best_d = 999999.9f;
                int m = 0;
                for (int i = 0; i < cnt; i++, p += 3) {
                    pts[m].x = p[0];
                    pts[m].y = p[1];
                    pts[m].z = p[2];
                    m++;
                    if (m == 2) {
                        if (Segment_ClosestPoint(&hit, &pts[0], &pts[1], &from)) {
                            Pos3W d;
                            d = hit - from;
                            float len = Len(d);
                            if (best_d <= len)
                                goto skip;
                            best_d = len;
                            best = hit;
                        skip:;
                        }
                        pts[0] = pts[1];
                        m = 1;
                    }
                }
            }
            pos = best;
            pos.z += (from.z - best.z) * 0.25f;
            ((Fv *)&pos)->v[1] = from.y;
        }
        float yaw = Actor_GetYaw(a);
        if (cam->mode != 0xF && !(Event_IsActive() | g_GameState.pauseMode)) {
            int dir = 1;
            if (g_Save.config.cameraReversed)
                dir = -1;
            if (Off(g_Pad.pressed7) && Off(g_Pad.pressed6)) {
                cam->goalYaw = yaw + 3.1415927f;
                cam->flags |= 4;
                cam->flags |= 0x200;
            } else {
                if (Off(g_Pad.pressed7)) {
                    cam->smoothYaw -= g_CameraParams->fC * 0.017453292f * (float)dir;
                    if (cam->smoothYaw <= -6.2831855f)
                        cam->smoothYaw += 6.2831855f;
                    cam->flags &= ~4;
                    cam->flags |= 0x200;
                }
                if (Off(g_Pad.pressed6)) {
                    cam->smoothYaw += g_CameraParams->fC * 0.017453292f * (float)dir;
                    if (cam->smoothYaw >= 6.2831855f)
                        cam->smoothYaw -= 6.2831855f;
                    cam->flags &= ~4;
                    cam->flags |= 0x200;
                }
            }
        }
        if (cam->flags & 0x80) {
            cam->smoothDistance = cam->distance;
            cam->smoothYaw = cam->goalYaw = yaw + 3.1415927f;
            cam->flags &= ~0x80;
        }
        if (cam->flags & 8) {
            if (cam->distance != cam->smoothDistance) {
                cam->smoothDistance += 0.1f;
                if (cam->distance < cam->smoothDistance) {
                    cam->smoothDistance = cam->distance;
                    cam->flags &= ~8;
                } else
                    k = 1.0f;
            }
        }
        if (cam->flags & 4) {
            float d = Angle_AbsDiffRad(cam->goalYaw, cam->smoothYaw) * 57.29578f;
            k = 1.0f;
            if (d > 15.0f)
                cam->smoothYaw += 0.2617994f;
            else if (d < -15.0f)
                cam->smoothYaw -= 0.2617994f;
            else {
                cam->smoothYaw = cam->goalYaw;
                cam->flags &= ~4;
            }
        }
        if (cam->flags & 2) {
            cam->flags &= ~2;
            k = 1.0f;
        } else if (cam->flags & 0x10) {
            cam->approachFrames--;
            k = 0.25f;
            if (cam->approachFrames == -5)
                cam->flags &= ~0x10;
        }
        const Pos3W &pp = pos;
        at.x = pp.x;
        at.y = pp.y + cam->TargetHeight();
        at.z = pp.z;
        eye.x = pp.x + Vfpu_Sinf(cam->smoothYaw) * cam->distance;
        eye.y = pp.y;
        eye.z = pp.z + Vfpu_Cosf(cam->smoothYaw) * cam->distance;
        {
            Pos3W ra, rb, hit;
            ra.x = eye.x;
            ra.y = eye.y + 100.0f;
            ra.z = eye.z;
            rb.x = eye.x;
            rb.y = eye.y - 100.0f;
            rb.z = eye.z;
            if (CollisionData_RayCast(BgField_GetCollision(), &ra, &rb, 1, 1, &hit, 0, 0, 0)) {
                float y = hit.y;
                if (fabs(eye.y - y) < D_089B0360)
                    eye.y = y;
            }
        }
        eye.y += cam->EyeHeight();
        Sub(n, eye, at);
        pos = n;
        Add(n, at, MulP(Nrm(pos), cam->smoothDistance));
        eye = n;
        if (BgField_GetCollision() && ((*(int *)&g_GameState.flags) & GAME_DUNGEON)) {
            Pos3W o2, o1;
            if (CollisionGroup_RayCast(BgField_GetCollisionList(), &at, &eye, 4, &o1, &o2, 0) ||
                FieldObj_RayCast(&at, &eye, &o1, &o2)) {
                Copy(eye, o1);
                k = 1.0f;
                Pos3W df = eye - at;
                float z = 0.0f;
                float t = 1.0f - Len(df) / cam->smoothDistance;
                if (t < z)
                    t = z;
                if (cam->mode != 0xD) {
                    float u = t * 0.3f;
                    eye.y += u;
                    at.y += u;
                } else {
                    eye.y += t * 0.2f;
                    at.y += t * 0.5f;
                }
            }
        }
        if (a->options & 0x80) {
            Mat4A m;
            Model_GetWorldMatrixById((int *)&a->model.flags, 0xD, &m);
            float y = m.m[13], d = y - a->position.y;
            if (fabs(d) > D_089B0368) {
                at.y += d * 0.45f;
                eye.y -= (y - 1.5f) * 0.5f;
                if (a->position.y + 0.5f < eye.y)
                    a->position.y = eye.y;
                k = 1.0f;
            }
        }
        Add(n, cam->viewEye, (eye - cam->viewEye) * k);
        eye = n;
        Add(n, cam->viewTarget, (at - cam->viewTarget) * k);
        at = n;
        cam->eye = eye;
        cam->target = at;
    }
}
