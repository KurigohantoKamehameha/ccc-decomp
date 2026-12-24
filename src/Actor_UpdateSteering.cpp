#include "game/vec.h"
#include "game/actor.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; const V *q = &a; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); return o; }
inline void operator+=(V &a, const V &b) { V n; V *p = &n; Add(n, a, b); a = n; }
struct Mat { Vec4A r[4]; };
extern "C" { void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, Vec4A *); void func_08998BD4(Vec4A *, Mat *, Vec4A *); void *memcpy(void *, const void *, unsigned); double fabs(double); float sceVfpuScalarAtan2(float, float); }
inline float WL(float a) { if (a < -3.1415927f) a += 6.2831855f; return a; }
inline float Wrap(float a) { if (a > 3.1415927f) a -= 6.2831855f; else a = WL(a); return a; }
struct Cam { char p00[0x48]; int f48; char p4C[4]; char f50[0x2D0]; int f320, f324; char p328[0xB0]; int f3D8; };

extern "C" {
extern Cam *g_Camera; extern int g_StickSteerFlags; extern float g_StickSteerYaw;
float Camera_GetYaw(void *); float Actor_GetStickTurn(Actor *, int *); float func_08988F74(float); float func_08988E4C(float); void Actor_SetRotationVec(Actor *, V *);
}
extern "C" void Actor_UpdateSteering(Actor *a)
{
    int moved = 0;
    int flags = a->stateFlags;
    Cam *cam = g_Camera;
    char *view = cam->f50;
    if (a->stateFlags & 0x2000)
        return;
    float dt = a->script.speed * 0.00390625f;
    if (!a->kind) {
        int use = 1;
        if (cam->f3D8 < 2) {
            g_StickSteerFlags = 0;
            if (cam->f324 != 1 && cam->f324 != 6)
                g_StickSteerFlags |= 2;
            else {
                if ((a->stickX != 0.0f || a->stickY != 0.0f || (a->buttons[0] & 2) || (a->buttons[0] & 1) || (a->buttons[0] & 4) || (a->buttons[0] & 8))) {
                    int swap = 0;
                    if (cam->f320 == 1 && cam->f324 == 6)
                        swap = 1;
                    else if (cam->f320 == 6 && cam->f324 == 1)
                        swap = 1;
                    if (swap) {
                        g_StickSteerFlags |= 1;
                        use = 0;
                    } else
                        g_StickSteerFlags |= 2;
                } else
                    g_StickSteerFlags |= 2;
            }
        } else if (g_StickSteerFlags & 1) {
            if (cam->f48 & 0x200)
                g_StickSteerFlags |= 2;
            else if ((a->stickX != 0.0f || a->stickY != 0.0f || (a->buttons[0] & 2) || (a->buttons[0] & 1) || (a->buttons[0] & 4) || (a->buttons[0] & 8)))
                use = 0;
            else {
                g_StickSteerFlags |= 2;
                g_StickSteerFlags &= ~1;
            }
        }
        if (use)
            g_StickSteerYaw = Camera_GetYaw(view);
    }
    if (a->speed != 0.0f) {
        float turn = Actor_GetStickTurn(a, &moved);
        if (moved) {
            float base = sceVfpuScalarAtan2(a->forward.x, a->forward.z);
            if (turn * 57.29578f > a->maxTurn)
                turn = a->maxTurn * 0.017453292f;
            else if (turn * 57.29578f < -a->maxTurn)
                turn = a->maxTurn * -0.017453292f;
            float ang = Wrap(turn);
            ang += base;
            ang = Wrap(ang);
            Vec4A pos;
            V rot;
            Mat m;
            float x = a->pos.x + a->speed * a->speedScale * func_08988F74(ang) * dt;
            float z = a->pos.z + a->speed * a->speedScale * func_08988E4C(ang) * dt;
            pos.x = x;
            pos.z = z;
            pos.y = a->pos.y;
            pos.w = 1.0f;
            Vfpu_Mat4Identity(&m);
            sceVfpuMatrix4RotY(&m, &m, ang);
            func_08998CAC(&m, &m, &pos);
            memcpy(((Mat *)&a->right), &m, 0x40);
            rot.x = 0.0f;
            rot.y = ang;
            rot.z = 0.0f;
            Actor_SetRotationVec(a, &rot);
        }
    }
    a->speed += a->acceleration * dt;
}
