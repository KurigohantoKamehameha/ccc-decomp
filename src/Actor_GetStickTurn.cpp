#include "game/vec.h"
#include "game/actor.h"
#include "game/game_camera.h"
extern "C" GameCamera *g_Camera;
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Normalize(V *, const V *);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Nrm(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
struct Mat { Vec4A r[4]; };

extern "C" {
void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998BD4(Vec4A *, Mat *, Vec4A *); float sceVfpuScalarAtan2(float, float);
float func_08998954(const V *, const V *); void func_08998984(V *, const V *, const V *); float func_0898946C(float); float Camera_GetYaw(void *);
extern int g_StickSteerFlags; extern float g_StickSteerYaw;
}
inline void Apply(V &v, Mat &m) { Vec4A r, q; q.x = v.x; q.y = v.y; q.z = v.z; q.w = 1.0f; func_08998BD4(&r, &m, &q); if (r.w != 0.0f) { v.x = r.x / r.w; v.y = r.y / r.w; v.z = r.z / r.w; } else { v.x = r.x; v.y = r.y; v.z = r.z; } }
extern "C" float Actor_GetStickTurn(Actor *actor, int *out)
{
    V t;
    Mat m;
    V fwd, in, n;
    char *view = ((char *)&g_Camera->camera);
    int moved = 0;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 1.0f;
    float base = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, base);
    Apply(fwd, m);
    Nrm(t, fwd);
    fwd = t;
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = 0.0f;
    if (actor->stickX != 0.0f || actor->stickY != 0.0f) {
        in.x = actor->stickX;
        in.z = -actor->stickY;
        moved = 1;
    } else {
        if (actor->buttons[0] & 2) {
            in.x = -1.0f;
            moved = 1;
        } else if (actor->buttons[0] & 1) {
            in.x = 1.0f;
            moved = 1;
        }
        if (actor->buttons[0] & 4) {
            in.z = -1.0f;
            moved = 1;
        } else if (actor->buttons[0] & 8) {
            in.z = 1.0f;
            moved = 1;
        }
    }
    if (!(actor->options & 4) && (actor->speed != 0.0f || actor->acceleration != 0.0f)) {
        if (out) {
            *out = 1;
            return 0.0f;
        }
    } else if (out)
        *out = moved;
    if (moved) {
        Nrm(n, in);
        V *pn = &n;
        in = n;
        float yaw;
        if (actor->kind != 0 || !(g_StickSteerFlags & 1))
            yaw = Camera_GetYaw(view);
        else
            yaw = g_StickSteerYaw;
        if (!(actor->kind | (g_StickSteerFlags & 1))) {
            if (g_Camera->mode != 1 && g_Camera->smoothFrame < 0x1E)
                yaw = g_Camera->smoothYawGoal;
        }
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotY(&m, &m, -yaw);
        Apply(in, m);
        Nrm(n, in);
        in = n;
        yaw = func_08998954(&fwd, &in);
        if (yaw >= 0.99995f)
            yaw = 1.0f;
        else if (yaw <= -0.99995f)
            yaw = -1.0f;
        yaw = func_0898946C(yaw);
        func_08998984(pn, &fwd, &in);
        fwd = n;
        if (fwd.y < 0.0f)
            yaw = -yaw;
        return yaw;
    }
    return 0.0f;
}
